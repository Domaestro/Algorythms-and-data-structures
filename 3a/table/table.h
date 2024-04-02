#ifndef TABLE_H
#define TABLE_H


#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct KeySpace {
    unsigned int key;       // ненулевой ключ элемента
    unsigned int par;       // ключ родительского элемента, может быть нулевым
    char* info;             // указатель на информацию
    struct KeySpace* next;  // указатель на следующий элемент
} KeySpace;


typedef struct Table {
    KeySpace* ks;           // указатель на пространство ключей
} Table;


Table* createTable();
KeySpace* findByKey(Table* table, int key);
int check_parent(Table* table, int par);
int check_key(Table* table, int key);
int addElement(Table* table, int par, int key, char* st);
int displayTable(Table* table);
int delByKey(Table* table, int key);
Table* findByParentDiaposon(Table* table, unsigned int parmin, unsigned parmax);
int freeTable(Table* table);
Table* fillFromFile(char* fileName);


#endif
