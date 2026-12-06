#include "store.h"
#include "storage.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int handleCommand(Store* store, char* cmnd) {
    if(!strcmp("IMPORT", cmnd)) {
        char fileName[256];
        scanf("%s", fileName);
        importCmnd(store, fileName);
        return 0;
    } else if (!strcmp("PRICE", cmnd)) {
        char pid[16];
        int price;
        scanf("%15s%d", pid, &price);
        priceCmnd(store, pid, price);
        return 0;
    } else if (!strcmp("PROMO", cmnd)) {
        int n, p;
        char a[16], b[16];
        scanf("%15s%d%15s%d", a, &n, b, &p);
        promoCmnd(store, a, n, b, p);
        return 0;
    } else if (!strcmp("CART", cmnd)) {
        char cid[16];
        scanf("%15s", cid);
        cartCmnd(store, cid);
        return 0;
    } else if (!strcmp("ADD", cmnd)) {
        char pid[16];
        int qty;
        char cid[16];
        scanf("%15s%15s%d",cid, pid, &qty);
        addCmnd(store, cid, pid, qty);
        return 0;
    } else if (!strcmp("CHECKOUT", cmnd)) {
        char cid[16];
        scanf("%15s",cid);
        checkoutCmnd(store, cid);
        return 0;
    } else if (!strcmp("QUERY", cmnd)) {
        char pid[16];
        scanf("%15s",pid);
        queryCmnd(store, pid);
        return 0;
    } else if (!strcmp("REPORT", cmnd)) {
        reportCmnd(store);
        return 0;
    } else if (!strcmp("SAVE", cmnd)) {
        char fileName[256];
        scanf("%s", fileName);
        saveCmnd(store, fileName);
        return 0;        
    } else if (!strcmp("LOAD", cmnd)) {
        char fileName[256];
        scanf("%s", fileName);
        loadCmnd(store, fileName);
        return 0;
    } else {
        // ERROR
        return 1;
    }
 }

int main() {
    Store store = {.products = NULL, .carts = NULL, .nextBatchId = 1};
    char buf[16];
    while(1) {
        // read command
        if (scanf("%15s", buf) == 1) {
            // exit condition
            if (!strcmp("QUIT", buf)) {
                quitCmnd(&store);
                return 0;
            }
            handleCommand(&store, buf);
        } else {
            exit(1);   // error condition
        }
    }
}