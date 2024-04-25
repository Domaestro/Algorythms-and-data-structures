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


char* my_strcat(char* s1, char* s2) {
    char* s3 = malloc(sizeof(char)*(strlen(s1)+strlen(s2)+1));
    memcpy(s3, s1, strlen(s1));
    memcpy(s3+strlen(s1), s2, strlen(s2)+1);
    return s3;
}


char* my_readline(char* message) {
    printf("%s", message);
    char s[82] = {0};
    char* res = malloc(sizeof(char) * 1);
    res[0] = '\0';

    int in = scanf("%81[^\n]", s);
    if (in == 0) {
        scanf("%*c");
        in = scanf("%81[^\n]", s);
    }
    while (in > 0) {
        char* tmp = res;
        res = my_strcat(s, res);
        free(tmp);
        in = scanf("%81[^\n]", s);
    }
    return res;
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


int getInt(int* a, char* message) {
    printf("%s", message);
    int n = 0;
    while (n==0) {
        n = scanf("%d", a);
        if (n == 0) {
            printf("Error! Please, enter another value!\n");
            scanf("%*c");
        } else if (n == EOF) {
            return 0;
        }
    }
    return 1;
}
