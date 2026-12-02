#include "html_tree.h"

#include <stdlib.h>
#include <string.h>

/* Duplicates a string aborting the program if memory is exhausted. */
static char *xstrdup(const char *s)
{
    char *copy;

    if (s == NULL)
        return NULL;

    copy = strdup(s);
    if (copy == NULL) {
        perror("strdup");
        exit(EXIT_FAILURE);
    }
    return copy;
}

Node *node_new(NodeType type)
{
    Node *node = calloc(1, sizeof(Node));

    if (node == NULL) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }
    node->type = type;
    return node;
}

Node *node_new_element(const char *name)
{
    Node *node = node_new(NODE_ELEMENT);
    node->name = xstrdup(name);
    return node;
}

Node *node_new_text(const char *text)
{
    Node *node = node_new(NODE_TEXT);
    node->text = xstrdup(text);
    return node;
}

Node *node_new_doctype(const char *declaration)
{
    Node *node = node_new(NODE_DOCTYPE);
    node->text = xstrdup(declaration);
    return node;
}

void node_add_attribute(Node *node, const char *name, const char *value)
{
    Attribute *attr = calloc(1, sizeof(Attribute));

    if (attr == NULL) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }
    attr->name = xstrdup(name);
    attr->value = xstrdup(value);

    if (node->last_attr == NULL)
        node->attrs = attr;
    else
        node->last_attr->next = attr;
    node->last_attr = attr;
}

void node_append_child(Node *parent, Node *child)
{
    child->parent = parent;
    if (parent->last_child == NULL)
        parent->first_child = child;
    else
        parent->last_child->next_sibling = child;
    parent->last_child = child;
}

#define PREFIX_MAX 4096

static void print_attributes(const Node *node, FILE *out)
{
    const Attribute *attr;

    for (attr = node->attrs; attr != NULL; attr = attr->next) {
        if (attr->value == NULL)
            fprintf(out, " %s", attr->name);
        else if (strchr(attr->value, '"') != NULL)
            /* keep the value readable when it contains double quotes */
            fprintf(out, " %s='%s'", attr->name, attr->value);
        else
            fprintf(out, " %s=\"%s\"", attr->name, attr->value);
    }
}

/* Prints the node label (tag, text or doctype) without line prefix. */
static void print_label(const Node *node, FILE *out)
{
    switch (node->type) {
    case NODE_DOCTYPE:
        fprintf(out, "%s", node->text);
        break;
    case NODE_TEXT:
        if (node->hidden)
            fprintf(out, "[%s]", node->text);
        else
            fprintf(out, "\"%s\"", node->text);
        break;
    case NODE_ELEMENT:
        fprintf(out, "<%s", node->name);
        print_attributes(node, out);
        fprintf(out, ">");
        break;
    case NODE_ROOT:
        break;
    }
    fprintf(out, "\n");
}

/*
 * Prints the children of a node drawing the branches of the tree.
 * prefix holds the vertical lines inherited from the ancestors.
 */
static void print_children(const Node *node, FILE *out, char *prefix, size_t length)
{
    const Node *child;

    for (child = node->first_child; child != NULL; child = child->next_sibling) {
        int last = child->next_sibling == NULL;
        const char *branch = last ? "\u2514\u2500\u2500 " : "\u251C\u2500\u2500 ";
        const char *stem = last ? "    " : "\u2502   ";
        size_t stem_length = strlen(stem);

        fprintf(out, "%s%s", prefix, branch);
        print_label(child, out);

        if (child->first_child == NULL)
            continue;

        if (length + stem_length < PREFIX_MAX) {
            memcpy(prefix + length, stem, stem_length + 1);
            print_children(child, out, prefix, length + stem_length);
            prefix[length] = '\0';
        } else {
            print_children(child, out, prefix, length);
        }
    }
}

void tree_print(const Node *root, FILE *out)
{
    char prefix[PREFIX_MAX] = "";
    const Node *child;

    if (root == NULL)
        return;

    /* Top-level nodes (doctype, html) are printed without branches. */
    for (child = root->first_child; child != NULL; child = child->next_sibling) {
        print_label(child, out);
        print_children(child, out, prefix, 0);
    }
}

void tree_free(Node *node)
{
    Node *child;
    Attribute *attr;

    if (node == NULL)
        return;

    child = node->first_child;
    while (child != NULL) {
        Node *next = child->next_sibling;
        tree_free(child);
        child = next;
    }

    attr = node->attrs;
    while (attr != NULL) {
        Attribute *next = attr->next;
        free(attr->name);
        free(attr->value);
        free(attr);
        attr = next;
    }

    free(node->name);
    free(node->text);
    free(node);
}
