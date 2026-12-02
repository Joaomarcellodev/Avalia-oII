#include "stats.h"

static long newlines;      /* '\n' characters seen so far */
static int last_char;      /* last character consumed, -1 when none */
static long tag_pairs;
static long content_chars;

void stats_reset(void)
{
    newlines = 0;
    last_char = -1;
    tag_pairs = 0;
    content_chars = 0;
}

void stats_consume_input(const char *text, int length)
{
    int i;

    for (i = 0; i < length; i++)
        if (text[i] == '\n')
            newlines++;
    if (length > 0)
        last_char = (unsigned char)text[length - 1];
}

void stats_add_tag_pair(void)
{
    tag_pairs++;
}

void stats_add_content(long chars)
{
    content_chars += chars;
}

Stats stats_get(void)
{
    Stats stats;

    /* A last line without a trailing newline still counts as a line. */
    stats.lines = newlines;
    if (last_char != -1 && last_char != '\n')
        stats.lines++;

    stats.tag_pairs = tag_pairs;
    stats.content_chars = content_chars;
    return stats;
}

void stats_print(FILE *out)
{
    Stats stats = stats_get();

    fprintf(out, "\u25CF Quantidade de pares de tags HTML: %ld;\n", stats.tag_pairs);
    fprintf(out, "\u25CF Quantidade de linhas: %ld;\n", stats.lines);
    fprintf(out, "\u25CF Quantidade de caracteres do conteúdo: %ld.\n", stats.content_chars);
}
