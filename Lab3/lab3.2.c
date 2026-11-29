#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *top;
} Stack;

void init_stack(Stack *s) {
    s->top = NULL;
}

int is_empty(const Stack *s) {
    return s->top == NULL;
}

int is_full(const Stack *s) {
    (void)s;
    return 0;
}

int push(Stack *s, int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) {
        printf("Error: memory allocation failed!\n");
        return 0;
    }
    node->data = value;
    node->next = s->top;
    s->top = node;
    return 1;
}

int pop(Stack *s) {
    if (is_empty(s)) {
        printf("Error: stack is empty!\n");
        return -1;
    }
    Node *temp = s->top;
    int value = temp->data;
    s->top = temp->next;
    free(temp);
    return value;
}

int peek(const Stack *s) {
    if (is_empty(s)) {
        return -1;
    }
    return s->top->data;
}

void clear_stack(Stack *s) {
    while (!is_empty(s)) {
        pop(s);
    }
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
                printf("Stopped due to memory error at position %d.\n\n", pos);
                clear_stack(&s);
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