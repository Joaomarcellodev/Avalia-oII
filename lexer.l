%{
#include <stdio.h>
%}

%option noyywrap nounput noinput

NAME    [A-Za-z][A-Za-z0-9-]*

%%

"<"{NAME}">"      { printf("OPEN : %s\n", yytext); }
"</"{NAME}">"     { printf("CLOSE: %s\n", yytext); }
.|\n              { /* ignore everything else for now */ }

%%

int main(void)
{
    yylex();
    return 0;
}
