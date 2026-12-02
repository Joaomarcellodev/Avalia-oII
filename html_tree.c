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

#define INDENT_WIDTH 2

static void print_indent(FILE *out, int depth)
{
    fprintf(out, "%*s", depth * INDENT_WIDTH, "");
}

static void print_attributes(const Node *node, FILE *out)
{
    const Attribute *attr;

    for (attr = node->attrs; attr != NULL; attr = attr->next) {
        if (attr->value != NULL)
            fprintf(out, " %s=\"%s\"", attr->name, attr->value);
        else
            fprintf(out, " %s", attr->name);
    }
}

static void print_node(const Node *node, FILE *out, int depth)
{
    const Node *child;

    switch (node->type) {
    case NODE_ROOT:
        for (child = node->first_child; child != NULL; child = child->next_sibling)
            print_node(child, out, depth);
        return;

    case NODE_DOCTYPE:
        print_indent(out, depth);
        fprintf(out, "%s\n", node->text);
        return;

    case NODE_TEXT:
        print_indent(out, depth);
        if (node->hidden)
            fprintf(out, "[%s]\n", node->text);
        else
            fprintf(out, "\"%s\"\n", node->text);
        return;

    case NODE_ELEMENT:
        print_indent(out, depth);
        fprintf(out, "<%s", node->name);
        print_attributes(node, out);
        fprintf(out, ">\n");
        for (child = node->first_child; child != NULL; child = child->next_sibling)
            print_node(child, out, depth + 1);
        return;
    }
}

void tree_print(const Node *root, FILE *out)
{
    if (root != NULL)
        print_node(root, out, 0);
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
