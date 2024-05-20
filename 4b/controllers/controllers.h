#ifndef CONTROLLERS_H
#define CONTROLLERS_H

#include <readline/readline.h>
#include "../RBTree/rbTree.h"


RBTree* inputChoose();
int dialog(const char *sms[], int size, RBTree* tbl);
void quitProgramme(RBTree* tree);
void D_traverse(RBTree* tree);
void D_insert(RBTree* tree);
void D_find(RBTree* tree);
void D_delete(RBTree* tree);
void D_findMax(RBTree* tree);
void D_makePNG(RBTree* tree);


#endif
