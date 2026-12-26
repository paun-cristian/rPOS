def check(s):
    s.expect_exit(0)

    s.expect_stdout("Eroare la parsarea comenzii: InvalidOperation")
    s.expect_stdout_count("Eroare la parsarea comenzii: InvalidArguments", 6)

    s.expect_stderr("ID-ul mesei este in afara intervalului valid")
    s.expect_stderr("Masa este inchisa, nu se pot adauga comenzi")
    s.expect_stderr("Masa este deja deschisa")
    s.expect_stderr("Nu exista comanda curenta")
    s.expect_stderr("Masa nu are comenzi trimise, nu se poate emite nota de plata")
    s.expect_stderr("Produsul cu id 99 nu exista in meniu")
    s.expect_stderr("Produsul Supa crema nu este disponibil")
    s.expect_stderr("Masa are o comanda netrimisa, nu se poate emite nota de plata")
    s.expect_stderr("comanda nesalvata")
    s.expect_stderr("nu a fost emisa nota de plata")
    s.expect_stderr("Nota de plata a fost deja emisa")
    s.expect_stderr("Nota de plata a fost emisa, nu se mai pot adauga produse")
    s.expect_stderr("Error executing operation 'show-table': [MasaException] Masa este inchisa")
    s.expect_stderr("Masa este deja inchisa")

    s.expect_stdout("Masa 1: 1 x Bruschetta adaugat in comanda 1")
    s.expect_stdout("Masa 1: comanda 1 a fost trimisa spre procesare")
    s.expect_stdout_count("nota de plata a fost emisa", 1)
    s.expect_stdout("Masa 1 a fost inchisa")
    s.expect_stdout("Nu exista mese deschise")

    s.expect_file_contains("printers/receipts/table_1_receipt.txt", "Metoda de plata: Numerar")
    s.expect_no_file("printers/receipts/table_1_receipt_copy_1.txt")
