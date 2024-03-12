#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
 
#include "vectorStack.h"
 
 
// капасити можно убрать и заменить на константу
Stack* createStack() {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->capacity = 100;
    stack->top = -1;
    stack->array = (int*)malloc(stack->capacity * sizeof(int));
    return stack;
}
 
// Стек переполнен когда последний элемент эквивалентен вместимости
int isFull(Stack* stack) {
    return stack->top == stack->capacity - 1;
}
 
// Стек пустой когда индекс верхнего -1
int isEmpty(Stack* stack) {
    return stack->top == -1;
}
 

int push(Stack* stack, int item) {
    if (isFull(stack))
        return -1;
    stack->top+=1;
    stack->array[stack->top] = item;
    return 0;
}
 

int pop(Stack* stack) {
    if (isEmpty(stack))
        return INT_MIN;
    return stack->array[stack->top--];
}


int peek(Stack* stack) {
    if (isEmpty(stack))
        return INT_MIN;
    return stack->array[stack->top];
}


int freeStack(Stack* stack) {
    free(stack->array);
    free(stack);
}
