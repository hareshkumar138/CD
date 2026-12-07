
%{
#include <stdio.h>
%}

%%
"+="    { printf("Assignment Operator: +=\n"); }
"-="    { printf("Assignment Operator: -=\n"); }
"*="    { printf("Assignment Operator: *=\n"); }
"/="    { printf("Assignment Operator: /=\n"); }
"="     { printf("Assignment Operator: =\n"); }
.|\n    ;
%%

int main(void)
{
    printf("Enter the C statements:\n");
    yylex();
    return 0;
}

int yywrap(void)
{
    return 1;
}
