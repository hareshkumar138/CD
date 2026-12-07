
%{
#include <stdio.h>
%}

%option noyywrap

%%
"//".*                  ;
"/*"([^*]|\*+[^*/])*\*+"/"  ;
\n                      { ECHO; }
.                       { ECHO; }
%%

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s input.c\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");

    if (yyin == NULL)
    {
        printf("Error opening input file!\n");
        return 1;
    }

    yylex();

    fclose(yyin);
    return 0;
}
