#include "controllers.h"
#include "../hashTable/hashTable.h"
#include "../strHandler/strHandler.h"


int startSize() {
    int size;
    getInt(&size, "Enter table size: ");
    return size;
}


Table* inputChoose() {
    Table* t;
    int ch;
    getInt(&ch, "Выберите тип ввода (1) - вручную, (2) - из файла: ");
    if (ch == 1)
        t = createTable(startSize());
    else if (ch == 2) {
        char* filename = my_readline("Enter filename: ");
        t = importData(filename);
        free(filename);
    }
    return t;
}


int dialog(const char *sms[], int size, Table* tbl) {
    void (*funcs[])(Table*) = {quitProgramme, displayTable, D_insert, D_find, D_delete, D_import, D_export};
    while (1) {
        for (int i = 0; i < size; i++) {
            puts(sms[i]);
        }
        int k;
        int n = scanf("%d", &k);
        if (n == 0) exit(0);
        funcs[k](tbl);
    }
}


void quitProgramme(Table* table) {
    freeTable(table);
    exit(0);
}


void D_insert(Table* table) {
    char* key = my_readline("Write a key: ");
    //scanf("%*c");
    int value;
    getInt(&value, "Write a value: ");
    insert(table, key, value);
    free(key);
}


void D_find(Table* table) {
    char* key = my_readline("Write a key: ");
    find(table, key);
    free(key);
}


void D_delete(Table* table) {
    char* key = my_readline("Write a key: ");
    deleteByKey(table, key);
    free(key);
}


void D_import(Table* table) {
    char* filename = my_readline("Enter filename: ");
    freeTable(table);
    table = importData(filename);
    free(filename);
}


void D_export(Table* table) {
    char* filename = my_readline("Enter filename: ");
    exportData(table, filename);
    free(filename);
}
