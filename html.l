%{
#include <stdio.h>
%}

%%
\<\/?[A-Za-z][A-Za-z0-9]*[^<>]*\> {
    printf("HTML Tag: %s\n", yytext);
}

.|\n    ;
%%

int main(int argc, char *argv[])
{
    if (argc > 1)
    {
        yyin = fopen(argv[1], "r");

        if (yyin == NULL)
        {
            printf("Cannot open input file!\n");
            return 1;
        }
    }

    printf("HTML Tags:\n");
    yylex();

    if (argc > 1)
        fclose(yyin);

    return 0;
}

int yywrap(void)
{
    return 1;
}