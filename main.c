// main.c - Reads commands from standard input and dispatches them.

#include "store.h"
#include "storage.h"
#include "checkout.h"
#include "commands.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int handleCommand(Store* store, char* cmnd) {
    if(!strcmp("IMPORT", cmnd)) {
        char fileName[256];
        scanf("%255s", fileName);
        cmndImport(store, fileName);
        return 0;
    } else if (!strcmp("PRICE", cmnd)) {
        char pid[16];
        int price;
        scanf("%15s%d", pid, &price);
        cmndPrice(store, pid, price);
        return 0;
    } else if (!strcmp("PROMO", cmnd)) {
        int n, p;
        char a[16], b[16];
        scanf("%15s%d%15s%d", a, &n, b, &p);
        cmndPromo(store, a, n, b, p);
        return 0;
    } else if (!strcmp("CART", cmnd)) {
        char cid[16];
        scanf("%15s", cid);
        cmndCart(store, cid);
        return 0;
    } else if (!strcmp("ADD", cmnd)) {
        char pid[16];
        int qty;
        char cid[16];
        scanf("%15s%15s%d",cid, pid, &qty);
        cmndAdd(store, cid, pid, qty);
        return 0;
    } else if (!strcmp("CHECKOUT", cmnd)) {
        char cid[16];
        scanf("%15s",cid);
        cmndCheckout(store, cid);
        return 0;
    } else if (!strcmp("QUERY", cmnd)) {
        char pid[16];
        scanf("%15s",pid);
        cmndQuery(store, pid);
        return 0;
    } else if (!strcmp("REPORT", cmnd)) {
        cmndReport(store);
        return 0;
    } else if (!strcmp("SAVE", cmnd)) {
        char fileName[256];
        scanf("%255s", fileName);
        cmndSave(store, fileName);
        return 0;        
    } else if (!strcmp("LOAD", cmnd)) {
        char fileName[256];
        scanf("%255s", fileName);
        cmndLoad(store, fileName);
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
                cmndQuit(&store);
                return 0;
            }
            handleCommand(&store, buf);
        } else {
            exit(1);   // error condition
        }
    }
}