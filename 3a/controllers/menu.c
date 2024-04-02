#include "../strHandler/strHandler.h"
#include "../table/table.h"
#include "menu.h"


int getInt(int *a) {
    int n = 0;
    while (n==0) {
        n = scanf("%d", a);
        if (n == 0) {
            printf("Error! Please, enter another value!\n");
            scanf("%*c");
        } else if (n == EOF) {
            return 0;
        }
    }
    return 1;
}


void menu() {
    Table* table = createTable();
    int choice = 0;
    int key, par, d;
    printf("Choose an action:\n");
    printf("(1) - Display table\n");
    printf("(2) - Insert new element\n");
    printf("(3) - Find element by key\n");
    printf("(4) - Find element by parent diaposon\n");
    printf("(5) - Delete element by key\n");
    printf("(6) - Free table\n");
    printf("(7) - Fill table from existing file\n");
    printf("(8) - Exit program\n");
    while (choice != 8) {
        printf("Choice a program task: ");
        getInt(&choice);
        switch (choice) {
            case 1:
                displayTable(table);
                break;
            case 2:
                printf("Enter key value: ");
                getInt(&key);
                printf("Enter parrent key value or leave it 0: ");
                getInt(&par);
                scanf("%*c");
                char* info = my_readline("Enter information value (string): ");
                d = addElement(table, par, key, info);
                if (d == 0)
                    printf("Element successfully added!\n");
                else
                    printf("Error! Maybe there is already such key in the table\n");
                free(info);
                break;
            case 3:
                printf("Enter key value: ");
                getInt(&key);
                KeySpace* elem = findByKey(table, key);
                if (elem != NULL)
                    printf("Element found: %d %d %s\n", elem ->key, elem ->par, elem ->info);
                else
                    printf("Element wasn't found\n");
                break;
            case 4:
                printf("Enter two border key numbers: \n");
                int akey, bkey;
                getInt(&akey);
                getInt(&bkey);
                Table* newTable = findByParentDiaposon(table, akey, bkey);
                displayTable(newTable);
                freeTable(newTable);
                break;
            case 5:
                printf("Enter key value: ");
                getInt(&key);
                d = delByKey(table, key);
                if (d == 0)
                    printf("Element was successfully deleted!\n");
                else
                    printf("Error! No such element in the table!\n");
                break;
            case 6:
                freeTable(table);
                table = createTable();
                break;
            case 7:
                freeTable(table);
                scanf("%*c");
                char* filename = my_readline("Enter file name: ");
                table = fillFromFile(filename);
                free(filename);
                break;
            case 8:
                printf("Ending program\n");
                break;
        }
        if (table == NULL)
            table = createTable();
    }
    freeTable(table);
}
