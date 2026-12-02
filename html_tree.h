#ifndef HTML_TREE_H
#define HTML_TREE_H

#include <stdio.h>

/* Kinds of nodes stored in the document tree. */
typedef enum {
    NODE_ROOT,
    NODE_DOCTYPE,
    NODE_ELEMENT,
    NODE_TEXT
} NodeType;

/* Attribute of an element, stored as a name/value pair. */
typedef struct Attribute {
    char *name;
    char *value;             /* NULL for boolean attributes */
    struct Attribute *next;
} Attribute;

/* Node of the document tree (first-child / next-sibling representation). */
typedef struct Node {
    NodeType type;
    char *name;              /* tag name (elements only) */
    char *text;              /* text content or doctype declaration */
    int hidden;              /* text not displayed by the page (script/style) */
    Attribute *attrs;
    Attribute *last_attr;
    struct Node *parent;
    struct Node *first_child;
    struct Node *last_child;
    struct Node *next_sibling;
} Node;

Node *node_new(NodeType type);
Node *node_new_element(const char *name);
Node *node_new_text(const char *text);
Node *node_new_doctype(const char *declaration);

void node_add_attribute(Node *node, const char *name, const char *value);
void node_append_child(Node *parent, Node *child);

void tree_print(const Node *root, FILE *out);
void tree_free(Node *node);

#endif /* HTML_TREE_H */
