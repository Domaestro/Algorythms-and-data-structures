#include "iterator.h"


Iterator* createIterator(Table* table) {
    Iterator* iter = malloc(sizeof(Iterator));
    iter->table = table;
    iter->element = table->ks;
    return iter;
}


int destroyIterator(Iterator* iterator) {
    free(iterator);
    return 0;
}


int compareIterators(Iterator* iterator1, Iterator* iterator2) {
    if (iterator1->table == iterator2->table && iterator1->element == iterator2->element)
        return 0;
    return 1;
}


int getHead(Iterator* iterator) {
    iterator->element = iterator->table->ks;
    return 0;
}


int hasNext(Iterator* iterator) {
    if (iterator->element->next != NULL) {
        return 0;
    }
    return 1;
}


int getNext(Iterator* iterator) {
    if (hasNext(iterator) == 0) {
        iterator->element = iterator->element->next;
        return 0;
    }
    return 1;
}


int getTail(Iterator* iterator) {
    while(getNext(iterator) != 1);
    return 0;
}



