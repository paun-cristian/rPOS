def setup(workdir):
    (workdir / "printers").mkdir(parents=True, exist_ok=True)
    (workdir / "printers" / "kitchen").write_text("not a directory\n", encoding="utf-8")


def check(s):
    s.expect_exit(0)

    s.expect_stderr("Imprimanta: eroare")
    s.expect_file_contains("printers/bar/table_5_order_1.txt", "Coca Cola")
    s.expect_stdout("Imprimanta: document scris")
    s.expect_stdout("printers/bar/table_5_order_1.txt")
    s.expect_stdout("Masa ID: 5")

    s.expect_file_contains("printers/errors.log", "Failed to write bon")
    s.expect_file_contains("printers/errors.log", "Successfully wrote bon")
