#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>
#include <readline/readline.h>

#include "graph.h"


#define MAX_VERTICES 100
#define INF INT_MAX


ListNode* pushBack(ListNode* head, char* computer_name, unsigned count, unsigned* edge_ports) {
    ListNode* new_node = (ListNode*)malloc(sizeof(ListNode));
    ListNode* last = head;

    new_node->computer_name = strdup(computer_name);
    new_node->count = count;
    new_node->edge_ports = malloc(sizeof(unsigned)*count);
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
    return head;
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
    if (findVertexIndex(graph, computer_name) != -1) return 1;
    Vertex* newV = (Vertex*)malloc(sizeof(Vertex));
    newV->computer_name = strdup(computer_name);
    newV->port = port;
    newV->smej = NULL;
    graph->csize+=1;
    graph->vertexes=realloc(graph->vertexes, sizeof(Vertex*)*graph->csize);
    graph->vertexes[graph->csize-1] = newV; // мб траблы будут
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
    int index = findVertexIndex(graph, name);
    if (index == -1)
        return 1; 

    Vertex** new_vertexes = (Vertex**)malloc((graph->csize - 1) * sizeof(Vertex*));
    if (!new_vertexes) {
        printf("Ошибка выделения памяти\n");
        return 1;
    }

    int new_index = 0;
    for (int i = 0; i < graph->csize; i++) {
        if (i != index) {
            new_vertexes[new_index] = graph->vertexes[i];
            new_index++;
        } else {
            freeList(graph->vertexes[i]->smej);
            free(graph->vertexes[i]->computer_name);
            free(graph->vertexes[i]);
        }
    }

    free(graph->vertexes);
    graph->vertexes = new_vertexes;
    graph->csize--;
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


void freeGraph(Graph* graph) {
    char** computer_names = (char**)malloc(graph->csize*sizeof(char*));
    int number_of_computers = graph->csize;
    for(int i = 0; i < number_of_computers; i++) {
        computer_names[i] = strdup(graph->vertexes[i]->computer_name);
    }
    for(int i = 0; i < number_of_computers; i++) {
        deleteVertex(graph, computer_names[i]);
    }
    for(int i = 0; i < number_of_computers; i++) {
        free(computer_names[i]);
    }
    free(computer_names);
    free(graph);
}


void graphToPng(Graph* graph, char* filename) {
    FILE* file = fopen("buf.dot", "w");
    if (file == NULL) {
        printf("Ошибка открытия файла\n");
        return;
    }

    fprintf(file, "digraph G {\n");

    for (int i = 0; i < graph->csize; i++) {
        fprintf(file, "    %s [label=\"%s (%d)\"];\n", graph->vertexes[i]->computer_name, graph->vertexes[i]->computer_name, graph->vertexes[i]->port);

        ListNode* current = graph->vertexes[i]->smej;
        while (current != NULL) {
            fprintf(file, "    %s -> %s [label=\"", graph->vertexes[i]->computer_name, current->computer_name);
            for (int j = 0; j < current->count; j++) {
                fprintf(file, "%u", current->edge_ports[j]);
                if (j < current->count - 1) {
                    fprintf(file, ",");
                }
            }
            fprintf(file, "\"];\n");
            current = current->next;
        }
    }

    fprintf(file, "}\n");
    fclose(file);

    char command[100];
    sprintf(command, "dot -Tpng buf.dot -o %s", filename);
    system(command);
}


Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->front = NULL;
    queue->rear = NULL;
    return queue;
}


bool isEmpty(Queue* queue) {
    return queue->front == NULL;
}


bool checkEdge(unsigned service_port, ListNode* node) {
    for(int i = 0; i < node->count; i++) {
        if (service_port == node->edge_ports[i])
            return true;
    }
    return false;
}


void enqueue(Queue* queue, Vertex* vertex) {
    QueueNode* temp = (QueueNode*)malloc(sizeof(QueueNode));
    temp->vertex = vertex;
    temp->next = NULL;

    if (isEmpty(queue)) {
        queue->front = queue->rear = temp;
        return;
    }

    queue->rear->next = temp;
    queue->rear = temp;
}


Vertex* dequeue(Queue* queue) {
    if (isEmpty(queue)) {
        return NULL;
    }

    QueueNode* temp = queue->front;
    Vertex* vertex = temp->vertex;
    queue->front = queue->front->next;

    if (queue->front == NULL) {
        queue->rear = NULL;
    }

    free(temp);
    return vertex;
}


void BFS(Graph* graph, char* start_computer_name) {
    if (graph == NULL) {
        return;
    }

    Queue* queue = createQueue();
    bool* visited = (bool*)malloc(graph->csize * sizeof(bool));

    for (int i = 0; i < graph->csize; i++) {
        visited[i] = false;
    }

    for (int i = 0; i < graph->csize; i++) {
        if (strcmp(graph->vertexes[i]->computer_name, start_computer_name) == 0 && !visited[i]) {
            unsigned service_port = graph->vertexes[i]->port;
            visited[i] = true;
            enqueue(queue, graph->vertexes[i]);

            while (!isEmpty(queue)) {
                Vertex* current_vertex = dequeue(queue);
                printf("%s ", current_vertex->computer_name);

                ListNode* temp = current_vertex->smej;
                while (temp != NULL) {
                    int j;
                    for (j = 0; j < graph->csize; j++) {
                        if (strcmp(graph->vertexes[j]->computer_name, temp->computer_name) == 0 && !visited[j] && graph->vertexes[j]->port == service_port && checkEdge(service_port, temp)) {
                            visited[j] = true;
                            enqueue(queue, graph->vertexes[j]);
                        }
                    }
                    temp = temp->next;
                }
            }
        }
    }
    printf("\n");

    free(visited);
    free(queue);
}


