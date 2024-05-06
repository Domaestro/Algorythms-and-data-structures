#ifndef CONTROLLERS_H
#define CONTROLLERS_H

#include <readline/readline.h>
#include "../tree/tree.h"


BinTree* inputChoose();
int dialog(const char *sms[], int size, BinTree* tbl);
void quitProgramme(BinTree* tree);
void D_traverse(BinTree* tree);
void D_insert(BinTree* tree);
void D_find(BinTree* tree);
void D_delete(BinTree* tree);
void D_findMin(BinTree* tree);
void D_makePNG(BinTree* tree);


#endif
