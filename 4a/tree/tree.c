#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <readline/readline.h>

#include "tree.h"


void freeNode(Node* x) {
    free(x->key);
    free(x);
}


void writeToFile(const char* str, int num) {
    FILE *file = fopen("count_keys.txt", "a");
    if (file == NULL) {
        printf("Ошибка открытия файла.\n");
        return;
    }
    fprintf(file, "%s %d\n", str, num);
    fclose(file);
}


BinTree* importFromFile(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return NULL;
    }

    BinTree* tree = (BinTree*)malloc(sizeof(BinTree));
    tree->root = NULL;

    char key[100];
    unsigned int value;

    while (fscanf(file, "%s %u", key, &value) == 2) {
        if (tree->root == NULL) {
            tree->root = createNode(key, value);
        } else {
            Node* newNode = createNode(key, value);
            insertNode(tree->root, newNode);
        }
    }

    fclose(file);
    return tree;
}


Node* createNode(char* key, unsigned int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->key = malloc(sizeof(key)*(strlen(key)+1));
    strcpy(newNode->key, key);
    newNode->value = value;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->prev = NULL;
    newNode->parent = NULL;
    return newNode;
}


void _treeToPNG(Node* root, FILE* fd) {
    static int nil = 0;
    if(root->left != NULL) {
        printf("LOG: GRAPHVIZ:key - %s\n", root->key);
        fprintf(fd, "   u_%s -> u_%s;\n", root->key, root->left->key);
        fprintf(fd, "   u_%s [label=\"(%s,%d)\"];\n", root->key, root->key, root->value);
        fprintf(fd, "   u_%s [label=\"(%s,%d)\"];\n", root->left->key, root->left->key, root->left->value);
        _treeToPNG(root->left, fd);
    } else {
        printf("LOG: GRAPHVIZ:key - %s\n",root->key);
        fprintf(fd, "   null%d [shape=point];\n", nil);
        fprintf(fd, "   u_%s -> null%d;\n",root->key, nil);
        fprintf(fd, "   u_%s [label=\"(%s,%d)\"];\n", root->key, root->key, root->value);
        nil++;
    }
    if(root->right != NULL){
        printf("LOG: GRAPHVIZ:key - %d\n",root->value);
        fprintf(fd, "   u_%s -> u_%s;\n", root->key, root->right->key);
        fprintf(fd, "   u_%s [label=\"(%s,%d)\"];\n", root->key, root->key, root->value);
        fprintf(fd, "   u_%s [label=\"(%s,%d)\"];\n", root->right->key, root->right->key, root->right->value);
        _treeToPNG(root->right, fd);
    } else {
        printf("LOG: GRAPHVIZ:key - %s\n",root->key);
        fprintf(fd, "   null%d [shape=point];\n", nil);
        fprintf(fd, "   u_%s -> null%d;\n",root->key, nil);
        fprintf(fd, "   u_%s [label=\"(%s,%d)\"];\n", root->key, root->key, root->value);
        nil++;
    }
}


void treeToPNG(Node* root, const char* fn) {
    FILE* fd = fopen("buf.dot", "w");
    fprintf(fd, "digraph G{\n");
    Node* pnt = root;
    if(pnt == NULL){
        fprintf(fd, "\n");
    } else if(pnt->left == NULL && pnt->right == NULL){
        fprintf(fd, "   (%s,%d);\n", pnt->key, pnt->value);
    } else {
        _treeToPNG(pnt, fd);
    }
    fprintf(fd, "}");
    fclose(fd);
    char cmd[255] = {0};
    sprintf(cmd, "dot -Tpng buf.dot -o %s", fn);
    system(cmd);
    remove("buf.dot");
}


Node* insertNode(Node* root, Node* newNode) {
    if (root == NULL) {
        return newNode;
    }

    Node* current = root;
    while (1) {
        int cmp = strcmp(newNode->key, current->key);
        if (cmp < 0) {
            if (current->left == NULL) {
                current->left = newNode;
                newNode->parent = current;
                writeToFile(newNode->key, 1);
                break;
            }
            current = current->left;
        } else if (cmp > 0) {
            if (current->right == NULL) {
                current->right = newNode;
                newNode->parent = current;
                writeToFile(newNode->key, 1);
                break;
            }
            current = current->right;
        } else {
            free(newNode);
            return root;
        }
    }

    return root;
}


