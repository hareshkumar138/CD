#include <stdio.h>
int main()
{
    char result[20], op1[20], op2[20], oper;
    char tac[100];
    printf("Enter a TAC statement: ");
    fgets(tac, sizeof(tac), stdin);
    if (sscanf(tac, "%19s = %19s %c %19s",
               result, op1, &oper, op2) == 4)
    {
        printf("\nResult  = %s\n", result);
        printf("Operand1 = %s\n", op1);
        printf("Operator = %c\n", oper);
        printf("Operand2 = %s\n", op2);
    }
    else
    {
        printf("Invalid arithmetic TAC statement.\n");
    }
    return 0;
}