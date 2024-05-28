#include <readline/readline.h>
#include "controllers.h"
#include "../graph/graph.h"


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


int getUnsigned(unsigned* a, char* message) {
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


Graph* inputChoose() {
    Graph* g;
    int ch;
    getInt(&ch, "Выберите тип ввода (1) - вручную, (2) - из файла: ");
    if (ch == 1) {
        g = (Graph*)malloc(sizeof(Graph));
        g->csize = 0;
        g->vertexes = malloc(1*sizeof(Vertex*));
    }
    else if (ch == 2) {
        char* filename = readline("Enter filename: ");
        g = importGraphFromFile(filename);
        free(filename);
    }
    return g;
}


int dialog(const char *sms[], int size, Graph* graph) {
    void (*funcs[])(Graph*) = {quitProgramme, D_addVertex, D_addEdge, D_deleteVertex, D_deleteEdge, D_BFS, D_Dijkstra, D_MST, D_printGraph, D_pngGraph};
    while (1) {
        for (int i = 0; i < size; i++) {
            puts(sms[i]);
        }
        int k;
        int n = scanf("%d", &k);
        if (n == 0) exit(0);
        funcs[k](graph);
    }
}


void quitProgramme(Graph* graph) {
    freeGraph(graph);
    exit(0);
}


void D_addVertex(Graph* graph) {
    char* name = readline("Введите имя компьютера: ");
    int port;
    getInt(&port, "Введите номер порта сервиса: ");
    addVertex(graph, name, port);
}


void D_addEdge(Graph* graph) {
    char* name1 = readline("Введите имя исходящего компьютера:");
    char* name2 = readline("Введите имя принимающего компьютера:");
    int count;
    getInt(&count, "Введите количество допустимых портов в списке: ");
    unsigned* p = (unsigned*)malloc(count*sizeof(unsigned));
    for (int i = 0; i < count; i++) {
        getUnsigned(&p[i], "Введите порт: ");
    }
    addEdge(graph, name1, name2, count, p);
}


void D_deleteVertex(Graph* graph) {
    char* name = readline("Имя компьютера ");
    deleteVertex(graph, name);
}


void D_deleteEdge(Graph* graph) {
    char* name1 = readline("Введите имя исходящего компьютера:");
    char* name2 = readline("Введите имя принимающего компьютера:");
    deleteEdge(graph, name1, name2);
}


void D_BFS(Graph* graph) {
    char* name = readline("Имя компьютера ");
    BFS(graph, name);
}


void D_Dijkstra(Graph* graph) {
    char* name1 = readline("Введите имя исходящего компьютера:");
    char* name2 = readline("Введите имя принимающего компьютера:");
    dijkstra(graph, name1, name2);
}


void D_MST(Graph* graph) {
    int port;
    getInt(&port, "Введите номер порта для построения остова: ");
    buildMinimumSpanningTree(graph, port);
}


void D_printGraph(Graph* graph) {
    printGraphStructure(graph);
}


void D_pngGraph(Graph* graph) {
    char* filename = readline("Enter picture name: ");
    graphToPng(graph, filename);
    free(filename);
}
