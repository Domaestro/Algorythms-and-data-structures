#include <stdio.h>
#include <stdlib.h>

#include "matrixStruct.h"
#include "matrixHandler.h"

#include "fileHandler.h"

void main() {
    Matrix matr = {0, NULL};
    
    int choice = 0;
    
    if (input(&matr) == 0) {
        printf("EOF получен\n");
        return;
    }
    
    // ---
    //char* s = my_readline("Введите имя файла: ");
    FILE* fwb = fopen("output.dat", "wb");
    if(fwb == NULL) {
        printf("Ошибка чтения файла");
        return;
    }
    //free(s);
    saveBF(fwb, matr);
    fclose(fwb);
    
    // чтение
    output("Source matrix (real)", matr);
    printf("_____________________\n");
    erase(&matr);
    FILE* fpb = fopen("output.dat", "rb");
    if(fpb == NULL) {
        printf("Ошибка чтения файла");
        return;
    }
    initFB(fpb, &matr);
    fclose(fpb);
    // ---
    
    Matrix res = gen_new_matrix(matr);
    output("Source matrix", matr);
    printf("_____________________\n");
    output("Generated matrix", res);
    erase(&matr);
    erase(&res);
}
