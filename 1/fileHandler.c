#include <stdio.h>
#include <stdlib.h>

#include "matrixStruct.h"
#include "matrixHandler.h"

void saveBF(FILE* fpb, Matrix a) {
    int* p;
    int lines = a.lines;
    fwrite(&lines, sizeof(lines), 1, fpb);
    for (int i = 0; i < a.lines; i++) {
        int elInLine = a.matr[i].n;
        fwrite(&elInLine, sizeof(elInLine), 1, fpb);
        p = a.matr[i].a;
        for (int j = 0; j < elInLine; j++) {
            fwrite(p, sizeof(int), 1, fpb);
            p++;
        }
    }
}


void initFB(FILE* fpb, Matrix* rm) {
    int m;
    int* p;
    fread(&m, sizeof(m), 1, fpb);
    rm->lines = m;
    rm->matr = (Line*)calloc(m, sizeof(Line));
    for (int i = 0; i < m; i++) {
        int k;
        fread(&k, sizeof(k), 1, fpb);
        rm->matr[i].n = k;
        p = (int*)malloc(sizeof(int)*k);
        rm->matr[i].a = p;
        for (int j = 0; j < m; ++j, ++p) {
            fread(p, sizeof(int), 1, fpb);
        }
    }
}

