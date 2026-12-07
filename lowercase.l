%{
    //definitions
%}

%%
[a-z] {printf("%s is lowercase", yytext);}
\n    {return 0;}
.     {}
%%

int yywrap(){return 1;}

int main()
{
    printf("enter the lexeme:");
    yylex();
    return 0;
}
