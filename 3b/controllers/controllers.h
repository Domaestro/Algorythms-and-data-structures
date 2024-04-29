#ifndef CONTROLLERS_H
#define CONTROLLERS_H

#include "../hashTable/hashTable.h"
#include "../strHandler/strHandler.h"


int startSize();
Table* inputChoose();
int dialog(const char *sms[], int size, Table* tbl);
void quitProgramme(Table* table);
void D_insert(Table* table);
void D_find(Table* table);
void D_delete(Table* table);
void D_import(Table* table);
void D_export(Table* table);


#endif
