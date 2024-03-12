#ifndef FILEHANDLER_H_INCLUDED
#define FILEHANDLER_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>

#include "matrixStruct.h"
#include "matrixHandler.h"


void saveBF(FILE* fpb, Matrix matrix);
void initFB(FILE* fpb, Matrix* rm);


#endif
