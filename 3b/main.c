#include "hashTable/hashTable.h"
#include "controllers/controllers.h"


int main() {
    const char* sms[] = {"0. Quit", "1. Display table", "2. Insert value", "3. Find element", "4. Delete element", "5. Import table", "6. Export table"};
    
    Table* t = inputChoose();
    
    dialog(sms, 7, t);
    
    return 0;
}

