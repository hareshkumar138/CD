
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct Node
{
    char name[10];
    int val;
    struct Node *left;
    struct Node *right;
} Node;

// Function to create a new node
Node* createNode(char *name, int val, Node *left, Node *right)
{
    Node *n = (Node*)malloc(sizeof(Node));

    if (n == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    snprintf(n->name, sizeof(n->name), "%s", name);

    n->val = val;
    n->left = left;
    n->right = right;

    return n;
}

// Function to parse T -> num
Node* parseT(char **s)
{
    int num = 0;

    // Ignore spaces
    while (isspace((unsigned char)**s))
    {
        (*s)++;
    }

    // Read number
    if (!isdigit((unsigned char)**s))
    {
        printf("Invalid expression!\n");
        exit(1);
    }

    while (isdigit((unsigned char)**s))
    {
        num = num * 10 + (**s - '0');
        (*s)++;
    }

    Node *numNode = createNode("num", num, NULL, NULL);

    return createNode("T", num, numNode, NULL);
}

// Function to parse E -> E + T | T
Node* parseE(char **s)
{
    Node *left = parseT(s);

    while (1)
    {
        // Ignore spaces
        while (isspace((unsigned char)**s))
        {
            (*s)++;
        }

        if (**s != '+')
        {
            break;
        }

        (*s)++;

        Node *right = parseT(s);

        int result = left->val + right->val;

        left = createNode("E", result, left, right);
    }

    return left;
}

// Function to display annotated parse tree
void display(Node *root, int level)
{
    if (root == NULL)
    {
        return;
    }

    for (int i = 0; i < level; i++)
    {
        printf("  ");
    }

    printf("%s = %d\n", root->name, root->val);

    display(root->left, level + 1);
    display(root->right, level + 1);
}

// Function to free allocated memory
void freeTree(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

// Main function
int main()
{
    char expression[100];
    char *s;
    Node *root;

    printf("Enter arithmetic expression: ");

    if (fgets(expression, sizeof(expression), stdin) == NULL)
    {
        printf("Input error!\n");
        return 1;
    }

    s = expression;

    // Construct parse tree
    root = parseE(&s);

    // Check for invalid remaining characters
    while (isspace((unsigned char)*s))
    {
        s++;
    }

    if (*s != '\0')
    {
        printf("Invalid expression!\n");
        freeTree(root);
        return 1;
    }

    // Display parse tree
    printf("\nAnnotated Parse Tree:\n");
    display(root, 0);

    // Display evaluated result
    printf("\nFinal Evaluated Value = %d\n", root->val);

    // Free memory
    freeTree(root);

    return 0;
}
