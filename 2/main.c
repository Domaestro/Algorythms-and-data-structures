#include <stdio.h>
#include <stdlib.h>


#ifdef VECTORCONFIG
    #include "vectorStack.h"
#elif LISTCONFIG
    #include "listStack.h"
#endif
    

#include "stringHandler.h"

void main()
{
    Stack* stack = createStack();
 
    char* s = my_readline("Введите постфиксную нотацию: ");
    char* ptr = s;
    int a = 0;
    int b = 0;
    do {
        while (!isdigit(*ptr) && *ptr!='\0') {
            switch (*ptr) {
                case '+':
                    a = pop(stack);
                    b = pop(stack);
                    push(stack, b+a);
                    break;
                case '-':
                    a = pop(stack);
                    b = pop(stack);
                    push(stack, b-a);
                    break;
                case '*':
                    a = pop(stack);
                    b = pop(stack);
                    push(stack, b*a);
                    break;
                case '/':
                    a = pop(stack);
                    b = pop(stack);
                    push(stack, b/a);
                    break;
            }
            ptr++;
        }
        if (atoi(ptr)>0 || *ptr == '0') {
            push(stack, atoi(ptr));
        }
        while(isdigit(*ptr) && *ptr!='\0') ptr++;
    } while (*ptr!='\0');
    
    free(s);
    printf("Результат: %d\n", peek(stack));
    freeStack(stack);
}
