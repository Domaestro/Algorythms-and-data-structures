#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "RBTree/rbTree.h"
#include "controllers/controllers.h"


int main() {
    const char* sms[] = {"0. Quit", "1. Traverse tree", "2. Insert element", "3. Find element", "4. Delete element", "5. Find max", "6. Make a PNG of a tree"};

    RBTree* tree = inputChoose();
    
    dialog(sms, 7, tree);
    
    return 0;
}
