#ifndef TREEHANDLER_H
#define TREEHANDLER_H

typedef struct Node {
    char color;
    unsigned key;
    unsigned value;
    struct Node *parent;
    struct Node *left;
    struct Node *right;
} Node;


typedef struct RBTree{
    Node* root;
} RBTree;


RBTree* createTree();
void insert(RBTree* tree, unsigned key, unsigned value);
void deleteNode(RBTree* root, unsigned key);
void inorderTraversal(Node* node);
Node* findNode(Node* root, unsigned key);
Node* findMinNode(Node* root);
Node* findMaxNode(Node* root);
void treeToPNG(RBTree* tree, const char* fn);
void importFromFile(RBTree* tree, const char* filename);
void freeTree(RBTree* tree);

#endif
