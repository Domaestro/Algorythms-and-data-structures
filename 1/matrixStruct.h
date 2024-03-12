#ifndef MATRIXSTRUCT_H_INCLUDED
#define MATRIXSTRUCT_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>

typedef struct Line {
    int n;  // количество элементов в строке матрицы
    int* a; // массив элементов
} Line;

typedef struct Matrix {
    int lines; // количество строк матрицы
    Line* matr; // массив строк матрицы
} Matrix;

#endif
