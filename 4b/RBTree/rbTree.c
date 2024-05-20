#include <stdio.h>
#include <stdlib.h>
#include "rbTree.h"


RBTree* createTree() {
    RBTree* tree = (RBTree*)malloc(sizeof(RBTree));
    tree->root = NULL;
    return tree;
}


void inorderTraversal(Node* node) {
    if(node != NULL) {
        inorderTraversal(node->left);
        printf("%d - %d; ", node->key, node->value);
        inorderTraversal(node->right);
    }
}


Node* findNode(Node* root, unsigned key) {
    Node* current = root;
    while (current != NULL) {
        if (key < current->key) {
            current = current->left;
        } else if (key > current->key) {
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


void leftRotate(RBTree* tree, Node* node_x) {
    Node* node_y = node_x->right;
    node_x->right = node_y->left;
    if (node_y->left != NULL)
        node_y->left->parent = node_x;
    node_y->parent = node_x->parent;
    if (node_x->parent != NULL) {
        if (node_x->parent->left == node_x) node_x->parent->left = node_y;
        else node_x->parent->right = node_y;
    } else {
        tree->root = node_y;
    }
    node_y->left = node_x;
    node_x->parent = node_y;
}


void rightRotate(RBTree* tree, Node* node_y) {
    Node* node_x = node_y->left;
    node_y->left = node_x->right;
    if (node_x->right != NULL)
        node_x->right->parent = node_y;
    node_x->parent = node_y->parent;
    if (node_y->parent != NULL) {
        if (node_y == node_y->parent->right) node_y->parent->right = node_x;
        else node_y->parent->left = node_x;
    } else {
        tree->root = node_x;
    }
    node_x->right = node_y;
    node_y->parent = node_x;
}


void insertBalance(RBTree* tree, Node* node) {
    Node* parent = NULL;
    Node* grandparent = NULL;
    while ((node != tree->root) && (node->color != 'B') && (node->parent->color == 'R')) {
        parent = node->parent;
        grandparent = node->parent->parent;
        if (parent == grandparent->left) {
            Node* uncle = grandparent->right;
            if (uncle != NULL && uncle->color == 'R') {
                grandparent->color = 'R';
                parent->color = 'B';
                uncle->color = 'B';
                node = grandparent;
            } else {
                if (node == parent->right) {
                    leftRotate(tree, parent);
                    node = parent;
                    parent = node->parent;
                }
                rightRotate(tree, grandparent);
                char t = parent->color;
                parent->color = grandparent->color;
                grandparent->color = t;
                node = parent;
            }
        } else {
            Node* uncle = grandparent->left;
            if ((uncle != NULL) && (uncle->color == 'R')) {
                grandparent->color = 'R';
                parent->color = 'B';
                uncle->color = 'B';
                node = grandparent;
            } else {
                if (node == parent->left) {
                    rightRotate(tree, parent);
                    node = parent;
                    parent = node->parent;
                }
                leftRotate(tree, grandparent);
                char t = parent->color;
                parent->color = grandparent->color;
                grandparent->color = t;
                node = parent;
            }
        }
    }
}

// void insertBalance(RBTree* tree, Node* node) {
//     Node* parent = NULL;
//     Node* grandparent = NULL;
// 
//     while (node->color == 'R' && node->parent->color == 'R') {
//         parent = node->parent;
//         grandparent = parent->parent;
// 
//         if (parent == grandparent->left) {
//             Node* uncle = grandparent->right;
//             if (uncle->color == 'R') {
//                 parent->color = 'B';
//                 uncle->color = 'B';
//                 grandparent->color = 'R';
//                 node = grandparent;
//             } else {
//                 if (node == parent->right) {
//                     leftRotate(tree, parent);
//                     node = parent;
//                     parent = node->parent;
//                 }
//                 parent->color = 'B';
//                 grandparent->color = 'R';
//                 rightRotate(tree, grandparent);
//             }
//         } else {
//             Node* uncle = grandparent->left;
//             if (uncle->color == 'R') {
//                 parent->color = 'B';
//                 uncle->color = 'B';
//                 grandparent->color = 'R';
//                 node = grandparent;
//             } else {
//                 if (node == parent->left) {
//                     rightRotate(tree, parent);
//                     node = parent;
//                     parent = node->parent;
//                 }
//                 parent->color = 'B';
//                 grandparent->color = 'R';
//                 leftRotate(tree, grandparent);
//             }
//         }
//     }
// }


void insert(RBTree* tree, unsigned key, unsigned value) {
    Node* node = (Node *)malloc(sizeof(Node));;
    node->key = key;
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    node->parent = NULL;
    node->color = 'B';
    Node* cur = tree->root;
    Node* prev = NULL;
    while (cur != NULL) {
        prev = cur;
        if (node->key < cur->key) cur = cur->left;
        else cur = cur->right;
    }
    node->parent = prev;
    if (prev != NULL) {
        if (node->key < prev->key) prev->left = node;
        else prev->right = node;
    } else {
        tree->root = node;
    }
    node->color = 'R';
    insertBalance(tree, node);
}


void deleteBalance(RBTree* tree, Node* node, Node* parent) {
    Node* bal = NULL;
    while ((!node || node->color=='B') && node != tree->root) {
        if (parent->left == node) {
            bal = parent->right;
            if (bal->color=='R') {
                bal->color = 'B';
                parent->color = 'R';
                leftRotate(tree, parent);
                bal = parent->right;
            }
            if ((!bal->left || bal->left->color=='B') && (!bal->right || bal->right->color=='B')) {
                bal->color = 'R';
                node = parent;
                parent = node->parent;
            } else {
                if (!bal->right || bal->right->color=='B') {
                    bal->left->color = 'B';
                    bal->color = 'R';
                    rightRotate(tree, bal);
                    bal = parent->right;
                }
                bal->color = parent->color;
                parent->color = 'B';
                bal->right->color = 'B';
                leftRotate(tree, parent);
                node = tree->root;
                break;
            }
        } else {
            bal = parent->left;
            if (bal->color=='R') {
                bal->color = 'B';
                parent->color = 'R';
                rightRotate(tree, parent);
                bal = parent->left;
            }
            if ((!bal->left || bal->left->color=='B') && (!bal->right || bal->right->color=='B')) {
                bal->color = 'R';
                node = parent;
                parent = node->parent;
            } else {
                if (!bal->left || bal->left->color=='B') {
                    bal->right->color = 'B';
                    bal->color = 'R';
                    leftRotate(tree, bal);
                    bal = parent->left;
                }
                bal->color = parent->color;
                parent->color = 'B';
                bal->left->color = 'B';
                rightRotate(tree, parent);
                node = tree->root;
                break;
            }
        }
    }
    if (node) node->color = 'B';
}


void deleteNode(RBTree* tree, unsigned key) {
    Node* node = findNode(tree->root, key);
    Node* child = NULL; 
    Node* parent = NULL;
    char color;
    if (node != NULL && node->left!=NULL && node->right!=NULL) {
        Node* replace = node;
        replace = replace->right;
        while (replace->left != NULL) replace = replace->left;
        if (node->parent) {
            if (node->parent->left == node) node->parent->left = replace;
            else node->parent->right = replace;
        } else tree->root = replace;
        color = replace->color;
        child = replace->right;
        parent = replace->parent;
        if (parent != node) {
            if (child) child->parent = parent;
            parent->left = child;
            replace->right = node->right;
            node->right->parent = replace;
        } else {
            parent = replace;
        }
        replace->parent = node->parent;
        replace->left = node->left;
        replace->color = node->color;
        node->left->parent = replace;

        if (color == 'B') deleteBalance(tree, child, parent);
        free(node);
        return;
    }

    if (node->left != NULL) child = node->left;
    else child = node->right;
    color = node->color;
    parent = node->parent;
    if (child) child->parent = parent;
    if (parent) {
        if (parent->left == node) parent->left = child;
        else parent->right = child;
    } else tree->root = child;
    if (color != 'B') {
        free(node);
    } else {
        deleteBalance(tree, child, parent);
        free(node);
    }
}


void freeNodes(Node* node) {
    if (node!=NULL) {
        if (node->right != NULL) freeNodes(node->right);
        if (node->left != NULL) freeNodes(node->left);
        free(node);
    } else {
        return;
    }
}

void freeTree(RBTree* tree) {
    if (tree != NULL)
        freeNodes(tree->root);
    free(tree);
}


void _treeToPNG(Node* root, FILE* fd) {
    static int nil = 0;
    if(root->left != NULL) {
        printf("LOG: GRAPHVIZ:key - %d\n", root->key);
        fprintf(fd, "   u_%d -> u_%d;\n", root->key, root->left->key);
        fprintf(fd, "   u_%d [label=\"(%d,%d)\", color=%s];\n", root->key, root->key, root->value, root->color == 'B' ? "black": "red");
        fprintf(fd, "   u_%d [label=\"(%d,%d)\", color=%s];\n", root->left->key, root->left->key, root->left->value, root->color == 'B' ? "black": "red");
        _treeToPNG(root->left, fd);
    } else {
        printf("LOG: GRAPHVIZ:key - %d\n",root->key);
        fprintf(fd, "   null%d [shape=point];\n", nil);
        fprintf(fd, "   u_%d -> null%d;\n",root->key, nil);
        fprintf(fd, "   u_%d [label=\"(%d,%d)\", color=%s];\n", root->key, root->key, root->value, root->color == 'B' ? "black": "red");
        nil++;
    }
    if(root->right != NULL){
        printf("LOG: GRAPHVIZ:key - %d\n",root->value);
        fprintf(fd, "   u_%d -> u_%d;\n", root->key, root->right->key);
        fprintf(fd, "   u_%d [label=\"(%d,%d)\", color=%s];\n", root->key, root->key, root->value, root->color == 'B' ? "black": "red");
        fprintf(fd, "   u_%d [label=\"(%d,%d)\", color=%s];\n", root->right->key, root->right->key, root->right->value, root->color == 'B' ? "black": "red");
        _treeToPNG(root->right, fd);
    } else {
        printf("LOG: GRAPHVIZ:key - %d\n",root->key);
        fprintf(fd, "   null%d [shape=point];\n", nil);
        fprintf(fd, "   u_%d -> null%d;\n",root->key, nil);
        fprintf(fd, "   u_%d [label=\"(%d,%d)\", color=%s];\n", root->key, root->key, root->value, root->color == 'B' ? "black": "red");
        nil++;
    }
}


void treeToPNG(RBTree* tree, const char* fn) {
    FILE* fd = fopen("buf.dot", "w");
    fprintf(fd, "digraph G{\n");
    Node* pnt = tree->root;
    if(pnt == NULL){
        fprintf(fd, "\n");
    } else if(pnt->left == NULL && pnt->right == NULL){
        fprintf(fd, "   (%d,%d);\n", pnt->key, pnt->value);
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


void importFromFile(RBTree* tree, const char* filename) {
    FILE* file = fopen(filename, "r");
    unsigned key, value;
    if (file == NULL) return;
    while (fscanf(file, "%u - %u", &key, &value) == 2)
        insert(tree, key, value);
    fclose(file);
}
