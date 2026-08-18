Assignment 4 (nanoC Parser)

Files:
- a4_230101119.l: Flex lexer specification
- a4_230101119.y: Yacc/Bison parser specification
- Makefile: Build and run automation
- a4_230101119_test.nc: Comprehensive positive test input
- a4_230101119_test_errors.nc: Negative lexer/error test input

WSL Build and Run:
1) cd /mnt/c/Users/tushay/OneDrive/Documents/College/IPLL/assgn4
2) make clean
3) make all
4) make run

Run on the negative test:
- ./a4_parser < a4_230101119_test_errors.nc

Generated outputs:
- a4_230101119_token.txt
- a4_230101119_st.txt

Equivalent manual commands:
- flex a4_230101119.l
- yacc -d a4_230101119.y
- gcc lex.yy.c y.tab.c -o a4_parser
- ./a4_parser < a4_230101119_test.nc
