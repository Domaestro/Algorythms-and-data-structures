#ifndef ITERATOR_H
#define ITERATOR_H


#include <stdio.h>
#include <stdlib.h>
#include "table.h"


typedef struct Iterator {
    Table* table;
    KeySpace* element;
} Iterator;


Iterator* createIterator(Table* table);
int destroyIterator(Iterator* iterator);
int compareIterators(Iterator* iterator1, Iterator* iterator2);
int getHead(Iterator* iterator);
int hasNext(Iterator* iterator);
int getNext(Iterator* iterator);
int getTail(Iterator* iterator);


#endif
