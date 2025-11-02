
#include <stdio.h>
#include <stdlib.h>

#define SIZE 30

void evaluate();
void push(char);
char pop();
int prec(char);

char infix[SIZE], postfix[SIZE], stack[SIZE];
int top = -1;

// Main function
int main()
{
    printf("\nEnter the valid infix expression: ");
    scanf("%s", infix);

    evaluate();

    printf("\nThe entered infix expression is: %s\n", infix);
    printf("The corresponding postfix expression is: %s\n", postfix);

    return 0;
}

// Function to convert infix to postfix
void evaluate()
{
    int i = 0, j = 0;
    char symb, temp;

    push('#'); // Push sentinel

    for (i = 0; infix[i] != '\0'; i++)
    {
        symb = infix[i];

        switch (symb)
        {
        case '(':
            push(symb);
            break;

        case ')':
            temp = pop();
            while (temp != '(')
            {
                postfix[j++] = temp;
                temp = pop();
            }
            break;

        case '+':
        case '-':
        case '*':
        case '/':
        case '%':
        case '^':
        case '$': // for exponentiation
            while (prec(stack[top]) >= prec(symb))
            {
                temp = pop();
                postfix[j++] = temp;
            }
            push(symb);
            break;

        default:
            postfix[j++] = symb; // operand
            break;
        }
    }

    // Pop remaining operators
    while (top > 0)
    {
        temp = pop();
        postfix[j++] = temp;
    }

    postfix[j] = '\0';
}

// Push function
void push(char item)
{
    if (top >= SIZE - 1)
    {
        printf("Stack overflow!\n");
        exit(1);
    }
    stack[++top] = item;
}

// Pop function
char pop()
{
    if (top < 0)
    {
        printf("Stack underflow!\n");
        exit(1);
    }
    return stack[top--];
}

// Precedence function
int prec(char symb)
{
    int p;
    switch (symb)
    {
    case '#':
        p = -1;
        break;
    case '(':
    case ')':
        p = 0;
        break;
    case '+':
    case '-':
        p = 1;
        break;
    case '*':
    case '/':
    case '%':
        p = 2;
        break;
    case '^':
    case '$':
        p = 3;
        break;
    default:
        p = 0;
        break;
    }
    return p;
}
