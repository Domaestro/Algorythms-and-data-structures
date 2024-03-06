#include <stdio.h>
#include <stdlib.h>

#include "matrixStruct.h"
#include "matrixHandler.h"


int getInt(int *a) {
    int n = 0;
    while (n==0) {
        n = scanf("%d", a);
        if (n == 0) {
            printf("Ошибка, повторите ввод!\n");
            scanf("%*c");
        } else if (n == EOF) {
            return 0;
        }
    }
    return 1;
}


void erase(Matrix* a) {
    for (int i = 0; i < a->lines; i++) {
        free(a->matr[i].a);
    }
    free(a->matr);
    a->lines = 0;
    a->matr = NULL;
}


int input(Matrix* rm) {
    const char* pr = "";
    int m, i, j;
    int* p;
    do {
        printf("%s\n", pr);
        printf("Введите количество строк: ");
        pr = "Вы ошиблись, пожалуйста, повторите!";
        if (getInt(&m) == 0)
            return 0;
    } while (m<1);
    rm->lines = m;
    rm->matr = (Line*)calloc(m, sizeof(Line));
    for (i = 0; i < rm->lines; i++) {
        pr = "";
        do {
            printf("%s\n", pr);
            printf("Введите число элементов в строке %d: ", i+1);
            pr = "Вы ошиблись, пожалуйста, повторите!";
            if (getInt(&m) == 0) {
                rm->lines = i;
                erase(rm);
                return 0;
            }
        } while (m < 1);
        rm->matr[i].n = m;
        p = (int*)malloc(sizeof(int)*m);
        rm->matr[i].a = p;
        printf("Введите элементы для строки #%d: \n", i+1);
        for (j = 0; j < m; ++j, ++p) {
            if (getInt(p) == 0) {
                rm->lines = i+1;
                erase(rm);
                return 0;
            }
        }
    }
    return 1;
}


void output(const char* msg, Matrix a) {
    printf("%s:\n", msg);
    int* p;
    for (int i = 0; i < a.lines; i++) {
        p = a.matr[i].a;
        for (int j = 0; j < a.matr[i].n; j++) {
            printf("%d ", *p);
            p++;
        }
        if (a.matr[i].n == 0)
            printf(" --пустая строка матрицы-- ");
        printf("\n");
    }
}


int count_numbers(int n) {
    int count = 0;
    while (n > 0) {
        n/=10;
        count++;
    }
    return count;
}


float average_in_line(Line line) {
    float k = line.n;
    int *p = line.a;
    float s = 0;
    for (int i = 0; i < k; i++) {
        s+=count_numbers(*p);
        p++;
    }
    return s/k;
}


Matrix gen_new_matrix(Matrix matr) {
    Matrix res = {0, NULL};
    int* p;
    res.lines = matr.lines;
    res.matr = (Line*)calloc(res.lines, sizeof(Line));
    for (int i = 0; i < matr.lines; i++) {
        int ave = average_in_line(matr.matr[i]);
        int k = matr.matr[i].n;
        int* a = matr.matr[i].a;
        
        int real_k = 0;
        res.matr[i].n = k;
        p = (int*)calloc(k, sizeof(int));
        res.matr[i].a = p;
        for (int j = 0; j < k; j++) {
            if (count_numbers(a[j]) > ave) {
                p[real_k] = a[j];
                real_k += 1;
            }
        }
        res.matr[i].n = real_k;
    }
    return res;
}
