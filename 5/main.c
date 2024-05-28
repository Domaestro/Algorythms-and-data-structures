#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "graph/graph.h"
#include "controllers/controllers.h"


int main() {
    const char* sms[] = {"0. Quit", "1. Add vertex", "2. Add edge", "3. Delete vertex", "4. Delete edge", "5. BFS", "6. Dijkstra", "7. MST", "8. Print graph", "9. Make a PNG of a graph"};

    Graph* graph = inputChoose();
    
    dialog(sms, 10, graph);
    
    return 0;
}
