import argparse
import importlib.util
import shutil
import subprocess
import sys
from pathlib import Path

sys.dont_write_bytecode = True


class Scenario:
    def __init__(self, workdir, stdout, stderr, exit_code):
        self.workdir = workdir
        self.stdout = stdout
        self.stderr = stderr
        self.exit_code = exit_code
        self.failures = []
        self.files_involved = []
        self.missing_reported = set()

    def fail(self, message, relative=None):
        self.failures.append(message)
        if relative is not None and relative not in self.files_involved:
            self.files_involved.append(relative)

    def expect_exit(self, code):
        if self.exit_code != code:
            self.fail(f"expected exit code {code}, got {self.exit_code}")

    def expect_stdout(self, text):
        if text not in self.stdout:
            self.fail(f"stdout does not contain: {text}")

    def expect_stderr(self, text):
        if text not in self.stderr:
            self.fail(f"stderr does not contain: {text}")

    def expect_stdout_count(self, text, expected):
        found = self.stdout.count(text)
        if found != expected:
            self.fail(f"stdout should contain '{text}' {expected} time(s), found {found}")

    def expect_file(self, relative):
        self._read(relative)

    def expect_no_file(self, relative):
        if (self.workdir / relative).exists():
            self.fail(f"file should not exist: {relative}", relative)

    def expect_file_contains(self, relative, text):
        content = self._read(relative)
        if content is not None and text not in content:
            self.fail(f"{relative} does not contain: {text}", relative)

    def expect_file_not_contains(self, relative, text):
        content = self._read(relative)
        if content is not None and text in content:
            self.fail(f"{relative} should not contain: {text}", relative)

    def expect_file_order(self, relative, first, second):
        content = self._read(relative)
        if content is None:
            return
        first_position = content.find(first)
        second_position = content.find(second)
        if first_position == -1 or second_position == -1 or first_position >= second_position:
            self.fail(f"{relative}: '{first}' should appear before '{second}'", relative)

    def _read(self, relative):
        path = self.workdir / relative
        if not path.is_file():
            if relative not in self.missing_reported:
                self.missing_reported.add(relative)
                self.fail(f"missing file: {relative}")
            return None
        return path.read_text(encoding="utf-8", errors="replace")


def as_text(value):
    if value is None:
        return ""
    if isinstance(value, bytes):
        return value.decode("utf-8", errors="replace")
    return value


def load_checks(path):
    name = "scenario_" + path.stem
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def report(name, scenario):
    if not scenario.failures:
        print(f"{name}: all passed")
        return 0

    print(f"FAIL: {name}")
    for failure in scenario.failures:
        print(f"  - {failure}")
    print(f"--- exit code: {scenario.exit_code}")
    print("--- stdout:")
    print(scenario.stdout)
    print("--- stderr:")
    print(scenario.stderr)
    for relative in scenario.files_involved:
        path = scenario.workdir / relative
        if path.is_file():
            print(f"--- {relative}:")
            print(path.read_text(encoding="utf-8", errors="replace"))
    return 1


def main():
    parser = argparse.ArgumentParser(description="Run one rPOS scenario and check its results.")
    parser.add_argument("--rpos", required=True)
    parser.add_argument("--menu", required=True)
    parser.add_argument("--ops", required=True)
    parser.add_argument("--workdir", required=True)
    parser.add_argument("--checks", required=True)
    parser.add_argument("--timeout", type=int, default=30)
    args = parser.parse_args()

    checks_path = Path(args.checks)
    name = checks_path.stem
    checks = load_checks(checks_path)

    workdir = Path(args.workdir)
    shutil.rmtree(workdir, ignore_errors=True)
    workdir.mkdir(parents=True)

    if hasattr(checks, "setup"):
        checks.setup(workdir)

    try:
        with open(args.ops, encoding="utf-8") as stdin:
            run = subprocess.run(
                [args.rpos, args.menu, str(workdir)],
                stdin=stdin,
                capture_output=True,
                text=True,
                encoding="utf-8",
                errors="replace",
                timeout=args.timeout,
            )
    except subprocess.TimeoutExpired as expired:
        scenario = Scenario(workdir, as_text(expired.stdout), as_text(expired.stderr), "timeout")
        scenario.fail(f"rpos did not finish within {args.timeout} s")
        return report(name, scenario)

    scenario = Scenario(workdir, run.stdout, run.stderr, run.returncode)
    checks.check(scenario)
    return report(name, scenario)


if __name__ == "__main__":
    sys.exit(main())
