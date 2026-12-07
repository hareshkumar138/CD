
%{
#include <stdio.h>

int identifier_count = 0;
%}

%option noyywrap

%%
"int"|"float"|"char"|"double"|"void"|"if"|"else"|"while"|"for"|"return"|"main"|"break"|"continue"|"do"|"switch"|"case"|"default"|"long"|"short"|"const"|"static"|"unsigned"|"signed"|"sizeof"
                    ;

"//".*              ;
"/*"([^*]|\*+[^*/])*\*+"/"   ;

[0-9]+              ;
[A-Za-z_][A-Za-z0-9_]*  { identifier_count++; }

[ \t\n]+            ;
.                   ;
%%

int main(void)
{
    extern FILE *yyin;

    yyin = fopen("a.c", "r");

    if (yyin == NULL)
    {
        printf("Error opening a.c file!\n");
        return 1;
    }

    yylex();

    printf("Total number of identifiers: %d\n", identifier_count);

    fclose(yyin);
    return 0;
}
