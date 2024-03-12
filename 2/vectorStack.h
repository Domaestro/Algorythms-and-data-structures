#ifndef VECTORSTACK_H_INCLUDED
#define VECTORSTACK_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef struct Stack {
    int top;
    int capacity;
    int* array;
} Stack;

Stack* createStack();
int isFull(Stack* stack);
int isEmpty(Stack* stack);
int push(Stack* stack, int item);
int pop(Stack* stack);
int peek(Stack* stack);
int freeStack(Stack* stack);

#endif
