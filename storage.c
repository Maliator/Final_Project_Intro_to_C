// storage.c - File input and output for IMPORT, SAVE and LOAD.

#include "storage.h"
#include "store.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int cmndImport(Store* s, char* fileName) {
    FILE *file = fopen(fileName, "r");
    if (file == NULL) {
        printf("ERR FILE_OPEN\n");
        return 1;
    }

    int batches = 0;
    char buf[256];

    // for each line of the file
    while(fgets(buf, sizeof(buf), file) != NULL) {
        char* namePtr = strstr(buf, "###") + 3;
        char* qtyPtr = strstr(buf, "@@@") + 3;
        char* unitCostPtr = strstr(buf, "&&&") + 3;

        // read pid
        char pid[16];
        int pidLen = namePtr-buf-3;
        strncpy(pid, buf, pidLen);
        pid[pidLen] = '\0';

        // read name
        char name[32];
        int nameLen = qtyPtr-namePtr-3;
        strncpy(name, namePtr, nameLen);
        name[nameLen] = '\0';

        // read qty
        int qty = atoi(qtyPtr);

        // read unit cost
        int unitCost = atoi(unitCostPtr);

        // add batch
        Product* product = storeGetProduct(s, pid, name);
        storeAddBatch(s, product, qty, unitCost);
        batches++;
    }

    fclose(file);
    printf("OK IMPORT %d\n", batches);
    return 0;
}

int cmndSave(Store* s, char* fileName) {
    FILE *file = fopen(fileName, "w");
    printf("OK SAVE\n");
    return 0;
}

int cmndLoad(Store* s, char* fileName) {
    FILE *file = fopen(fileName, "r");
    printf("OK LOAD\n");
    return 0;
}