#ifndef MATRIXHANDLER_H_INCLUDED
#define MATRIXHANDLER_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>

#include "matrixStruct.h"

int getInt(int *a);
void erase(Matrix* a);
int input(Matrix* rm);
void output(const char* msg, Matrix a);
int count_numbers(int n);
float average_in_line(Line line);
Matrix gen_new_matrix(Matrix matr);


#endif
