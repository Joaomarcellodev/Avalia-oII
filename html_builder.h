#ifndef HTML_BUILDER_H
#define HTML_BUILDER_H

#include "html_tree.h"

/*
 * Builds the document tree from the events emitted by the scanner.
 * A pointer to the current open element works as the stack of open tags:
 * opening a tag descends into it and closing a tag goes back to its parent.
 */

void builder_init(void);

void builder_doctype(const char *declaration);
void builder_start_tag(const char *name);
void builder_attribute_name(const char *name);
void builder_attribute_value(const char *value);
void builder_end_start_tag(int self_closing);
void builder_end_tag(const char *name);
void builder_text(const char *text);

Node *builder_finish(void);

#endif /* HTML_BUILDER_H */