void dijkstra(Graph* graph, char* name1, char* name2) {
    int start_vertex_index = findVertexIndex(graph, name1);
    int end_vertex_index = findVertexIndex(graph, name2);
    unsigned service_port = graph->vertexes[start_vertex_index]->port;
    ShortestPathInfo shortest_paths[MAX_VERTICES];
    int visited[MAX_VERTICES] = {0};

    for (int i = 0; i < graph->csize; i++) {
        shortest_paths[i].distance = INF;
        shortest_paths[i].previous_vertex_index = -1;
    }

    shortest_paths[start_vertex_index].distance = 0;

    for (int i = 0; i < graph->csize; i++) {
        int min_distance = INF;
        int current_vertex_index = -1;

        for (int j = 0; j < graph->csize; j++) {
            if (!visited[j] && shortest_paths[j].distance < min_distance) {
                min_distance = shortest_paths[j].distance;
                current_vertex_index = j;
            }
        }

        if (current_vertex_index == -1) {
            break;
        }

        visited[current_vertex_index] = 1;

        for (ListNode* neighbor = graph->vertexes[current_vertex_index]->smej; neighbor != NULL; neighbor = neighbor->next) {
            int neighbor_index = findVertexIndex(graph, neighbor->computer_name);
            int edge_weight = 0;
            if (graph->vertexes[neighbor_index]->port != service_port || checkEdge(service_port, neighbor) == false)
                continue;
            if (!visited[neighbor_index] && shortest_paths[current_vertex_index].distance + edge_weight < shortest_paths[neighbor_index].distance) {
                shortest_paths[neighbor_index].distance = shortest_paths[current_vertex_index].distance + edge_weight;
                shortest_paths[neighbor_index].previous_vertex_index = current_vertex_index;
            }
        }
    }

    int current_vertex_index = end_vertex_index;
    printf("Shortest path from %s to %s: ", graph->vertexes[start_vertex_index]->computer_name, graph->vertexes[end_vertex_index]->computer_name);
    while (current_vertex_index != -1) {
        printf("%s; ", graph->vertexes[current_vertex_index]->computer_name);
        current_vertex_index = shortest_paths[current_vertex_index].previous_vertex_index;
    }
    printf("\n");
}


void buildMinimumSpanningTree(Graph* graph, unsigned service_port) {
    int num_vertices = graph->csize;
    int* parent = (int*)malloc(num_vertices * sizeof(int));
    int* key = (int*)malloc(num_vertices * sizeof(int));
    bool* mst_set = (bool*)malloc(num_vertices * sizeof(bool));

    for (int i = 0; i < num_vertices; i++) {
        key[i] = INT_MAX;
        mst_set[i] = false;
    }

    key[0] = 0;
    parent[0] = -1;

    for (int count = 0; count < num_vertices - 1; count++) {
        int min_key = INT_MAX;
        int min_index;

        for (int v = 0; v < num_vertices; v++) {
            if (!mst_set[v] && key[v] < min_key) {
                min_key = key[v];
                min_index = v;
            }
        }

        mst_set[min_index] = true;

        for (int v = 0; v < num_vertices; v++) {
            if (!mst_set[v] && graph->vertexes[min_index]->port == service_port &&
                checkEdge(service_port, graph->vertexes[v]->smej)) {
                if (graph->vertexes[min_index]->port == service_port && checkEdge(service_port, graph->vertexes[v]->smej) &&graph->vertexes[min_index]->port == service_port && key[v] > 0) {
                    parent[v] = min_index;
                    key[v] = 0;
                }
            }
        }
    }

    for (int i = 1; i < num_vertices; i++) {
        printf("Edge: %s - %s\n", graph->vertexes[parent[i]]->computer_name, graph->vertexes[i]->computer_name);
    }

    free(parent);
    free(key);
    free(mst_set);
}


Graph* importGraphFromFile(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return NULL;
    }
    
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    graph->csize = 0;
    graph->vertexes = malloc(1*sizeof(Vertex*));

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        char* token = strtok(line, ":");
        char* computer_name = strtok(token, " ");
        unsigned port;
        sscanf(strtok(NULL, " "), "(%u)", &port);

        addVertex(graph, computer_name, port);

        char* neighbors = strtok(NULL, ":");
        char* neighbor = strtok(neighbors, ";");
        while (neighbor != NULL) {
            char* neighbor_name = strtok(neighbor, " ");
            unsigned neighbor_count;
            sscanf(strtok(NULL, " "), "(%u)", &neighbor_count);

            unsigned* neighbor_ports = (unsigned*)malloc(neighbor_count * sizeof(unsigned));
            for (unsigned i = 0; i < neighbor_count; i++) {
                sscanf(strtok(NULL, ";"), "%u", &neighbor_ports[i]);
            }

            addEdge(graph, computer_name, neighbor_name, neighbor_count, neighbor_ports);

            free(neighbor_ports);
            neighbor = strtok(NULL, ";");
        }
    }

    fclose(file);
    return graph;
}
