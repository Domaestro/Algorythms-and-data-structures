#ifndef LISTSTACK_H_INCLUDED
#define LISTSTACK_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct StackNode {
    int data;
    struct StackNode* next;
} StackNode;
 

typedef struct Stack {
    StackNode* root;
} Stack;

Stack* createStack();
int isEmpty(StackNode* root);
int push(Stack* stack, int data);
int pop(Stack* stack);
int peek(Stack* stack);
int freeStack(Stack* stack);

#endif
