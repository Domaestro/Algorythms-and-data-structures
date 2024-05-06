#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "tree/tree.h"


BinTree* generateRandomBinaryTree(int numNodes) {
    BinTree* tree = (BinTree*)malloc(sizeof(BinTree));
    tree->root = createNode("root", rand() % 100); // Root node with a random value

    for (int i = 1; i < numNodes; i++) {
        char key[10];
        sprintf(key, "node%d", i);
        unsigned int value = rand() % 100;
        Node* newNode = createNode(key, value);
        insertNode(tree->root, newNode);
    }

    return tree;
}


void findTiming() {
    int numNodes[] = {100, 500, 1000, 10000, 100000, 1000000};
    clock_t start, end;
    double cpu_time_used;

    for (int i = 0; i < sizeof(numNodes) / sizeof(numNodes[0]); i++) {
        BinTree* tree = generateRandomBinaryTree(numNodes[i]);
        start = clock();
        Node* foundNode = findNode(tree->root, "node999");
        end = clock();

        cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
        printf("%d %f\n", numNodes[i], cpu_time_used);
    }
}


void insertTiming() {
    int numNodes[] = {100, 1000, 10000, 100000, 1000000};
    clock_t start, end;
    double cpu_time_used;

    for (int i = 0; i < sizeof(numNodes) / sizeof(numNodes[0]); i++) {
        BinTree* tree = generateRandomBinaryTree(numNodes[i]);
        start = clock();
        Node* newNode = createNode("node999", 0);
        tree->root = insertNode(tree->root, newNode);
        end = clock();

        cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
        printf("%d %f\n", numNodes[i], cpu_time_used);
    }
}


void deleteTiming() {
    int numNodes[] = {100, 1000, 10000, 100000, 1000000};
    clock_t start, end;
    double cpu_time_used;

    for (int i = 0; i < sizeof(numNodes) / sizeof(numNodes[0]); i++) {
        BinTree* tree = generateRandomBinaryTree(numNodes[i]);
        start = clock();
        tree->root = deleteNode(tree->root, "node999");
        end = clock();

        cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;
        printf("%d %f\n", numNodes[i], cpu_time_used);
    }
}


int main() {
    srand(time(NULL));
    
    printf("Find element testing:\n");
    findTiming();
    printf("\nInsert element testing:\n");
    insertTiming();
    printf("\nDelete element testing:\n");
    deleteTiming();
    
    return 0;
}
