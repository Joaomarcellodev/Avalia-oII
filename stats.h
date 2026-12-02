#ifndef STATS_H
#define STATS_H

#include <stdio.h>

/* Statistics collected while the document is scanned. */
typedef struct {
    long lines;          /* total number of lines of the input */
    long tag_pairs;      /* opening/closing pairs (br and img count as one) */
    long content_chars;  /* characters of the text displayed by the page */
} Stats;

void stats_reset(void);

/* Feeds raw input consumed by the scanner, used to count lines. */
void stats_consume_input(const char *text, int length);

void stats_add_tag_pair(void);
void stats_add_content(long chars);

Stats stats_get(void);
void stats_print(FILE *out);

#endif /* STATS_H */
