#include <readline/readline.h>
#include "controllers.h"
#include "../tree/tree.h"


int getInt(int* a, char* message) {
    printf("%s", message);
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


BinTree* inputChoose() {
    BinTree* t;
    int ch;
    getInt(&ch, "Выберите тип ввода (1) - вручную, (2) - из файла: ");
    if (ch == 1) {
        t = (BinTree*)malloc(sizeof(BinTree));
        t->root = NULL;
    }
    else if (ch == 2) {
        char* filename = readline("Enter filename: ");
        t = importFromFile(filename);
        free(filename);
    }
    return t;
}


int dialog(const char *sms[], int size, BinTree* tbl) {
    void (*funcs[])(BinTree*) = {quitProgramme, D_traverse, D_insert, D_find, D_delete, D_findMin, D_makePNG};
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


void quitProgramme(BinTree* tree) {
    exit(0);
}


void D_traverse(BinTree* tree) {
    buildThreads(tree->root);
    threadTraversal(tree->root);
}


void D_insert(BinTree* tree) {
    char* key = readline("Write a key: ");
    int value;
    getInt(&value, "Write a value: ");
    Node* x = createNode(key, value);
    tree->root = insertNode(tree->root, x);
    free(key);
}


void D_find(BinTree* tree) {
    char* key = readline("Write a key: ");
    Node* foundNode = findNode(tree->root, key);
    if (foundNode != NULL) {
        printf("Found node with key: %s, value: %u\n", foundNode->key, foundNode->value);
    } else {
        printf("Node not found\n");
    }
    free(key);
}


void D_delete(BinTree* tree) {
    char* key = readline("Write a key: ");
    tree->root = deleteNode(tree->root, key);
    free(key);
}


void D_findMin(BinTree* tree) {
    Node* foundNode = findMinNode(tree->root);
    if (foundNode != NULL) {
        printf("Found node with key: %s, value: %u\n", foundNode->key, foundNode->value);
    } else {
        printf("Node not found\n");
    }
}


void D_makePNG(BinTree* tree) {
    char* filename = readline("Enter picture name: ");
    treeToPNG(tree->root, filename);
    free(filename);
}
