// Exercise 14: Stack implementation (struct, push, pop, display, menu)
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct {
    int data[MAX_SIZE];
    int top;
} Stack;

void initStack(Stack* s) {
    s->top = -1;
}

int isEmpty(Stack* s) {
    return s->top == -1;
}

int isFull(Stack* s) {
    return s->top == MAX_SIZE - 1;
}

int push(Stack* s, int value) {
    if (isFull(s)) {
        printf("Stack Overflow, Cannot push %d\n", value);
        return 0;
    }
    s->data[++s->top] = value;
    printf("Pushed %d onto stack\n", value);
    return 1;
}

int pop(Stack* s) {
    if (isEmpty(s)) {
        printf("Stack Underflow, Cannot pop from empty stack\n");
        return -1;
    }
    int value = s->data[s->top--];
    printf("Popped %d from stack\n", value);
    return value;
}

void display(Stack* s) {
    if (isEmpty(s)) {
        printf("Stack is empty\n");
        return;
    }
    
    printf("Stack Contents \n");
    printf("Top  ");
    for (int i = s->top; i >= 0; i--) {
        printf("[%d] ", s->data[i]);
    }
    printf(" Bottom\n");
    printf("Stack size: %d/%d\n", s->top + 1, MAX_SIZE);
}

void displayMenu() {
    printf("Stack Operations \n");
    printf("1. Push element\n");
    printf("2. Pop element\n");
    printf("3. Display stack\n");
    printf("4. Exit\n");
    printf("Enter choice: ");
}

int main() {
    Stack stack;
    initStack(&stack);
    
    int choice, value;
    
    printf("Welcome to Stack Implementation!\n");
    printf("Maximum stack size: %d elements\n", MAX_SIZE);
    
    do {
        displayMenu();
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                printf("Enter value to push: ");
                scanf("%d", &value);
                push(&stack, value);
                break;
            case 2:
                pop(&stack);
                break;
            case 3:
                display(&stack);
                break;
            case 4:
                printf("Exiting program\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice != 4);
    
    return 0;
} 