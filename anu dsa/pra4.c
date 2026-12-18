
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define SIZE 100

// Stack structure
struct Stack
{
    int data[SIZE];
    int top;
};

// Initialize stack
void initialize(struct Stack *s)
{
    s->top = -1;
}

// Check if stack is empty
int isEmpty(struct Stack *s)
{
    return s->top == -1;
}

// Push operation
void push(struct Stack *s, int value)
{
    s->data[++s->top] = value;
}

// Pop operation
int pop(struct Stack *s)
{
    return s->data[s->top--];
}

// Return top element
int peek(struct Stack *s)
{
    return s->data[s->top];
}

// Check operator priority
int priority(char op)
{
    if (op == '^')
        return 3;
    else if (op == '*' || op == '/')
        return 2;
    else if (op == '+' || op == '-')
        return 1;

    return 0;
}

// Infix to Postfix conversion
void infixToPostfix(char infix[], char postfix[])
{
    struct Stack s;
    int i, j = 0;
    char ch;

    initialize(&s);

    for (i = 0; infix[i] != '\0'; i++)
    {
        ch = infix[i];

        if (isalnum(ch))
        {
            postfix[j++] = ch;
        }
        else if (ch == '(')
        {
            push(&s, ch);
        }
        else if (ch == ')')
        {
            while (!isEmpty(&s) && peek(&s) != '(')
            {
                postfix[j++] = pop(&s);
            }

            if (!isEmpty(&s))
                pop(&s);
        }
        else
        {
            while (!isEmpty(&s) &&
                   peek(&s) != '(' &&
                   priority(peek(&s)) >= priority(ch))
            {
                postfix[j++] = pop(&s);
            }

            push(&s, ch);
        }
    }

    while (!isEmpty(&s))
    {
        postfix[j++] = pop(&s);
    }

    postfix[j] = '\0';
}

// Perform calculation
int calculate(int a, int b, char op)
{
    switch (op)
    {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        case '^': return (int)pow(a, b);
    }

    return 0;
}

// Postfix evaluation
int evaluatePostfix(char postfix[])
{
    struct Stack s;
    int i, a, b;
    char ch;

    initialize(&s);

    for (i = 0; postfix[i] != '\0'; i++)
    {
        ch = postfix[i];

        if (isdigit(ch))
        {
            push(&s, ch - '0');
        }
        else
        {
            b = pop(&s);
            a = pop(&s);

            push(&s, calculate(a, b, ch));
        }
    }

    return pop(&s);
}

// Main function
int main()
{
    char infix[SIZE], postfix[SIZE];
    int result;

    printf("Enter Infix Expression: ");
    scanf("%99s", infix);

    infixToPostfix(infix, postfix);

    printf("\nInfix Expression: %s", infix);
    printf("\nPostfix Expression: %s", postfix);

    if (strspn(infix, "0123456789+-*/^()") == strlen(infix))
    {
        result = evaluatePostfix(postfix);
        printf("\nResult: %d\n", result);
    }
    else
    {
        printf("\nEvaluation is only supported for single-digit numbers.\n");
    }

    return 0;
}
