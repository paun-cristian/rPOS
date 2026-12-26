def check(s):
    s.expect_exit(0)

    kitchen_3 = "printers/kitchen/table_3_order_1.txt"
    s.expect_file_contains(kitchen_3, "Bon bucatarie - Masa 3, Comanda 1")
    s.expect_file_order(kitchen_3, "Bruschetta", "Pizza Margherita")
    s.expect_file_order(kitchen_3, "Pizza Margherita", "Tiramisu")
    s.expect_file_contains(kitchen_3, "Pizza Margherita x 2")
    s.expect_file_contains(kitchen_3, "Pizza Margherita x 1 | Total: 32.00 | Obs: fara ceapa")
    s.expect_file_not_contains(kitchen_3, "Apa plata")

    s.expect_file_contains("printers/bar/table_3_order_1.txt", "Apa plata")
    s.expect_file_contains("printers/bar/table_4_order_1.txt", "Coca Cola x 2")
    s.expect_no_file("printers/kitchen/table_4_order_1.txt")

    s.expect_stdout("comanda 1 a fost trimisa spre procesare. Total comanda: 18.00")
    s.expect_stdout("comanda 1 a fost trimisa spre procesare. Total comanda: 141.00")
    s.expect_stdout("Paste adaugat in comanda 2")
    s.expect_stdout("Comanda 2 (netrimisa)")
    s.expect_stdout("Total masa: 169.00")
    s.expect_stdout("Total masa: 18.00")

    s.expect_stdout_count("Imprimanta: document scris", 3)
