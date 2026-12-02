%{
#include <stdio.h>
#include <string.h>

#include "html_builder.h"
#include "stats.h"

/* Every matched token passes through the statistics (line counting). */
#define YY_USER_ACTION stats_consume_input(yytext, yyleng);

/* Strips the surrounding quotes of an attribute value in place. */
static char *unquote(char *value, int length)
{
    if (length >= 2 && (value[0] == '"' || value[0] == '\'')) {
        value[length - 1] = '\0';
        return value + 1;
    }
    return value;
}
%}

%option noyywrap nounput noinput

%x TAG
%x ATTR_VALUE
%x COMMENT
%x SCRIPT
%x STYLE

NAME      [A-Za-z][A-Za-z0-9-]*
ATTR      [A-Za-z_:@][A-Za-z0-9_:.@-]*
WS        [ \t\r\n]+
DQ_VALUE  \"[^"]*\"
SQ_VALUE  \'[^']*\'
UQ_VALUE  [^ \t\r\n"'=<>`]+

%%

"<!--"                        { BEGIN(COMMENT); }
"<!"[Dd][Oo][Cc][Tt][Yy][Pp][Ee][^>]*">" {
                                builder_doctype(yytext);
                              }
"<?"[^>]*">"                   { /* processing instruction: ignored */ }
"<!"[^->][^>]*">"             { /* other declarations: ignored */ }
"<"{NAME}                     { builder_start_tag(yytext + 1); BEGIN(TAG); }
"</"{NAME}{WS}?">"            {
                                char *name = yytext + 2;
                                name[strcspn(name, " \t\r\n>")] = '\0';
                                builder_end_tag(name);
                              }
[^<]+                         { builder_text(yytext); }
"<"                           { builder_text(yytext); }

<COMMENT>"-->"                { BEGIN(INITIAL); }
<COMMENT>[^-]+                { /* comment body is discarded */ }
<COMMENT>"-"                  { /* single dash inside comment */ }

<TAG>{WS}                     { /* skip whitespace between attributes */ }
<TAG>{ATTR}                   { builder_attribute_name(yytext); }
<TAG>{WS}?"="{WS}?            { BEGIN(ATTR_VALUE); }
<TAG>"/>"                     { builder_end_start_tag(1); BEGIN(INITIAL); }
<TAG>">"                      {
                                /* script and style hold raw text, not markup */
                                switch (builder_end_start_tag(0)) {
                                case RAW_SCRIPT: BEGIN(SCRIPT); break;
                                case RAW_STYLE:  BEGIN(STYLE);  break;
                                default:         BEGIN(INITIAL); break;
                                }
                              }
<TAG>.                        { /* ignore unexpected characters */ }

<SCRIPT>"</"[Ss][Cc][Rr][Ii][Pp][Tt]{WS}?">" {
                                builder_end_tag("script");
                                BEGIN(INITIAL);
                              }
<SCRIPT>[^<]+|"<"             { builder_raw_text(yytext); }

<STYLE>"</"[Ss][Tt][Yy][Ll][Ee]{WS}?">" {
                                builder_end_tag("style");
                                BEGIN(INITIAL);
                              }
<STYLE>[^<]+|"<"              { builder_raw_text(yytext); }

<ATTR_VALUE>{DQ_VALUE}|{SQ_VALUE} {
                                builder_attribute_value(unquote(yytext, yyleng));
                                BEGIN(TAG);
                              }
<ATTR_VALUE>{UQ_VALUE}        { builder_attribute_value(yytext); BEGIN(TAG); }
<ATTR_VALUE>.|\n              { yyless(0); builder_attribute_value(""); BEGIN(TAG); }

%%
