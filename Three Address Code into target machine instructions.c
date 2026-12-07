#include <stdio.h>
#include <string.h>
int main(void)
{
    char result[20], op1[20], op2[20], oper;
    char tac[100];
    int i = 0;
    printf("Enter Three Address Code:\n");
    printf("Enter each statement on a separate line.\n");
    printf("Enter END to finish.\n");
    while (1)
    {
        if (fgets(tac, sizeof(tac), stdin) == NULL)
            break;

        if (strcmp(tac, "END\n") == 0 ||
            strcmp(tac, "END") == 0)
            break;
        /* Arithmetic instruction */
        if (sscanf(tac, "%19s = %19s %c %19s",
                   result, op1, &oper, op2) == 4)
        {
            printf("\nTarget Code:\n");
            printf("MOV R%d, %s\n", i, op1);

            switch (oper)
            {
                case '+':
                    printf("ADD R%d, %s\n", i, op2);
                    break;

                case '-':
                    printf("SUB R%d, %s\n", i, op2);
                    break;

                case '*':
                    printf("MUL R%d, %s\n", i, op2);
                    break;

                case '/':
                    printf("DIV R%d, %s\n", i, op2);
                    break;

                default:
                    printf("Invalid operator\n");
                    return 1;
            }

            printf("MOV %s, R%d\n", result, i);
        }
        /* Simple assignment instruction */
        else if (sscanf(tac, "%19s = %19s", result, op1) == 2)
        {
            printf("MOV %s, %s\n", result, op1);
        }
        else
        {
            printf("Invalid Three Address Code\n");
        }

        i++;
    }

    return 0;
}