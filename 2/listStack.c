// C program for linked list implementation of stack
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
 

typedef struct StackNode {
    int data;
    struct StackNode* next;
} StackNode;
 

typedef struct Stack {
    StackNode* root;
} Stack;


Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->root = NULL;
    return stack;
}


StackNode* newNode(int data) {
    StackNode* stackNode = 
      (StackNode*)
      malloc(sizeof(StackNode));
    stackNode->data = data;
    stackNode->next = NULL;
    return stackNode;
}
 
 
int isEmpty(StackNode* root) {
    return !root;
}
 

int push(Stack* stack, int data) {
    StackNode* stackNode = newNode(data);
    stackNode->next = stack->root;
    stack->root = stackNode;
    return 0;
}
 

int pop(Stack* stack) {
    if (isEmpty(stack->root))
        return INT_MIN;
    StackNode* temp = stack->root;
    stack->root = (stack->root)->next;
    int popped = temp->data;
    free(temp);
 
    return popped;
}
 

int peek(Stack* stack) {
    if (isEmpty(stack->root))
        return INT_MIN;
    return (stack->root)->data;
}
 
 
int freeStack(Stack* stack) {
    while(stack->root) {
        pop(stack);
    }
    free(stack);
    return 0;
}
