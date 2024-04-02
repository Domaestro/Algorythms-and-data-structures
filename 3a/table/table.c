#include "../strHandler/strHandler.h"
#include "table.h"


Table* createTable() {
    Table* table = (Table*) malloc(sizeof(Table));
    table->ks = NULL;
    return table;
}


KeySpace* findByKey(Table* table, int key) {
    KeySpace* currentKeySpace = table->ks;
    while (currentKeySpace != NULL) {
        if (currentKeySpace->key == key) {
            return currentKeySpace;
        }
        currentKeySpace = currentKeySpace->next;
    }
    return NULL;
}


// Проверка наличия родительского ключа в таблице
int check_parent(Table* table, int par) {
    if (par == 0) {
        return 0;
    }
    KeySpace* currentKeySpace = table->ks;
    while (currentKeySpace != NULL) {
        if (currentKeySpace->key == par) {
            return 0;
        }
        currentKeySpace = currentKeySpace->next;
    }
    return 1;
};


//Проверка отсутсвия такого значения ключа в таблице
int check_key(Table* table, int key) {
    KeySpace* currentKeySpace = table->ks;
    while (currentKeySpace != NULL) {
        if (currentKeySpace->key == key) {
            return 1;
        }
        currentKeySpace = currentKeySpace->next;
    }
    return 0;
};


int addElement(Table* table, int par, int key, char* st) {
    if (check_key(table, key) == 0 && check_parent(table, par) == 0) {
        KeySpace* newKeySpace = (KeySpace*) malloc(sizeof(KeySpace));
        newKeySpace->par = par;
        newKeySpace->key = key;
        newKeySpace->info = (char*) calloc(strlen(st) + 1, sizeof(char));
        strcpy(newKeySpace->info, st);
        newKeySpace->next = table->ks;
        table->ks = newKeySpace;
        return 0;
    } else {
        return 1;
    }
}


int displayTable(Table* table) {
    KeySpace* currentKeySpace = table->ks;
    printf("KEY | PARRENT | DATA\n");
    while (currentKeySpace != NULL) {
        printf("%d | %d | %s\n", currentKeySpace->key, currentKeySpace->par, currentKeySpace->info);
        currentKeySpace = currentKeySpace->next;
    }
    printf("\n");
    return 0;
}


int delByKey(Table* table, int key) {
    KeySpace* currentKeySpace = table->ks;
    KeySpace* prevKeySpace = NULL;
    while (currentKeySpace != NULL) {
        if (currentKeySpace->key == key) {
            KeySpace* toFree = currentKeySpace;
            if (prevKeySpace != NULL)  {
                prevKeySpace->next = currentKeySpace->next;
            } else {
                table->ks = currentKeySpace->next;
            }
            free(toFree->info);
            free(toFree);
            return 0;
        }
        if (currentKeySpace->par == key) {
            currentKeySpace->par = 0;
        }
        prevKeySpace = currentKeySpace;
        currentKeySpace = currentKeySpace->next;
    }
    return 1;
}


Table* findByParentDiaposon(Table* table, unsigned int parmin, unsigned parmax) {
    Table* resTable = createTable();
    KeySpace* currentKeySpace = table->ks;
    while (currentKeySpace != NULL) {
        if ( (currentKeySpace->par >= parmin) && (currentKeySpace->par <= parmax) ) {
            addElement(resTable, 0, currentKeySpace->key, currentKeySpace->info);
        }
        currentKeySpace = currentKeySpace->next;
    }
    return resTable;
}


int freeTable(Table* table) {
    KeySpace* currentKeySpace = table->ks;
    while (currentKeySpace != NULL) {
        KeySpace* toFree = currentKeySpace;
        currentKeySpace = currentKeySpace->next;
        free(toFree->info);
        free(toFree);
    }
    free(table);
    return 0;
}


Table* fillFromFile(char* fileName) {
    Table* newTable = createTable();
    FILE* fp = fopen(fileName, "r");
    if(fp == NULL) {
        printf("Error, file not found: %s\n", fileName);
        freeTable(newTable);
        return NULL;
    }
    int n = 0;
    unsigned int key = 0;
    unsigned int par = 0;
    fscanf(fp, "%d%*c", &n);
    for (int i = 0; i < n; i++) {
        fscanf(fp, "%d", &key);
        fscanf(fp, "%d%*c", &par);
        char* info = my_readline_F(fp, "");
        addElement(newTable, par, key, info);
        free(info);
    }
    fclose(fp);
    return newTable;
}
