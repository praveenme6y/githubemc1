#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// Node structure for character stack
struct CharNode {
    char data;
    struct CharNode *next;
};

struct CharStack {
    struct CharNode *top;
};

void initCharStack(struct CharStack *s) {
    s->top = NULL;
}

int isCharEmpty(struct CharStack *s) {
    return s->top == NULL;
}

void pushChar(struct CharStack *s, char value) {
    struct CharNode *newNode = (struct CharNode *)malloc(sizeof(struct CharNode));
    if (newNode == NULL) return;
    newNode->data = value;
    newNode->next = s->top;
    s->top = newNode;
}

char popChar(struct CharStack *s) {
    if (isCharEmpty(s)) return '\0';
    struct CharNode *temp = s->top;
    char poppedVal = temp->data;
    s->top = s->top->next;
    free(temp);
    return poppedVal;
}

char stackTopChar(struct CharStack *s) {
    if (isCharEmpty(s)) return '\0';
    return s->top->data;
}

int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

void infixToPostfix(char *infix, char *postfix) {
    struct CharStack s;
    initCharStack(&s);
    int j = 0;

    for (int i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];

        if (isalnum(ch)) {
            postfix[j++] = ch;
        } else if (ch == '(') {
            pushChar(&s, ch);
        } else if (ch == ')') {
            while (!isCharEmpty(&s) && stackTopChar(&s) != '(') {
                postfix[j++] = popChar(&s);
            }
            popChar(&s); // Remove '('
        } else { // Operator
            while (!isCharEmpty(&s) && precedence(stackTopChar(&s)) >= precedence(ch)) {
                postfix[j++] = popChar(&s);
            }
            pushChar(&s, ch);
        }
    }

    while (!isCharEmpty(&s)) {
        postfix[j++] = popChar(&s);
    }
    postfix[j] = '\0';
}

int main() {
    char infix[100], postfix[100];

    printf("Enter Infix Expression (e.g., A+B*C): ");
    scanf("%s", infix);

    infixToPostfix(infix, postfix);
    printf("Postfix Expression: %s\n", postfix);

    return 0;
}
