CC      = gcc
CFLAGS  = -Wall -Wextra -std=gnu99 -O2
LEX     = flex
TARGET  = html_analyzer
DIST    = trabalho-pratico-2-html-analyzer
SOURCES = Makefile README.md lexer.l main.c \
          html_tree.c html_tree.h html_builder.c html_builder.h \
          text_utils.c text_utils.h stats.c stats.h

OBJS    = main.o lex.yy.o html_tree.o html_builder.o text_utils.o stats.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

lex.yy.c: lexer.l
	$(LEX) -o $@ $<

lex.yy.o: lex.yy.c html_builder.h html_tree.h stats.h
	$(CC) $(CFLAGS) -Wno-unused-function -c -o $@ $<

main.o: main.c html_builder.h html_tree.h stats.h
html_tree.o: html_tree.c html_tree.h
html_builder.o: html_builder.c html_builder.h html_tree.h text_utils.h stats.h
text_utils.o: text_utils.c text_utils.h
stats.o: stats.c stats.h

test: $(TARGET)
	sh tests/run_tests.sh

# Compressed package with the source files, as required for delivery.
dist: clean
	rm -rf $(DIST) $(DIST).zip
	mkdir $(DIST)
	cp $(SOURCES) $(DIST)/
	cp -r tests $(DIST)/
	zip -qr $(DIST).zip $(DIST)
	rm -rf $(DIST)
	@echo "Created $(DIST).zip"

clean:
	rm -f $(TARGET) lex.yy.c *.o

.PHONY: all test dist clean
