#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 100
#define LEN 100

int main(void)
{
    char code[MAX][LEN];
    char lhs[MAX][LEN];
    char rhs[MAX][LEN];
    int live[MAX] = {0};
    int n = 0, i, j;
    char line[LEN];

    printf("Enter Three Address Code statements:\n");
    printf("Enter END to finish:\n");

    while (n < MAX && fgets(line, sizeof(line), stdin))
    {
        line[strcspn(line, "\n")] = '\0';

        if (strcmp(line, "END") == 0)
            break;

        if (strlen(line) == 0)
            continue;

        strcpy(code[n], line);

        char *equal = strchr(line, '=');

        if (equal != NULL)
        {
            *equal = '\0';
            sscanf(line, "%99s", lhs[n]);

            while (isspace((unsigned char)*++equal))
                ;

            strcpy(rhs[n], equal);
        }
        else
        {
            lhs[n][0] = '\0';
            rhs[n][0] = '\0';
        }

        n++;
    }

    /* Mark final outputs as live */
    for (i = 0; i < n; i++)
    {
        if (strcmp(lhs[i], "x") == 0 ||
            strcmp(lhs[i], "y") == 0 ||
            lhs[i][0] == '\0')
        {
            live[i] = 1;
        }
    }

    /* Trace dependencies backwards */
    for (i = n - 1; i >= 0; i--)
    {
        if (live[i])
        {
            char *p = rhs[i];

            while (*p)
            {
                if (isalpha((unsigned char)*p) || *p == '_')
                {
                    char var[LEN];
                    int k = 0;

                    while (isalnum((unsigned char)*p) ||
                           *p == '_')
                    {
                        if (k < LEN - 1)
                            var[k++] = *p;
                        p++;
                    }

                    var[k] = '\0';

                    for (j = i - 1; j >= 0; j--)
                    {
                        if (strcmp(lhs[j], var) == 0)
                        {
                            live[j] = 1;
                            break;
                        }
                    }
                }
                else
                {
                    p++;
                }
            }
        }
    }

    printf("\nOptimized Three Address Code:\n");

    for (i = 0; i < n; i++)
    {
        if (live[i])
            printf("%s\n", code[i]);
    }

    return 0;
}