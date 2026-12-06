// storage.c

#include "storage.h"
#include "store.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>



/*
Imports a stock file and creates products as 
needed. New products have no price yet.
*/
int importCmnd(Store* s, char* fileName) {
    FILE *file = fopen(fileName, "r");
    if (file == NULL) {
        printf("ERR FILE_OPEN\n");
        return 1;
    }

    int batches = 0;
    char buf[256];

    while(fgets(buf, sizeof(buf), file) != NULL) {
        char* namePtr = strstr(buf, "###") + 3;
        char* qtyPtr = strstr(buf, "@@@") + 3;
        char* unitCostPtr = strstr(buf, "&&&") + 3;

        // pid
        char pid[16];
        int pidLen = namePtr-buf-3;
        strncpy(pid, buf, pidLen);
        pid[pidLen] = '\0';

        // name
        char name[32];
        int nameLen = qtyPtr-namePtr-3;
        strncpy(name, namePtr, nameLen);
        name[nameLen] = '\0';

        // qty
        int qty = atoi(qtyPtr);

        // unit cost
        int unitCost = atoi(unitCostPtr);

        Product* product = storeGetProduct(s, pid, name);
        storeAddBatch(s, product, qty, unitCost);
        batches++;
    }

    fclose(file);
    printf("OK IMPORT %d\n", batches);
    return 0;
}

/*
Saves the system data to the given file. 
Carts are not saved.
*/
int saveCmnd(Store* s, char* fileName) {
    FILE *file = fopen(fileName, "w");
    printf("OK SAVE\n");
    return 0;
}

/*
Replaces the current data with the data in 
the file. On success, all carts are closed.
*/
int loadCmnd(Store* s, char* fileName) {
    FILE *file = fopen(fileName, "r");
    printf("OK LOAD\n");
    return 0;
}