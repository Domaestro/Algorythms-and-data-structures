#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "RBTree/rbTree.h"


RBTree* generateRandomBinaryTree(int numNodes) {
    RBTree* tree = (RBTree*)malloc(sizeof(RBTree));
    insert(tree, 999, rand() % 100);
    for (int i = 1; i < numNodes; i++) {
        unsigned int value = rand() % 100;
        insert(tree, i, value);
    }

    return tree;
}


void findTiming() {
    int numNodes[] = {100, 500, 1000, 10000, 100000, 1000000};
    clock_t start, end;
    double cpu_time_used;

    for (int i = 0; i < sizeof(numNodes) / sizeof(numNodes[0]); i++) {
        RBTree* tree = generateRandomBinaryTree(numNodes[i]);
        start = clock();
        Node* foundNode = findNode(tree->root, 999);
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
        RBTree* tree = generateRandomBinaryTree(numNodes[i]);
        start = clock();
        insert(tree, 999, 0);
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
        RBTree* tree = generateRandomBinaryTree(numNodes[i]);
        start = clock();
        deleteNode(tree, 999);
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
