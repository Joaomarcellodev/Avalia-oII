#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>

#include "html_builder.h"
#include "html_tree.h"
#include "stats.h"

extern FILE *yyin;
extern int yylex(void);
extern int yylex_destroy(void);

static void print_usage(FILE *out, const char *program)
{
    fprintf(out,
            "Uso: %s [arquivo.html]\n"
            "Analisa um documento HTML e exibe sua estrutura hierárquica\n"
            "e estatísticas. Sem arquivo, o documento é lido da entrada padrão.\n",
            program);
}

/* Returns non-zero when the file name ends with .html or .htm. */
static int has_html_extension(const char *path)
{
    const char *dot = strrchr(path, '.');

    return dot != NULL && (strcasecmp(dot, ".html") == 0 || strcasecmp(dot, ".htm") == 0);
}

int main(int argc, char *argv[])
{
    Node *document;

    if (argc > 2) {
        print_usage(stderr, argv[0]);
        return EXIT_FAILURE;
    }

    if (argc == 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
        print_usage(stdout, argv[0]);
        return EXIT_SUCCESS;
    }

    if (argc == 2) {
        if (!has_html_extension(argv[1]))
            fprintf(stderr, "Aviso: '%s' não possui extensão .html\n", argv[1]);

        yyin = fopen(argv[1], "r");
        if (yyin == NULL) {
            perror(argv[1]);
            return EXIT_FAILURE;
        }
    } else {
        yyin = stdin;
        if (isatty(STDIN_FILENO))
            fprintf(stderr, "Digite o documento HTML (Ctrl+D para finalizar):\n");
    }

    stats_reset();
    builder_init();
    yylex();
    document = builder_finish();

    printf("===== ESTRUTURA HIERÁRQUICA =====\n\n");
    tree_print(document, stdout);

    printf("\n=========== ESTATÍSTICAS ===========\n\n");
    stats_print(stdout);

    tree_free(document);
    if (yyin != stdin)
        fclose(yyin);
    yylex_destroy();
    return EXIT_SUCCESS;
}
