#ifndef CONTROLLERS_H
#define CONTROLLERS_H

#include <readline/readline.h>
#include "../graph/graph.h"


Graph* inputChoose();
int dialog(const char *sms[], int size, Graph* tbl);
void quitProgramme(Graph* graph);
void D_addVertex(Graph* graph);
void D_addEdge(Graph* graph);
void D_deleteVertex(Graph* graph);
void D_deleteEdge(Graph* graph);
void D_BFS(Graph* graph);
void D_Dijkstra(Graph* graph);
void D_MST(Graph* graph);
void D_printGraph(Graph* graph);
void D_pngGraph(Graph* graph);

#endif
