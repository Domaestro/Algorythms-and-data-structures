#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>



typedef struct KeySpace {
    int busy;    // 0 - свободен, 1 - занят, 2 - удален
    char* key;
    unsigned int num;
} KeySpace;


typedef struct Table {
    KeySpace* ks;
    unsigned int msize;
} Table;


unsigned int hash1(char* str, unsigned msize);
unsigned int hash2(char* str, unsigned msize);
unsigned int doubleHash(char* str, int step, unsigned msize);
Table* createTable(unsigned int maxsize);
void displayTable(Table* table);
int freeTable(Table* table);
int insert(Table* table, char* key, unsigned int value);
int find(Table* table, char* key);
int deleteByKey(Table* table, char* key);
void exportData(Table* table, const char* filename);
Table* importData(const char* filename);


#endif
