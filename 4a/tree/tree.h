#ifndef STRHANDLER_H
#define STRHANDLER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char* key;
    unsigned int value;
    struct Node* left;
    struct Node* right;
    struct Node* prev;
    struct Node* parent;
} Node;


typedef struct BinTree {
    Node* root;
} BinTree;


void freeNode(Node* x);
void writeToFile(const char* str, int num);
BinTree* importFromFile(const char* filename);
Node* createNode(char* key, unsigned int value);
void _treeToPNG(Node* root, FILE* fd);
void treeToPNG(Node* root, const char* fn);
Node* insertNode(Node* root, Node* newNode);
Node* findNode(Node* root, char* key);
Node* findMinNode(Node* root);
Node* findMaxNode(Node* root);
Node* findPrevNode(Node* x);
Node* findNextNode(Node* x);
void buildThreads(Node* root);
Node* deleteNode(Node* root, char* key);
void inorderTraversal(Node* root);
void threadTraversal(Node* root);


#endif
