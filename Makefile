CC      = gcc
CFLAGS  = -Wall -Wextra -std=gnu99 -O2
LEX     = flex
TARGET  = html_analyzer

all: $(TARGET)

$(TARGET): lex.yy.c
	$(CC) $(CFLAGS) -o $@ $^

lex.yy.c: lexer.l
	$(LEX) $<

clean:
	rm -f $(TARGET) lex.yy.c *.o

.PHONY: all clean
