#ifndef GRAPH_H
#define GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdbool.h>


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


typedef struct QueueNode {
    Vertex* vertex;
    struct QueueNode* next;
} QueueNode;


typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
} Queue;


typedef struct ShortestPathInfo {
    int distance;
    int previous_vertex_index;
} ShortestPathInfo;


ListNode* pushBack(ListNode* head, char* computer_name, unsigned count, unsigned* edge_ports);
ListNode* deleteNode(ListNode* head, char* computer_name);
void freeList(ListNode* head);
int findVertexIndex(Graph* graph, char* name);
int addVertex(Graph* graph, char* computer_name, unsigned port);
int addEdge(Graph* graph, char* name1, char* name2, unsigned count, unsigned* ports);
int deleteVertex(Graph* graph, char* name);
int deleteEdge(Graph* graph, char* name1, char* name2);
void printAvailablePorts(ListNode* node);
void printGraphStructure(Graph* graph);
void freeGraph(Graph* graph);
void graphToPng(Graph* graph, char* filename);
Queue* createQueue();
bool isEmpty(Queue* queue);
bool checkEdge(unsigned service_port, ListNode* node);
void enqueue(Queue* queue, Vertex* vertex);
Vertex* dequeue(Queue* queue);
void BFS(Graph* graph, char* start_computer_name);
void dijkstra(Graph* graph, char* name1, char* name2);
void buildMinimumSpanningTree(Graph* graph, unsigned service_port);
Graph* importGraphFromFile(char* filename);


#endif
