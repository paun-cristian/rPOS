def check(s):
    s.expect_exit(0)

    s.expect_stdout("Supa crema")
    s.expect_stdout("Disponibilitate: Nu")
    s.expect_stdout("Masa 10 a fost deschisa")
    s.expect_stdout("Masa ID: 10")
    s.expect_stdout("Total masa: 100.00")
    s.expect_stdout("comanda 1 a fost trimisa spre procesare. Total comanda: 100.00")
    s.expect_stdout("comanda 2 a fost trimisa")
    s.expect_stdout("nota de plata a fost emisa. Total: 122.00")
    s.expect_stdout("Metoda de plata: Card")
    s.expect_stdout("Masa 10 a fost inchisa")
    s.expect_stdout("Nu exista mese deschise")

    kitchen_1 = "printers/kitchen/table_10_order_1.txt"
    s.expect_file_contains(kitchen_1, "Bon bucatarie - Masa 10, Comanda 1")
    s.expect_file_contains(kitchen_1, "Fara masline")
    s.expect_file_order(kitchen_1, "Bruschetta", "Pizza Margherita")
    s.expect_file_not_contains(kitchen_1, "Coca Cola")

    bar_1 = "printers/bar/table_10_order_1.txt"
    s.expect_file_contains(bar_1, "Bon bar - Masa 10, Comanda 1")
    s.expect_file_contains(bar_1, "Coca Cola")
    s.expect_file_contains(bar_1, "Fara gheata")
    s.expect_file_not_contains(bar_1, "Pizza")

    s.expect_file_contains("printers/kitchen/table_10_order_2.txt", "Tiramisu")
    s.expect_no_file("printers/bar/table_10_order_2.txt")

    receipt = "printers/receipts/table_10_receipt.txt"
    s.expect_file_contains(receipt, "Nota de plata - Masa 10")
    s.expect_file_contains(receipt, "Bruschetta")
    s.expect_file_contains(receipt, "Pizza Margherita")
    s.expect_file_contains(receipt, "Coca Cola")
    s.expect_file_contains(receipt, "Tiramisu")
    s.expect_file_contains(receipt, "Total: 122.00")
    s.expect_file_contains(receipt, "Metoda de plata: Card")
    s.expect_no_file("printers/receipts/table_10_receipt_copy_1.txt")

    s.expect_stdout_count("Imprimanta: document scris", 4)
    s.expect_stdout("printers/kitchen/table_10_order_1.txt")
    s.expect_stdout("printers/bar/table_10_order_1.txt")
    s.expect_stdout("printers/kitchen/table_10_order_2.txt")
    s.expect_stdout("printers/receipts/table_10_receipt.txt")
