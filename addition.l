
%{
#include <stdio.h>
#include <stdlib.h>

int num1, num2, count = 0;
%}

%%
[0-9]+  {
            if (count == 0)
                num1 = atoi(yytext);
            else
                num2 = atoi(yytext);

            count++;

            if (count == 2) {
                printf("Sum = %d\n", num1 + num2);
                count = 0;
                return 0;
            }
        }

[ \t\n]+    ;
.           { printf("Invalid input\n"); }
%%

int yywrap(void)
{
    return 1;
}

int main(void)
{
    printf("Enter two numbers: ");
    yylex();
    return 0;
}
