#include "html_builder.h"
#include "stats.h"
#include "text_utils.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

static Node *root;          /* document root */
static Node *current;       /* innermost open element */
static Node *pending;       /* element whose start tag is being read */
static char *pending_attr;  /* attribute name waiting for a value */
static char *raw_buffer;    /* script/style text read so far */
static size_t raw_length;

/* Elements that never have an end tag (HTML void elements). */
static const char *const VOID_ELEMENTS[] = {
    "area", "base", "br", "col", "embed", "hr", "img", "input",
    "link", "meta", "param", "source", "track", "wbr", NULL
};

static int is_void_element(const char *name)
{
    int i;

    for (i = 0; VOID_ELEMENTS[i] != NULL; i++)
        if (strcasecmp(name, VOID_ELEMENTS[i]) == 0)
            return 1;
    return 0;
}

static char *lowercase_copy(const char *s)
{
    char *copy = strdup(s);
    char *p;

    if (copy == NULL) {
        perror("strdup");
        exit(EXIT_FAILURE);
    }
    for (p = copy; *p != '\0'; p++)
        *p = (char)tolower((unsigned char)*p);
    return copy;
}

/* Stores an attribute that was declared without a value (boolean). */
static void flush_pending_attribute(void)
{
    if (pending != NULL && pending_attr != NULL)
        node_add_attribute(pending, pending_attr, NULL);
    free(pending_attr);
    pending_attr = NULL;
}

/* Adds the accumulated script/style text as a hidden text node. */
static void flush_raw_text(void)
{
    char *normalized;
    Node *node;

    if (raw_buffer == NULL)
        return;

    normalized = normalize_whitespace(raw_buffer);
    free(raw_buffer);
    raw_buffer = NULL;
    raw_length = 0;

    if (normalized == NULL)
        return;

    /* Scripts and styles are shown in the tree but are not page content. */
    node = node_new_text(normalized);
    node->hidden = 1;
    node_append_child(current, node);
    free(normalized);
}

void builder_init(void)
{
    root = node_new(NODE_ROOT);
    current = root;
    pending = NULL;
    pending_attr = NULL;
    raw_buffer = NULL;
    raw_length = 0;
}

void builder_doctype(const char *declaration)
{
    node_append_child(current, node_new_doctype(declaration));
}

void builder_start_tag(const char *name)
{
    char *lower = lowercase_copy(name);

    pending = node_new_element(lower);
    free(lower);
    node_append_child(current, pending);
}

void builder_attribute_name(const char *name)
{
    flush_pending_attribute();
    pending_attr = lowercase_copy(name);
}

void builder_attribute_value(const char *value)
{
    if (pending != NULL && pending_attr != NULL)
        node_add_attribute(pending, pending_attr, value);
    free(pending_attr);
    pending_attr = NULL;
}

RawTextKind builder_end_start_tag(int self_closing)
{
    RawTextKind kind = RAW_NONE;

    flush_pending_attribute();
    if (pending == NULL)
        return RAW_NONE;

    /* br and img have no end tag but are counted as a pair. */
    if (strcmp(pending->name, "br") == 0 || strcmp(pending->name, "img") == 0)
        stats_add_tag_pair();

    /* Void and self-closing elements cannot have children. */
    if (!self_closing && !is_void_element(pending->name)) {
        current = pending;
        if (strcmp(pending->name, "script") == 0)
            kind = RAW_SCRIPT;
        else if (strcmp(pending->name, "style") == 0)
            kind = RAW_STYLE;
    }
    pending = NULL;
    return kind;
}

void builder_end_tag(const char *name)
{
    Node *node;

    flush_raw_text();

    /* Look for the nearest open element with the same name. */
    for (node = current; node != NULL && node != root; node = node->parent) {
        if (strcasecmp(node->name, name) == 0) {
            stats_add_tag_pair();
            current = node->parent;
            return;
        }
    }
    /* Unmatched closing tag: ignored, documents are assumed well formed. */
}

void builder_text(const char *text)
{
    char *normalized = normalize_whitespace(text);

    /* Whitespace used only to indent the source is not content. */
    if (normalized == NULL)
        return;
    node_append_child(current, node_new_text(normalized));
    stats_add_content(display_length(normalized));
    free(normalized);
}

void builder_raw_text(const char *text)
{
    size_t length = strlen(text);
    char *grown = realloc(raw_buffer, raw_length + length + 1);

    /* The scanner may deliver raw text in several pieces: join them. */
    if (grown == NULL) {
        perror("realloc");
        exit(EXIT_FAILURE);
    }
    raw_buffer = grown;
    memcpy(raw_buffer + raw_length, text, length + 1);
    raw_length += length;
}

Node *builder_finish(void)
{
    Node *result = root;

    flush_pending_attribute();
    flush_raw_text();
    root = current = pending = NULL;
    return result;
}
