#include <stdio.h>
#include <string.h>

#define MAX_SIZE 3

typedef struct {
    int data[MAX_SIZE];
    int top;
} Stack;

void init_stack(Stack *s) {
    s->top = -1;
}

int is_empty(const Stack *s) {
    return s->top == -1;
}

int is_full(const Stack *s) {
    return s->top == MAX_SIZE - 1;
}

int push(Stack *s, int value) {
    if (is_full(s)) {
        printf("Error: stack is full!\n");
        return 0;
    }
    s->top++;
    s->data[s->top] = value;
    return 1;
}

int pop(Stack *s) {
    if (is_empty(s)) {
        printf("Error: stack is empty!\n");
        return -1;
    }
    int value = s->data[s->top];
    s->top--;
    return value;
}

int peek(const Stack *s) {
    if (is_empty(s)) {
        return -1;
    }
    return s->data[s->top];
}

void check_brackets(const char *str) {
    Stack s;
    init_stack(&s);

    if (str[0] == '\0') {
        pop(&s);
        return;
    }

    for (int i = 0; str[i] != '\0'; i++) {
        int pos = i + 1;

        if (str[i] == '(') {
            if (!push(&s, pos)) {
                printf("Stopped due to stack overflow at position %d.\n\n", pos);
                return;
            }
        } else if (str[i] == ')') {
            if (is_empty(&s)) {
                pop(&s);
                printf("INVALID. First error: extra ')' at position %d.\n\n", pos);
                return;
            }
            pop(&s);
        }
    }

    if (is_empty(&s)) {
        printf("VALID. All parentheses are balanced.\n\n");
    } else {
        int first_unclosed = -1;
        while (!is_empty(&s)) {
            first_unclosed = pop(&s);
        }
        printf("INVALID. First error: unclosed '(' at position %d.\n\n", first_unclosed);
    }
}

int main(void) {

    char input[256];
    printf("Enter your string: ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\r\n")] = '\0';
        check_brackets(input);
    }

    return 0;
}