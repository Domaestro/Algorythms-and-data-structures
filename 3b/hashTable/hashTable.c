#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashTable.h" 


// Хэш-функция для первого хеширования
unsigned int hash1(char* str, unsigned msize) {
    unsigned int hash = 0;
    for (int i = 0; str[i]; i++) {
        hash = 37 * hash + str[i];
    }
    return hash % msize;
}


// Хэш-функция для второго хеширования
unsigned int hash2(char* str, unsigned msize) {
    unsigned int hash = 0;
    for (int i = 0; str[i]; i++) {
        hash = 37 * hash + str[i];
    }
    return 1 + hash % (msize - 1);
}


// Функция для двойного хеширования
unsigned int doubleHash(char* str, int step, unsigned msize) {
    unsigned int h1 = hash1(str, msize);
    unsigned int h2 = hash2(str, msize);
    return (h1 + step * h2) % msize;
}


Table* createTable(unsigned int maxsize) {
    Table* table = (Table*)malloc(sizeof(Table));
    table->msize = maxsize;
    table->ks = (KeySpace*)malloc(maxsize*sizeof(KeySpace));
    for (int i = 0; i < table->msize; i++) {
        KeySpace* elem = &(table->ks[i]);
        elem->busy = 0;
        elem->key = NULL;
        elem->num = 0;
    }
    
    return table;
}


Table* increaseSize(Table* table) {
    unsigned int maxsize = table->msize;
    unsigned int newSize = maxsize*2;
    Table* newTable = createTable(newSize);
    
    for(int i = 0; i < maxsize; i++) {
        if (table->ks[i].busy != 0)
            insert(newTable, table->ks[i].key, table->ks[i].num);
        if (table->ks[i].busy == 2)
            deleteByKey(newTable, table->ks[i].key);
    }
    freeTable(table);
    
    return newTable;
}


void displayTable(Table* table) {
    unsigned int maxsize = table->msize;
    for(int i = 0; i < maxsize; i++) {
        printf("%d. %d ", i, table->ks[i].busy);
        printf(" %s ", table->ks[i].key);
        printf(" %d\n", table->ks[i].num);
    }
}


int freeTable(Table* table) {
    if (table == NULL)
        return 1;
    for (int i = 0; i < table->msize; i++) {
        if ((table->ks[i]).key) {
            char* tmp = (table->ks[i]).key;
            free(tmp);
        }
    }
    free(table->ks);
    free(table);
    return 0;
}


int insert(Table* table, char* key, unsigned int value) {
    int step = 0;
    unsigned int hash = doubleHash(key, step, table->msize);
    while(table->ks[hash].busy != 0) {
        if (strcmp(table->ks[hash].key, key) == 0) {
            if (table->ks[hash].busy == 1) {
                printf("Ключ уже существует\n");
                return 1;
            }
        }
        step+=1;
        hash = doubleHash(key, step, table->msize);
        if (step >= table->msize) {
            printf("Таблица переполнена\n");
            return 1;
            //table = increaseSize(table);
        }
    }
    (&table->ks[hash])->busy = 1;
    (&table->ks[hash])->key = malloc(sizeof(char)*strlen(key)+1);
    memcpy((table->ks[hash]).key, key, strlen(key)+1);
    (&table->ks[hash])->num = value;
    
    return 0;
}


int find(Table* table, char* key) {
    int step = 0;
    unsigned int hash = doubleHash(key, step, table->msize);
    while(table->ks[hash].busy != 0) {
        if (strcmp(table->ks[hash].key, key) == 0) {
            printf("Элемент: ");
            printf("%d ", table->ks[hash].busy);
            printf(" %s ", table->ks[hash].key);
            printf(" %d\n", table->ks[hash].num);
            return 0;
        }
        step+=1;
        hash = doubleHash(key, step, table->msize);
        if (step >= table->msize) {
            return 1;
        }
    }
    return 1;
}


int deleteByKey(Table* table, char* key) {
    int step = 0;
    unsigned int hash = doubleHash(key, step, table->msize);
    while(table->ks[hash].busy != 0) {
        if (strcmp(table->ks[hash].key, key) == 0) {
            KeySpace* elem = &table->ks[hash];
            elem->busy = 2;
            //elem->num = 0;
            //char* tmp = (table->ks[hash]).key;
            //free(tmp);
            //elem->key = NULL;
            return 0;
        }
        step+=1;
        hash = doubleHash(key, step, table->msize);
        if (step >= table->msize) {
            return 1;
        }
    }
    return 1;
}


void exportData(Table* table, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    fwrite(&table->msize, sizeof(unsigned int), 1, file);

    for (unsigned int i = 0; i < table->msize; i++) {
        fwrite(&table->ks[i].busy, sizeof(int), 1, file);
        fwrite(&table->ks[i].num, sizeof(unsigned int), 1, file);
        if (table->ks[i].key) {
            int keyLen = strlen(table->ks[i].key);
            printf("%d: %s\n", keyLen, table->ks[i].key);
            fwrite(&keyLen, sizeof(int), 1, file);
            fwrite(table->ks[i].key, sizeof(char), keyLen, file);
        } else {
            int keyLen = 0;
            printf("NULL key\n");
            fwrite(&keyLen, sizeof(int), 1, file);
        }
    }

    fclose(file);
}


Table* importData(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (file == NULL) {
        printf("Error opening file for reading.\n");
        return NULL;
    }

    Table* table = (Table*)malloc(sizeof(Table));
    fread(&table->msize, sizeof(unsigned int), 1, file);

    table->ks = (KeySpace*)malloc(table->msize * sizeof(KeySpace));

    for (unsigned int i = 0; i < table->msize; i++) {
        fread(&table->ks[i].busy, sizeof(int), 1, file);
        fread(&table->ks[i].num, sizeof(unsigned int), 1, file);

        size_t keyLen;
        fread(&keyLen, sizeof(size_t), 1, file);

        table->ks[i].key = (char*)malloc(keyLen + 1);
        if (keyLen > 0)
            fread(table->ks[i].key, sizeof(char), keyLen, file);
        table->ks[i].key[keyLen] = '\0';
    }

    fclose(file);
    return table;
}
