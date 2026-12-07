
%{
#include <stdio.h>

int line_number = 1;
%}

%%
.*\n    {
            printf("%d: %s", line_number++, yytext);
        }

.+      {
            printf("%d: %s\n", line_number++, yytext);
        }
%%

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s input.txt\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");

    if (yyin == NULL)
    {
        printf("Cannot open input file!\n");
        return 1;
    }

    yylex();

    fclose(yyin);
    return 0;
}

int yywrap(void)
{
    return 1;
}
