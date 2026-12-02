#ifndef TEXT_UTILS_H
#define TEXT_UTILS_H

#include <stddef.h>

/*
 * Returns a newly allocated copy of text where every run of whitespace is
 * replaced by a single space and leading/trailing whitespace is removed,
 * mimicking how browsers render text. Returns NULL when nothing remains.
 */
char *normalize_whitespace(const char *text);

/*
 * Number of characters (Unicode code points) of a UTF-8 string, so that
 * accented letters such as "ç" or "ã" count as one character each.
 */
long utf8_length(const char *text);

/*
 * Number of characters a text shows on the page: like utf8_length, but each
 * character reference (&amp;, &nbsp;, &#169;, &#xA9;) counts as a single
 * character, since the browser renders it as one.
 */
long display_length(const char *text);

#endif /* TEXT_UTILS_H */
