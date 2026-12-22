#include <stdio.h>
#include <ctype.h>

int stack[100];
int top = -1;

void push(int x) { stack[++top] = x; }
int  pop()       { return stack[top--]; }
int  peek()      { return stack[top]; }
int  isEmpty()   { return top == -1; }


int priority(char op) {
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;   // '('
}

void convert(char infix[], char postfix[]) {
    int i, j = 0;

    for (i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];

        if (isdigit(ch)) {                 
            postfix[j++] = ch;
        }
        else if (ch == '(') {           
            push(ch);
        }
        else if (ch == ')') {            
            while (peek() != '(')
                postfix[j++] = pop();
            pop();                         
        }
        else {                           
            while (!isEmpty() && priority(peek()) >= priority(ch))
                postfix[j++] = pop();
            push(ch);
        }
    }

    while (!isEmpty())                  
        postfix[j++] = pop();

    postfix[j] = '\0';
}

// ----- Step 2: Evaluate Postfix -----
int evaluate(char postfix[]) {
    int i;

    for (i = 0; postfix[i] != '\0'; i++) {
        char ch = postfix[i];

        if (isdigit(ch)) {
            push(ch - '0');                
        }
        else {
            int b = pop();               
            int a = pop();                 

            if (ch == '+') push(a + b);
            if (ch == '-') push(a - b);
            if (ch == '*') push(a * b);
            if (ch == '/') push(a / b);
        }
    }
    return pop();
}

int main() {
    char infix[100], postfix[100];

    printf("Enter infix expression: ");
    scanf("%99s", infix);

    convert(infix, postfix);

    printf("Postfix: %s\n", postfix);
    printf("Result: %d\n", evaluate(postfix));
    return 0;
}