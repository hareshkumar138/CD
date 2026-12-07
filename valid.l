
%{
#include <stdio.h>
%}

%option noyywrap

%%
[A-Za-z_][A-Za-z0-9_]*\n? {
    printf("Valid\n");
    return 0;
}

[^\n]+\n? {
    printf("Invalid\n");
    return 0;
}

\n {
    printf("Invalid\n");
    return 0;
}
%%

int main(void)
{
    printf("Enter an identifier: ");
    yylex();
    return 0;
}
