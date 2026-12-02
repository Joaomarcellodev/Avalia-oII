CC      = gcc
CFLAGS  = -Wall -Wextra -std=gnu99 -O2
LEX     = flex
TARGET  = html_analyzer

OBJS    = main.o lex.yy.o html_tree.o html_builder.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

lex.yy.c: lexer.l
	$(LEX) -o $@ $<

lex.yy.o: lex.yy.c html_builder.h html_tree.h
	$(CC) $(CFLAGS) -Wno-unused-function -c -o $@ $<

main.o: main.c html_builder.h html_tree.h
html_tree.o: html_tree.c html_tree.h
html_builder.o: html_builder.c html_builder.h html_tree.h

clean:
	rm -f $(TARGET) lex.yy.c *.o

.PHONY: all clean
