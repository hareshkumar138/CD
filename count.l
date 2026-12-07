
%{
#include <stdio.h>

int vowels = 0, consonants = 0;
int digits = 0, alphabets = 0;
int uppercase = 0, lowercase = 0;
int special = 0;
%}

%option noyywrap

%%
[AEIOU] {
    vowels++;
    alphabets++;
    uppercase++;
}

[aeiou] {
    vowels++;
    alphabets++;
    lowercase++;
}

[A-Z] {
    consonants++;
    alphabets++;
    uppercase++;
}

[a-z] {
    consonants++;
    alphabets++;
    lowercase++;
}

[0-9]   { digits++; }

[ \t\n]+    ;

.       { special++; }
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
        printf("Error opening input file!\n");
        return 1;
    }

    yylex();

    printf("\nVowels: %d\n", vowels);
    printf("Consonants: %d\n", consonants);
    printf("Digits: %d\n", digits);
    printf("Alphabetic characters: %d\n", alphabets);
    printf("Uppercase letters: %d\n", uppercase);
    printf("Lowercase letters: %d\n", lowercase);
    printf("Special characters: %d\n", special);

    fclose(yyin);
    return 0;
}
