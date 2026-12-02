#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define MAX 100

char stack[MAX];
int top = -1;

void push(char ch)
{
    if (top < MAX - 1)
        stack[++top] = ch;
}

char pop()
{
    return stack[top--];
}

int precedence(char op)
{
    if (op == '^') return 3;
    if (op == '*' || op == '/' || op == '%') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

int isoperator(char ch)
{
    return ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '%' || ch == '^';
}

int ismatching(char open, char close)
{
    return (open == '(' && close == ')') ||
           (open == '{' && close == '}') ||
           (open == '[' && close == ']');
}

int convert(char infix[], char postfix[])
{
    int i = 0, j = 0;
    int expectoperand = 1;
    top = -1;

    while (infix[i] != '\0')
    {
        char ch = infix[i];

        if (isalnum((unsigned char)ch))
        {
            if (!expectoperand)
                return 0;
            while (isalnum((unsigned char)infix[i]))
                postfix[j++] = infix[i++];
            postfix[j++] = ' ';
            expectoperand = 0;
            continue;
        }

        if (ch == '(' || ch == '{' || ch == '[')
        {
            if (!expectoperand)
                return 0;
            push(ch);
        }
        else if (ch == ')' || ch == '}' || ch == ']')
        {
            if (expectoperand)
                return 0;
            while (top != -1 &&
                   stack[top] != '(' &&
                   stack[top] != '{' &&
                   stack[top] != '[')
            {
                postfix[j++] = pop();
                postfix[j++] = ' ';
            }
            if (top == -1 || !ismatching(stack[top], ch))
                return 0;
            pop();
        }
        else if (isoperator(ch))
        {
            if (expectoperand)
                return 0;
            while (top != -1 && isoperator(stack[top]) &&
                   (precedence(stack[top]) > precedence(ch) ||
                    (precedence(stack[top]) == precedence(ch) && ch != '^')))
            {
                postfix[j++] = pop();
                postfix[j++] = ' ';
            }
            push(ch);
            expectoperand = 1;
        }
        else
        {
            return 0;
        }
        i++;
    }

    if (expectoperand)
        return 0;

    while (top != -1)
    {
        if (stack[top] == '(' || stack[top] == '{' || stack[top] == '[')
            return 0;
        postfix[j++] = pop();
        postfix[j++] = ' ';
    }
    postfix[j] = '\0';
    return 1;
}

int main()
{
    char infix[MAX], postfix[2 * MAX];

    printf("Enter an infix expression: ");
    fgets(infix, MAX, stdin);
    infix[strcspn(infix, "\n")] = '\0';

    if (convert(infix, postfix))
    {
        printf("Valid expression\n");
        printf("Postfix expression: %s\n", postfix);
    }
    else
    {
        printf("Invalid expression!\n");
    }
    return 0;
}
