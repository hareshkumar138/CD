%{
#include <stdio.h>
#include <string.h>

char words[100][50];
int count[100];
int n = 0;
int i, found;
%}

%%
[a-zA-Z]+ {
    found = 0;

    for (i = 0; i < n; i++) {
        if (strcmp(words[i], yytext) == 0) {
            count[i]++;
            found = 1;
            break;
        }
    }

    if (!found && n < 100) {
        strcpy(words[n], yytext);
        count[n] = 1;
        n++;
    }
}

[ \t\n]+    ;
.           ;
%%

int main()
{
    printf("Enter the input text (Ctrl+D to stop):\n");
    yylex();

    printf("\nWord Frequency:\n");
    for (i = 0; i < n; i++) {
        printf("%s : %d\n", words[i], count[i]);
    }

    return 0;
}

int yywrap()
{
    return 1;
}