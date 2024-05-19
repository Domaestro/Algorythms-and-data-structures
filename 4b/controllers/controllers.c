#include <readline/readline.h>
#include <stdlib.h>
#include "controllers.h"
#include "../RBTree/rbTree.h"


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


RBTree* inputChoose() {
    RBTree* t = (RBTree*)malloc(sizeof(RBTree));;
    int ch;
    getInt(&ch, "Выберите тип ввода (1) - вручную, (2) - из файла: ");
    if (ch == 1) {
        t->root = NULL;
    }
    else if (ch == 2) {
        char* filename = readline("Enter filename: ");
        importFromFile(t, filename);
        free(filename);
    }
    return t;
}


int dialog(const char *sms[], int size, RBTree* tbl) {
    void (*funcs[])(RBTree*) = {quitProgramme, D_traverse, D_insert, D_find, D_delete, D_findMax, D_makePNG};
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


void quitProgramme(RBTree* tree) {
    freeTree(tree);
    exit(0);
}


void D_traverse(RBTree* tree) {
    inorderTraversal(tree->root);
}


void D_insert(RBTree* tree) {
    int key;
    getInt(&key, "Введите ключ: ");
    int value;
    getInt(&value, "Write a value: ");
    insert(tree, key, value);
}


void D_find(RBTree* tree) {
    int key;
    getInt(&key, "Введите ключ: ");
    Node* foundNode = findNode(tree->root, key);
    if (foundNode != NULL) {
        printf("Found node with key: %u, value: %u\n", foundNode->key, foundNode->value);
    } else {
        printf("Node not found\n");
    }
}


void D_delete(RBTree* tree) {
    int key;
    getInt(&key, "Введите ключ: ");
    deleteNode(tree, key);
}


void D_findMax(RBTree* tree) {
    Node* foundNode = findMaxNode(tree->root);
    if (foundNode != NULL) {
        printf("Found node with key: %u, value: %u\n", foundNode->key, foundNode->value);
    } else {
        printf("Node not found\n");
    }
}


void D_makePNG(RBTree* tree) {
    char* filename = readline("Enter picture name: ");
    treeToPNG(tree, filename);
    free(filename);
}
