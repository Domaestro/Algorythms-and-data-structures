#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tree/tree.h"
#include "controllers/controllers.h"


int main() {
    const char* sms[] = {"0. Quit", "1. Traverse tree", "2. Insert element", "3. Find element", "4. Delete element", "5. Find min", "6. Make a PNG of a tree"};

    BinTree* tree = inputChoose();
    
    dialog(sms, 7, tree);
    
    return 0;
}
