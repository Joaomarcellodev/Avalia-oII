%{
#include <stdio.h>
%}

%option noyywrap nounput noinput

%x TAG
%x COMMENT

NAME      [A-Za-z][A-Za-z0-9-]*
ATTR      [A-Za-z_:@][A-Za-z0-9_:.@-]*
WS        [ \t\r\n]+
DQ_VALUE  \"[^"]*\"
SQ_VALUE  \'[^']*\'
UQ_VALUE  [^ \t\r\n"'=<>`]+

%%

"<!--"                        { BEGIN(COMMENT); }
"<!"[Dd][Oo][Cc][Tt][Yy][Pp][Ee][^>]*">" {
                                printf("DOCTYPE: %s\n", yytext);
                              }
"<"{NAME}                     { printf("OPEN : %s\n", yytext + 1); BEGIN(TAG); }
"</"{NAME}{WS}?">"            { printf("CLOSE: %s\n", yytext); }
.|\n                          { /* ignore everything else for now */ }

<COMMENT>"-->"                { BEGIN(INITIAL); }
<COMMENT>[^-]+                { /* comment body is discarded */ }
<COMMENT>"-"                  { /* single dash inside comment */ }

<TAG>{WS}                     { /* skip whitespace between attributes */ }
<TAG>{ATTR}{WS}?={WS}?({DQ_VALUE}|{SQ_VALUE}|{UQ_VALUE}) {
                                printf("  ATTR : %s\n", yytext);
                              }
<TAG>{ATTR}                   { printf("  ATTR : %s (no value)\n", yytext); }
<TAG>"/>"                     { BEGIN(INITIAL); }
<TAG>">"                      { BEGIN(INITIAL); }
<TAG>.                        { /* ignore unexpected characters */ }

%%

int main(void)
{
    yylex();
    return 0;
}
