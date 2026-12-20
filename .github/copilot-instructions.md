# Copilot instructions

## Project context

This repository is for a C++17 console-based restaurant POS. Treat `Proiect_OOP_Restaurant_POS_final.pdf` as the requirements source of truth. The current executable is only a build/test baseline: it reads operations from an optional file argument or standard input and currently supports `exit`; do not treat it as a completed POS implementation.

## Build and tests

From the repository root:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build -V
```

Run the registered file-driven smoke test:

```sh
ctest --test-dir build -R '^cli_exit_file_smoke$' -V
```

The smoke fixture is `tests/smoke.ops`. No lint command or linter configuration is specified yet.

## Architecture and data flow

Sources live in `src/` (`.cpp`) and headers in the flat `include/` directory (`.hpp`). Console operations derive from `Operation`; `Comanda` is the restaurant order.

Keep the application divided by responsibility: startup loads the read-only product catalog and wires dependencies; the CLI parses each input line and invokes table/order operations; table management owns active-table state and order history; order logic owns items, quantities, notes, and totals; a printing subsystem filters and formats kitchen, bar, and receipt documents. Printing is asynchronous: accepted jobs go to a worker/queue, results are reported back to the CLI, and shutdown drains accepted work before exiting.

Prefer clear boundaries between these components over putting domain rules in the input parser or file-writing code. The printer/destination boundary is a natural place for the required justified use of runtime polymorphism; avoid adding abstractions without a domain need.

## Domain rules to preserve

- Read `menu.csv` from the working directory. Reject invalid rows individually, report the error, and continue; product IDs and names are unique. Keep unavailable products visible but reject them when adding to an order. The catalog outlives orders that refer to its products.
- Store prices as positive integer cents. Order items combine only when both product and notes match exactly; otherwise keep separate lines.
- A table has at most one unsent current order. Order IDs are sequential per table, starting at 1. Sending freezes that order; subsequent additions start a new one. A receipt requires at least one sent order and no unsent order. After printing a receipt, keep the table active but reject additions until it is closed. Closing a table with orders requires a receipt.
- Route drinks to the bar and all other categories to the kitchen. Omit empty destination documents. Sort kitchen items by starter, main, then dessert while retaining insertion order within each category; preserve insertion order on bar tickets. A receipt includes all orders for the table, the total, and the selected `cash` or `card` payment method.
- Write generated documents under `printers/kitchen/`, `printers/bar/`, and `printers/receipts/`. Do not overwrite an existing document. Report write failures, and wait for all accepted print jobs on `exit` or end-of-input.

## Testing conventions

The requirements call for automated tests driven by operation input files and integrated with CTest. Keep generated files isolated from interactive runs (for example, in per-test temporary directories). Cover the operation lifecycle and invalid inputs, document routing/order and empty-document suppression, receipt totals, asynchronous result notifications, and clean shutdown.
