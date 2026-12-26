# rPOS - Restaurant Point of Sale

A C++17 console application that simulates a restaurant POS: it loads a menu, manages tables and orders, sends orders to the kitchen and the bar, and prints receipts. Printing is simulated: documents are written as text files by a background thread.

## Requirements

The project is developed and tested on **Linux** (CachyOS, an Arch-based distribution). Any recent Linux distribution with the tools below should work.

| Tool | Minimum version | Used for |
|---|---|---|
| C++ compiler (GCC or Clang) | C++17 support (GCC 9+, Clang 10+) | building the code |
| CMake | 3.20 | configuring, building and running the tests (`ctest --test-dir`) |
| Python 3 | 3.8 | running the scenario tests (required at configure time) |
| make | any | optional shortcuts (`Makefile`) |

Install them with your distribution's package manager:

```sh
# Arch / CachyOS / Manjaro
sudo pacman -S --needed base-devel cmake python

# Debian / Ubuntu
sudo apt install build-essential cmake python3

# Fedora
sudo dnf install gcc-c++ make cmake python3
```

## Build

```sh
cmake -S . -B build
cmake --build build
```

Or with the `Makefile` shortcuts:

| Command | What it does |
|---|---|
| `make init` | configures the project into `build/` |
| `make build` | configures and builds |
| `make test` | builds and runs all tests |
| `make clear` | deletes `build/` |
| `make all` | clean build followed by the tests |

## Run

```sh
./build/rpos <menu_path> <app_path>
```

- `menu_path` is the menu CSV file.
- `app_path` is the directory where the printed documents are written. It is created if it does not exist.

The application asks for a username and a password first (`admin` / `admin`), then reads one operation per line from standard input. Operations can also be read from a file:

```sh
./build/rpos menu.csv out < operations.txt
```

### Menu file

```csv
id,name,category,price_cents,available
1,Bruschetta,starter,1800,true
2,Pizza Margherita,main,3200,true
4,Coca Cola,drink,900,true
```

Categories are `starter`, `main`, `dessert` and `drink`. Prices are in cents. Invalid rows are reported and skipped.

### Operations

| Operation | Example |
|---|---|
| `list-menu` | `list-menu` |
| `list-tables` | `list-tables` |
| `open-table <table>` | `open-table 10` |
| `add-item <table> <product> <quantity> [notes]` | `add-item 10 2 2 Fara masline` |
| `show-table <table>` | `show-table 10` |
| `send-order <table>` | `send-order 10` |
| `print-receipt <table> <cash\|card>` | `print-receipt 10 card` |
| `close-table <table>` | `close-table 10` |
| `exit` | `exit` |

### Output files

Documents are written under `<app_path>/printers/`:

```ini
printers/
├── kitchen/   table_<table>_order_<order>.txt
├── bar/       table_<table>_order_<order>.txt
├── receipts/  table_<table>_receipt.txt
└── errors.log
```

An existing document is never overwritten: a new one gets a `_copy_<n>` suffix. The result of every print job is shown on the console (`Imprimanta: document scris: ...` or `Imprimanta: eroare: ...`) and logged in `errors.log`. On `exit` or end of input, the application waits for all accepted documents before it stops.

## Tests

```sh
ctest --test-dir build --output-on-failure
```

or `make test`. All tests run without manual input.

| Test | Type | What it checks |
|---|---|---|
| `menu_parser` | C++ unit | CSV parsing, invalid rows, duplicates |
| `catalog_load_invalid_rows` | C++ unit | loading a menu with bad rows |
| `domain_product_shared_ownership` | C++ unit | catalog products shared by orders and documents |
| `order_rules` | C++ unit | order lines, merging, totals, send, receipt rules, document content and ordering |
| `print_service` | C++ unit | background printing, results, write failures, shutdown |
| `app_args` | C++ unit | command-line arguments |
| `cli_exit_file_smoke` | end to end | the program starts and exits from an operations file |
| `scenario_*` | end to end (Python) | full scenarios from operation files, checking the console output and the generated files |

The scenario tests live in `tests/scenarios/`. Each scenario has:

- `<name>.ops`: the input fed to `rpos` (credentials first, then operations);
- `<name>.py`: a `check(s)` function with the expected results and, optionally, a `setup(workdir)` function that prepares the output directory before the run.

`tests/run_scenario.py` runs `rpos` in a clean directory under `build/`, applies the checks, and reports every failing check at once. To add a scenario, create both files and add one line to `CMakeLists.txt`:

```cmake
add_scenario(my_scenario ${SCENARIO_MENU})
```

A single test can be run with `ctest --test-dir build -R scenario_pdf_example --output-on-failure`.

## Project layout

```sh
include/   headers
src/       sources (main.cpp is the entry point, the rest builds the rpos_domain library)
tests/     C++ tests, scenario runner, scenarios and test data
```

## Contributing

1. **Fork** the repository on GitHub (the *Fork* button on https://github.com/paun-cristian/rPOS). This creates your own copy under your account.

2. **Clone** your fork:

```sh
git clone git@github.com:<your-username>/rPOS.git
cd rPOS
```

3. **Add the original repository as `upstream`**, so you can keep your fork up to date:

```sh
git remote add upstream git@github.com:paun-cristian/rPOS.git
git fetch upstream
git rebase upstream/master
```

4. **Create a branch** for your change:

```sh
git switch -c my-change
```

5. **Make the change and run the tests.** A pull request is expected to keep `make test` green. New behavior should come with a test, either a C++ test or a scenario.

6. **Commit** using the project's message style (`Add:` for new features, `Fix:` for fixes), signed off:

```sh
git commit -s -m "Fix: short description of the change"
```

7. **Push** the branch to your fork and open a **pull request** against `master` on GitHub:

```sh
git push origin my-change
```

## Use of AI

AI assistance (Kiro, an AI coding assistant) was used during development:

- to write and extend the automated tests, the test data and the scenario test runner;
- to discuss design options and review planned implementations before writing them;

The project's requirements, design decisions and final review are the author's own.
