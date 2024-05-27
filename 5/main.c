#include <stdio.h>
#include <stdlib.h>
#include <string.h>




typedef struct ListNode {
    char* computer_name;
    unsigned count;
    unsigned* edge_ports;
    struct ListNode* next;
} ListNode;


typedef struct Vertex {
    char* computer_name;
    unsigned port;
    ListNode* smej;
} Vertex;


typedef struct Graph {
    int csize;
    Vertex** vertexes; // массив указателей на существующие вершины
} Graph;



ListNode* pushBack(ListNode* head, char* computer_name, unsigned count, unsigned* edge_ports) {
    ListNode* new_node = (ListNode*)malloc(sizeof(ListNode));
    ListNode* last = head;

    new_node->computer_name = strdup(computer_name);
    new_node->count = count;
    new_node->edge_ports = malloc(sizeof(unsigned)*count); //edge_ports; // мб будут траблы (надо аналогично strcmp но для массива чисел)
    memcpy(new_node->edge_ports, edge_ports, sizeof(unsigned)*count);
    new_node->next = NULL;

    if (last == NULL) {
        last = new_node;
        return last;
    }

    while (last->next != NULL) {
        last = last->next;
    }

    last->next = new_node;
    return last;
}


ListNode* deleteNode(ListNode* head, char* computer_name) {
    ListNode* temp = head;
    ListNode* prev = NULL;
    if (temp != NULL && strcmp(temp->computer_name, computer_name) == 0) {
        head = temp->next;
        free(temp->computer_name);
        free(temp->edge_ports);
        free(temp);
        return head;
    }
    while (temp != NULL && strcmp(temp->computer_name, computer_name) != 0) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) {
        return head;
    }
    prev->next = temp->next;
    free(temp->computer_name);
    free(temp->edge_ports);
    free(temp);
    return head;
}


void freeList(ListNode* head) {
    ListNode* last = head;
    if (last == NULL) {
        return;
    }
    ListNode* tmp = NULL;
    while (last != NULL) {
        tmp = last;
        last = last->next;
        free(tmp->computer_name);
        free(tmp->edge_ports);
        free(tmp);
    }
}


int findVertexIndex(Graph* graph, char* name) {
    for(int ind = 0; ind < graph->csize; ind++) {
        if (strcmp(graph->vertexes[ind]->computer_name, name) == 0) {
            return ind;
        }
    }
    return -1;
}


int addVertex(Graph* graph, char* computer_name, unsigned port) {
    Vertex* newV = (Vertex*)malloc(sizeof(Vertex));
    newV->computer_name = strdup(computer_name);
    newV->port = port;
    newV->smej = NULL;
    // добавить проверку на создание дубликата
    graph->csize+=1;
    graph->vertexes=realloc(graph->vertexes, graph->csize);
    graph->vertexes[graph->csize-1] = newV; // мб траблы будут
    //printf("В граф добавлена вершина %s %d\n", newV->computer_name, newV->port);
    return 0;
}


int addEdge(Graph* graph, char* name1, char* name2, unsigned count, unsigned* ports) {
    int ind = findVertexIndex(graph, name1);
    if (ind == -1)
        return 1;
    graph->vertexes[ind]->smej = pushBack(graph->vertexes[ind]->smej, name2, count, ports);
    return 0;
}


int deleteVertex(Graph* graph, char* name) {
    int ind = findVertexIndex(graph, name);
    if (ind == -1)
        return 1;
    freeList(graph->vertexes[ind]->smej);
    graph->vertexes[ind]->smej = NULL;
    Vertex** newVertexes = malloc(sizeof(unsigned)*(graph->csize-1));
    int j = 0;
    for(int i = 0; i < graph->csize; i++) {
        if( strcmp(graph->vertexes[i]->computer_name, name) != 0) {
            newVertexes[j] = graph->vertexes[i];
            j++;
        }
    }
    free(graph->vertexes);
    graph->vertexes = newVertexes;
    graph->csize-=1;
    return 0;
}


int deleteEdge(Graph* graph, char* name1, char* name2) {
    int ind = findVertexIndex(graph, name1);
    if (ind == -1)
        return 1;
    graph->vertexes[ind]->smej = deleteNode(graph->vertexes[ind]->smej, name2);
    return 0;
}


void printAvailablePorts(ListNode* node) {
    printf("(");
    for(int i = 0; i < node->count; i++) {
        printf("%d;", node->edge_ports[i]);
    }
    printf(")");
}


void printGraphStructure(Graph* graph) {
    printf("Number of vertexes: %d\n", graph->csize);
    for (int i = 0; i < graph->csize; i++) {
        printf("%s (%u): ", graph->vertexes[i]->computer_name, graph->vertexes[i]->port);
        ListNode* node = graph->vertexes[i]->smej;
        while (node != NULL){
            printf("%s ", node->computer_name);
            printAvailablePorts(node);
            printf("; ");
            node = node->next;
        }
        printf("\n");
    }
    printf("\n");
}


int main() {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->csize = 0;
    graph->vertexes = NULL;
    addVertex(graph, "comp1", 80);
    addVertex(graph, "comp2", 80);
    addVertex(graph, "comp3", 81);
    unsigned p[3] = {80, 81, 443};
    unsigned p2[2] = {80, 81};
    addEdge(graph, "comp1", "comp2", 3, p);
    addEdge(graph, "comp2", "comp3", 3, p);
    addEdge(graph, "comp3", "comp1", 2, p2);
    addEdge(graph, "comp3", "comp2", 3, p);
    printGraphStructure(graph);
    deleteVertex(graph, "comp1");
    deleteVertex(graph, "comp2");
    deleteVertex(graph, "comp3");
    printGraphStructure(graph);
    return 0;
}
