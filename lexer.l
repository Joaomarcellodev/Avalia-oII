%{
#include <stdio.h>
%}

%option noyywrap nounput noinput

%%

"<html>"    { printf("TAG: %s\n", yytext); }
.|\n        { /* ignore everything else for now */ }

%%

int main(void)
{
    yylex();
    return 0;
}
