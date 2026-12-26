def check(s):
    s.expect_exit(1)
    s.expect_stderr("Nu se poate deschide fisierul de meniu")
