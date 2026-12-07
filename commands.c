// commands.c - Implementation of the commands declared in commands.h.

#include "commands.h"
#include "store.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int cmndPrice(Store* s, char* pid, int price) {
    Product* product = storeFindProduct(s, pid);
    if (product == NULL) {
        printf("ERR NO_PRODUCT\n");
        return 1;
    }

    product->price = price;
    printf("OK PRICE %s %d\n", pid, price);
    return 0;
}

int cmndPromo(Store* s, char* a, int n, char* b, int p) {
    s->hasPromo = 1;
    
    strcpy(s->promoA, a);
    strcpy(s->promoB, b);
    s->promoN = n;
    s->promoP = p;

    printf("OK PROMO\n");
    return 0;
}

int cmndCart(Store* s, char* cid) {
    Cart* cart = calloc(1, sizeof(Cart));
    if (cart == NULL) return 1;

    // front insert cart
    cart->next = s->carts;
    s->carts = cart;
    strcpy(cart->cid, cid);

    printf("OK CART %s\n", cid);
    return 0;
}

int cmndAdd(Store* s, char* cid, char* pid, int qty) {
    Cart* cart = storeFindCart(s, cid);
    if (cart == NULL) {
        printf("ERR NO_CART\n");
        return 1;
    }
    if (storeFindProduct(s, pid) == NULL) {
        printf("ERR NO_PRODUCT\n");
        return 1;
    }

    // find the item or its position in the linked list
    CartItem *prev = NULL, *cur = cart->items;
    while (cur != NULL && strcmp(cur->pid, pid) < 0) {
        prev = cur;
        cur = cur->next;
    }

    CartItem* item = cur;
    if (cur != NULL && !strcmp(cur->pid, pid)) {
        cur->qty += qty;    // item already in cart
    } else {
        // create new item
        item = calloc(1, sizeof(CartItem));
        if (item == NULL) return 1;  

        strcpy(item->pid, pid);
        item->qty = qty;
        
        // add to linked list
        item->next = cur;
        if (prev == NULL) cart->items = item;
        else prev->next = item;
    }

    printf("OK ADD %s %s %d\n", cid, pid, item->qty);
    return 0;
}

int cmndQuery(Store* s, char* pid) {
    Product* product = storeFindProduct(s, pid);
    if (product == NULL) {
        printf("ERR NO_PRODUCT\n");
        return 1;
    }

    // find price
    char price[16];
    if (product->price == -1) {
        sprintf(price, "none");
    } else {
        sprintf(price, "%d", product->price);
    }

    // print first line
    printf("QUERY %s %s price=%s stock=%d\n", product->pid, product->name, price, productStock(product));

    // print each batch
    Batch* cur = product->head;
    while (cur != NULL) {
        printf("  #%d qty=%d cost=%d\n", cur->id, cur->qty, cur->unitCost);
        cur = cur->next;
    }

    return 0;
}

int cmndReport(Store* s) {
    printf("REPORT\n");
    // print each product line
    for (Product* cur = s->products; cur != NULL; cur = cur->next) {
        int stock = productStock(cur);
        int value = productValue(cur);
        if (stock != 0) {
            printf("  %s stock=%d value=%d\n", cur->pid, stock, value);
        }
    }

    // print totals
    printf("REVENUE %d\n", s->revenue);
    printf("COGS %d\n", s->cogs);
    printf("GIFTCOST %d\n", s->giftCost);
    printf("PROFIT %d\n", s->revenue - s->cogs - s->giftCost);

    return 0;
}

int cmndQuit(Store* s) {
    storeClear(s);
    printf("BYE\n");
    return 0;
}