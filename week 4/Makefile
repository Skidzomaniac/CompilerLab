LEX_FILE = a4_230101119.l
YACC_FILE = a4_230101119.y
PARSER_BIN = a4_parser
TEST_FILE = a4_230101119_test.nc

all: $(PARSER_BIN)

lex.yy.c: $(LEX_FILE)
	flex $(LEX_FILE)

y.tab.c y.tab.h: $(YACC_FILE)
	yacc -d $(YACC_FILE)

$(PARSER_BIN): lex.yy.c y.tab.c
	gcc lex.yy.c y.tab.c -o $(PARSER_BIN)

run: $(PARSER_BIN)
	./$(PARSER_BIN) < $(TEST_FILE)

clean:
	rm -f lex.yy.c y.tab.c y.tab.h $(PARSER_BIN)

.PHONY: all run clean
