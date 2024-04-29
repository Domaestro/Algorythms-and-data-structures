#ifndef STRHANDLER_H
#define STRHANDLER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


char* my_concatinate(char* a, char* b, int lenA, int lenB);
char* my_readline(char* message);
char* my_readline_F(FILE* fp, char* message);
int getInt(int* a, char* message);


#endif
