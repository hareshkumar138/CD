#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

int main()
{
    char exp[100];
    int stack[100];
    int top = -1;
    int i = 0, num;

    printf("Enter expression: ");

    if (fgets(exp, sizeof(exp), stdin) == NULL)
    {
        printf("Input error!\n");
        return 1;
    }

    // Scan the expression
    while (exp[i] != '\0')
    {
        if (isspace((unsigned char)exp[i]))
        {
            i++;
        }
        else if (isdigit((unsigned char)exp[i]))
        {
            num = 0;

            // Read complete number
            while (isdigit((unsigned char)exp[i]))
            {
                num = num * 10 + (exp[i] - '0');
                i++;
            }

            // T -> num
            stack[++top] = num;
        }
        else if (exp[i] == '+')
        {
            i++;
        }
        else
        {
            printf("Invalid expression!\n");
            return 1;
        }

        if (top >= 99)
        {
            printf("Expression too long!\n");
            return 1;
        }
    }

    // Check for empty expression
    if (top == -1)
    {
        printf("Invalid expression!\n");
        return 1;
    }

    // Bottom-up evaluation: E -> E + T
    while (top > 0)
    {
        int t = stack[top--];
        int e = stack[top];

        stack[top] = e + t;
    }

    // E -> T
    printf("Value of E = %d\n", stack[top]);

    return 0;
}