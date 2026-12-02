#include <stdio.h>
#include <stdlib.h>

#include "html_builder.h"
#include "html_tree.h"
#include "stats.h"

extern FILE *yyin;
extern int yylex(void);
extern int yylex_destroy(void);

int main(int argc, char *argv[])
{
    Node *document;

    if (argc > 2) {
        fprintf(stderr, "Usage: %s [file.html]\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (argc == 2) {
        yyin = fopen(argv[1], "r");
        if (yyin == NULL) {
            perror(argv[1]);
            return EXIT_FAILURE;
        }
    } else {
        yyin = stdin;
    }

    stats_reset();
    builder_init();
    yylex();
    document = builder_finish();

    tree_print(document, stdout);
    printf("\n");
    stats_print(stdout);

    tree_free(document);
    if (yyin != stdin)
        fclose(yyin);
    yylex_destroy();
    return EXIT_SUCCESS;
}
