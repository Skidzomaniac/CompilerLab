CC = gcc
FLEX = flex
ROLL = 230101119
LEX_FILE = a3_$(ROLL).l
TEST_FILE = a3_$(ROLL)_test.nc
TOKEN_FILE = a3_$(ROLL)_token.txt
ST_FILE = a3_$(ROLL)_st.txt

TARGET = lexer

all: $(TARGET)

$(TARGET): lex.yy.c
	$(CC) lex.yy.c -lfl -o $(TARGET)

lex.yy.c: $(LEX_FILE)
	$(FLEX) $(LEX_FILE)

run: $(TARGET) $(TEST_FILE)
	./$(TARGET) $(TEST_FILE)

clean:
	rm -f lex.yy.c $(TARGET) $(TOKEN_FILE) $(ST_FILE)

.PHONY: all run clean
