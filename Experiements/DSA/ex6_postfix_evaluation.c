#include <stdio.h>
#include <ctype.h>
#include <math.h>

#define MAX 100

struct IntegerStack {
    int items[MAX];
    int top;
};

void initStack(struct IntegerStack *s) {
    s->top = -1;
}

int isEmpty(struct IntegerStack *s) {
    return s->top == -1;
}

void push(struct IntegerStack *s, int val) {
    if (s->top == MAX - 1) return;
    s->items[++(s->top)] = val;
}

int pop(struct IntegerStack *s) {
    if (isEmpty(s)) return 0;
    return s->items[(s->top)--];
}

int evaluatePostfix(char *postfix) {
    struct IntegerStack s;
    initStack(&s);

    for (int i = 0; postfix[i] != '\0'; i++) {
        char ch = postfix[i];

        if (isdigit(ch)) {
            push(&s, ch - '0'); // Convert char digit to integer
        } else {
            int val2 = pop(&s); // Right operand
            int val1 = pop(&s); // Left operand

            switch (ch) {
                case '+': push(&s, val1 + val2); break;
                case '-': push(&s, val1 - val2); break;
                case '*': push(&s, val1 * val2); break;
                case '/': push(&s, val1 / val2); break;
                case '^': push(&s, (int)pow(val1, val2)); break;
            }
        }
    }
    return pop(&s);
}

int main() {
    char postfix[MAX];

    printf("Enter Postfix Expression: ");
    scanf("%s", postfix);

    int result = evaluatePostfix(postfix);
    printf("Evaluation Result: %d\n", result);

    return 0;
}
