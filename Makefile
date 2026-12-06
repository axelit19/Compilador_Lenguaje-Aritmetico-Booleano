CC = gcc
CFLAGS = -Wall
FILE ?=

.PHONY: all run clean

all: compilador

compilador: parser.y lexer.l main.c semantica.c tabla_simbolos.c tac.c codegen.c
	bison -d parser.y
	flex lexer.l
	$(CC) $(CFLAGS) main.c parser.tab.c lex.yy.c semantica.c tabla_simbolos.c tac.c codegen.c -o compilador

run: compilador
	./compilador $(FILE)

clean:
	rm -f compilador parser.tab.c parser.tab.h lex.yy.c