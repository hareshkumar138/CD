#include <stdio.h>
#include <string.h>

int main()
{
    char input[100];
    char stack[100][10];
    int top = -1;
    int i = 0;

    printf("Enter input string: ");
    scanf("%99s", input);

    printf("\nSTACK\t\tINPUT\t\tACTION\n");

    while (1)
    {
        // SHIFT operation
        if (input[i] != '\0')
        {
            if (input[i] == 'i' && input[i + 1] == 'd')
            {
                strcpy(stack[++top], "id");
                i += 2;
            }
            else if (input[i] == '+')
            {
                strcpy(stack[++top], "+");
                i++;
            }
            else
            {
                printf("REJECT\t\t%s\t\tInvalid String\n",
                       input + i);
                return 0;
            }

            stack[top + 1][0] = '\0';

            printf("%s\t\t%s\t\tSHIFT\n",
                   stack[0], input + i);
        }

        // REDUCE: T -> id
        if (top >= 0 && strcmp(stack[top], "id") == 0)
        {
            strcpy(stack[top], "T");

            printf("T\t\t%s\t\tREDUCE: T -> id\n",
                   input[i] ? input + i : "$");
        }

        // REDUCE: E -> E + T
        if (top >= 2 &&
            strcmp(stack[top - 2], "E") == 0 &&
            strcmp(stack[top - 1], "+") == 0 &&
            strcmp(stack[top], "T") == 0)
        {
            top = top - 2;
            strcpy(stack[top], "E");

            printf("E\t\t%s\t\tREDUCE: E -> E + T\n",
                   input[i] ? input + i : "$");
        }

        // REDUCE: E -> T
        else if (top >= 0 && strcmp(stack[top], "T") == 0)
        {
            strcpy(stack[top], "E");

            printf("E\t\t%s\t\tREDUCE: E -> T\n",
                   input[i] ? input + i : "$");
        }

        // ACCEPT
        if (input[i] == '\0' &&
            top == 0 &&
            strcmp(stack[top], "E") == 0)
        {
            printf("E\t\t$\t\tACCEPT\n");
            break;
        }

        // REJECT
        if (input[i] == '\0')
        {
            printf("REJECT\t\t$\t\tInvalid String\n");
            break;
        }
    }

    return 0;
}