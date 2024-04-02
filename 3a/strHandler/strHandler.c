#include <stdio.h>
#include <stdlib.h>
#include <string.h>


char* my_concatinate(char* a, char* b, int lenA, int lenB) {
    a = realloc(a, lenA+lenB+1);
    char* ptrA = a+lenA;
    char* ptrB = b;
    for (int i = 0; i < lenB; i++) {
        *ptrA++ = *ptrB++;
    }
    return a;
}


char* my_readline(char* message) {
    printf("%s", message);
    char inp[81] = {0};
    char* out = malloc(sizeof(char));
    out[0] = '\0';
    int curlen = 0;
    int n = 0;
    do {
        n = scanf("%80[^\n]", inp);
        if (n > 0) {
            out = my_concatinate(out, inp, curlen, strlen(inp));
            curlen += strlen(inp);
        } else {
             scanf("%*c");
         }
    } while(n>0);
    out[curlen] = '\0';
    return out;
}


char* my_readline_F(FILE* fp, char* message) {
    printf("%s", message);
    char inp[81] = {0};
    char* out = malloc(sizeof(char));
    out[0] = '\0';
    int curlen = 0;
    int n = 0;
    do {
        n = fscanf(fp, "%80[^\n]", inp);
        if (n > 0) {
            out = my_concatinate(out, inp, curlen, strlen(inp));
            curlen += strlen(inp);
        } else {
             fscanf(fp, "%*c");
         }
    } while(n>0);
    out[curlen] = '\0';
    return out;
}
