#include "text_utils.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *normalize_whitespace(const char *text)
{
    size_t length = strlen(text);
    char *result = malloc(length + 1);
    size_t out = 0;
    int pending_space = 0;
    const char *p;

    if (result == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    for (p = text; *p != '\0'; p++) {
        if (isspace((unsigned char)*p)) {
            pending_space = 1;
            continue;
        }
        if (pending_space && out > 0)
            result[out++] = ' ';
        pending_space = 0;
        result[out++] = *p;
    }
    result[out] = '\0';

    if (out == 0) {
        free(result);
        return NULL;
    }
    return result;
}

long utf8_length(const char *text)
{
    long count = 0;
    const unsigned char *p;

    /* Continuation bytes have the form 10xxxxxx and are not counted. */
    for (p = (const unsigned char *)text; *p != '\0'; p++)
        if ((*p & 0xC0) != 0x80)
            count++;
    return count;
}
