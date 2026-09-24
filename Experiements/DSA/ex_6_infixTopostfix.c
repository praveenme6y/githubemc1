#include <stdio.h>
#include <ctype.h>

#define MAX 100

struct ArrayStack {
    char items[MAX];
    int top;
};

void initStack(struct ArrayStack *s) {
    s->top = -1;
}

int isEmpty(struct ArrayStack *s) {
    return s->top == -1;
}

void push(struct ArrayStack *s, char val) {
    if (s->top == MAX - 1) return;
    s->items[++(s->top)] = val;
}

char pop(struct ArrayStack *s) {
    if (isEmpty(s)) return '\0';
    return s->items[(s->top)--];
}

char stackTop(struct ArrayStack *s) {
    if (isEmpty(s)) return '\0';
    return s->items[s->top];
}

int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

void infixToPostfix(char *infix, char *postfix) {
    struct ArrayStack s;
    initStack(&s);
    int j = 0;
    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];

        if (isalnum(ch)) {
            postfix[j++] = ch;
        } else if (ch == '(') {
            push(&s, ch);
        } else if (ch == ')') {
            while (!isEmpty(&s) && stackTop(&s) != '(') {
                postfix[j++] = pop(&s);
            }
            pop(&s); // Remove '('
        } else { // Operator
            while (!isEmpty(&s) && precedence(stackTop(&s)) >= precedence(ch)) {
                postfix[j++] = pop(&s);
            }
            push(&s, ch);
        }
    }

    while (!isEmpty(&s)) {
        postfix[j++] = pop(&s);
    }
    postfix[j] = '\0';
}

int main() {
    char infix[MAX], postfix[MAX];

    printf("Enter Infix Expression: ");
    scanf("%s", infix);

    infixToPostfix(infix, postfix);
    printf("Postfix Expression: %s\n", postfix);

    return 0;
}
