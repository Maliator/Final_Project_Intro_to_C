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
        storeAppendBatch(s, product, qty, unitCost);
        batches++;
    }

    fclose(file);
    printf("OK IMPORT %d\n", batches);
    return 0;
}

int cmndSave(Store* s, char* fileName) {
    FILE *file = fopen(fileName, "w");
    if (file == NULL) {
        printf("ERR FILE_OPEN\n");
        return 1;
    }

    // next batch
    fprintf(file, "NEXT_BATCH %d\n", s->nextBatchId);

    // products
    int productCount = 0;
    for (Product* cur = s->products; cur != NULL; cur = cur->next) productCount++;
    fprintf(file, "PRODUCTS %d\n", productCount);
    for (Product* cur = s->products; cur != NULL; cur = cur->next) {
        fprintf(file, "%s %d\n%s\n", cur->pid, cur->price, cur->name);
    }

    // promo
    fprintf(file, "PROMO %d\n", s->hasPromo);
    if(s->hasPromo) {
        fprintf(file, "%s %d %s %d\n", s->promoA, s->promoN, s->promoB, s->promoP);
    }

    // totals
    fprintf(file, "TOTALS %d %d %d\n", s->revenue, s->cogs, s->giftCost);

    // batches
    int batchCount = 0;
    for (Product* curProduct = s->products; curProduct != NULL; curProduct = curProduct->next) {
        for (Batch* curBatch = curProduct->head; curBatch != NULL; curBatch = curBatch->next) {
            if (curBatch->qty > 0) batchCount++;
        }
    }
    fprintf(file, "BATCHES %d\n", batchCount);

    for (Product* curProduct = s->products; curProduct != NULL; curProduct = curProduct->next) {
        for (Batch* curBatch = curProduct->head; curBatch != NULL; curBatch = curBatch->next) {
            if (curBatch->qty > 0) {
                fprintf(file, "%s %d %d %d\n", curProduct->pid, curBatch->id, curBatch->qty, curBatch->unitCost);
            }
        }
    }

    printf("OK SAVE\n");
    fclose(file);
    return 0;
}

// Read one line from file and remove \n character.
static char* readNextLine(FILE* file, char* buf, int size) {
    if (fgets(buf, size, file) != NULL) {
        char* newLinePtr = strstr(buf, "\n");
        if (newLinePtr != NULL) *newLinePtr = '\0';
        return buf;
    }
    return NULL;
}

int cmndLoad(Store* s, char* fileName) {
    FILE *file = fopen(fileName, "r");
    if (file == NULL) {
        printf("ERR FILE_OPEN\n");
        return 1;
    }

    storeClear(s);

    char buf[256];

    // next batch
    readNextLine(file, buf, sizeof(buf));
    sscanf(buf, "NEXT_BATCH %d", &(s->nextBatchId));

    // products
    int productCount;
    readNextLine(file, buf, sizeof(buf));
    sscanf(buf, "PRODUCTS %d", &productCount);
    for (int i = 0; i < productCount; i++) {
        int price;
        char pid[16], name[32];

        readNextLine(file, buf, sizeof(buf));
        sscanf(buf, "%15s %d", pid, &price);
        readNextLine(file, name, sizeof(name));

        Product* product = storeGetProduct(s, pid, name);
        product->price = price;
    }

    // promo
    int promoCount;
    readNextLine(file, buf, sizeof(buf));
    sscanf(buf, "PROMO %d", &promoCount);
    s->hasPromo = promoCount;
    if (promoCount) {
        readNextLine(file, buf, sizeof(buf));
        sscanf(buf, "%15s %d %15s %d", s->promoA, &(s->promoN), s->promoB, &(s->promoP));
    }

    // totals
    readNextLine(file, buf, sizeof(buf));
    sscanf(buf, "TOTALS %d %d %d", &(s->revenue), &(s->cogs), &(s->giftCost));

    // batches
    int batchCount;
    readNextLine(file, buf, sizeof(buf));
    sscanf(buf, "BATCHES %d", &batchCount);
    for (int i = 0; i < batchCount; i++) {
        char pid[16];
        int batchId, qty, unitCost;
        readNextLine(file, buf, sizeof(buf));
        sscanf(buf, "%15s %d %d %d", pid, &batchId, &qty, &unitCost);
        Product* product = storeFindProduct(s, pid);
        stoerAddBatch(s, product, batchId, qty, unitCost);
    }

    fclose(file);
    printf("OK LOAD\n");
    return 0;
}