Node* findNode(Node* root, char* key) {
    Node* current = root;
    while (current != NULL) {
        int cmp = strcmp(key, current->key);
        if (cmp < 0) {
            current = current->left;
        } else if (cmp > 0) {
            current = current->right;
        } else {
            return current;
        }
    }
    return NULL;
}


Node* findMinNode(Node* root) {
    Node* current = root;
    while (current->left != NULL) {
        current = current->left;
    }
    return current;
}


Node* findMaxNode(Node* root) {
    Node* current = root;
    while (current->right != NULL) {
        current = current->right;
    }
    return current;
}


Node* findPrevNode(Node* x) {
    if (x->left != NULL) {
        return findMaxNode(x->left);
    }
    Node* y = x->parent;
    while (y != NULL && x == y->left) {
        x = y;
        y = y->parent;
    }
    return y;
}


Node* findNextNode(Node* x) {
    if (x->right != NULL) {
        return findMinNode(x->right);
    }
    Node* y = x->parent;
    while (y != NULL && x == y->right) {
        x = y;
        y = y->parent;
    }
    return y;
}


void buildThreads(Node* root) {
    Node* current = findMaxNode(root);
    Node* prev;
    while (current != NULL) {
        prev = findPrevNode(current);
        current->prev = prev;
        current = prev;
    }
}


Node* deleteNode(Node* root, char* key) {
    Node* nodeToDelete = findNode(root, key);
    if (nodeToDelete == NULL) {
        return root;
    }

    if (nodeToDelete->left == NULL && nodeToDelete->right == NULL) {
        if (nodeToDelete->parent == NULL) {
            return NULL;
        }
        if (nodeToDelete->parent->left == nodeToDelete) {
            nodeToDelete->parent->left = NULL;
        } else {
            nodeToDelete->parent->right = NULL;
        }
        freeNode(nodeToDelete);
        return root;
    }

    if (nodeToDelete->left == NULL) {
        if (nodeToDelete->parent == NULL) {
            return nodeToDelete->right;
        }
        if (nodeToDelete->parent->left == nodeToDelete) {
            nodeToDelete->parent->left = nodeToDelete->right;
        } else {
            nodeToDelete->parent->right = nodeToDelete->right;
        }
        nodeToDelete->right->parent = nodeToDelete->parent;
        freeNode(nodeToDelete);
        return root;
    }

    if (nodeToDelete->right == NULL) {
        if (nodeToDelete->parent == NULL) {
            return nodeToDelete->left;
        }
        if (nodeToDelete->parent->left == nodeToDelete) {
            nodeToDelete->parent->left = nodeToDelete->left;
        } else {
            nodeToDelete->parent->right = nodeToDelete->left;
        }
        nodeToDelete->left->parent = nodeToDelete->parent;
        freeNode(nodeToDelete);
        return root;
    }

    Node* successor = nodeToDelete->right;
    while (successor->left != NULL) {
        successor = successor->left;
    }
    strcpy(nodeToDelete->key, successor->key);
    nodeToDelete->value = successor->value;
    if (successor->parent->left == successor) {
        successor->parent->left = successor->right;
    } else {
        successor->parent->right = successor->right;
    }
    if (successor->right != NULL) {
        successor->right->parent = successor->parent;
    }
    freeNode(successor);
    return root;
}


void inorderTraversal(Node* root) {
    if (root != NULL) {
        inorderTraversal(root->right);
        printf("%s %d\n", root->key, root->value);
        inorderTraversal(root->left);
    }
}


void threadTraversal(Node* root) {
    Node* current = findMaxNode(root);
    while (current != NULL) {
        printf("%s - %d\n", current->key, current->value);
        current = findPrevNode(current);
    }
}
