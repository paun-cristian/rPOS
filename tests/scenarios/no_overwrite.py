def check(s):
    s.expect_exit(0)

    s.expect_file_contains("printers/kitchen/table_10_order_1.txt", "Bruschetta")
    s.expect_file_not_contains("printers/kitchen/table_10_order_1.txt", "Tiramisu")
    s.expect_file_contains("printers/kitchen/table_10_order_1_copy_1.txt", "Tiramisu")
    s.expect_no_file("printers/kitchen/table_10_order_1_copy_2.txt")

    s.expect_file_contains("printers/receipts/table_10_receipt.txt", "Metoda de plata: Numerar")
    s.expect_file_contains("printers/receipts/table_10_receipt.txt", "Total: 18.00")
    s.expect_file_contains("printers/receipts/table_10_receipt_copy_1.txt", "Metoda de plata: Card")
    s.expect_file_contains("printers/receipts/table_10_receipt_copy_1.txt", "Total: 22.00")

    s.expect_stdout_count("Imprimanta: document scris", 4)
