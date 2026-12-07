// store.c - Implementation of the data model declared in store.h.

#include "store.h"
#include "storage.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

Product* storeFindProduct(Store* s, char* pid) {
    for(Product* cur = s->products; cur != NULL; cur = cur->next) {
        if (!strcmp(pid, cur->pid)) {
            return cur;
        }
    }
    return NULL;
}

Product* storeGetProduct(Store* s, char* pid, char* name) {
    // find product
    Product* product = storeFindProduct(s, pid);
    if (product != NULL) return product;

    // else create product
    product = calloc(1, sizeof(Product));
    if (product == NULL) return NULL;

    // initialize
    strcpy(product->pid, pid);
    strcpy(product->name, name);
    product->price = -1;

    // find correct location using strcmp
    Product* prev = NULL, *cur = s->products;
    while(cur != NULL && strcmp(cur->pid, pid) < 0) {
        prev = cur;
        cur = cur->next;
    }

    // insert into linked list
    product->next = cur;
    if (prev == NULL) s->products = product;    // If no products exist yet
    else prev->next = product;

    return product;    
}

Batch* stoerAddBatch(Store* s, Product* product, int id, int qty, int unitCost) {
    // create batch
    Batch* batch = calloc(1, sizeof(Batch));
    if (batch == NULL) return NULL;

    // initialize batch
    batch->id = id;
    batch->qty = qty;
    batch->unitCost = unitCost;
    
    // insert into linked list
    if (product->tail == NULL) product->head = batch;   // If no batches exist yet
    else (product->tail->next = batch);
    product->tail = batch;

    return batch;
}

Batch* storeAppendBatch(Store* s, Product* product, int qty, int unitCost) {
    return stoerAddBatch(s, product, s->nextBatchId++, qty, unitCost);
}

Cart* storeFindCart(Store* s, char* cid) {
    for(Cart* cur = s->carts; cur != NULL; cur = cur->next) {
        if (!strcmp(cid, cur->cid)) {
            return cur;
        }
    }
    return NULL;
}

void storeRemoveCart(Store* s, Cart* cart) {
    // find previous cart
    Cart* prev = NULL, *cur = s->carts;
    while (cur != cart) {
        prev = cur;
        cur = cur->next;
    }
    if (prev == NULL) s->carts = cart->next;     // if cart was the first one
    else prev->next = cart->next;

    // Free storage
    CartItem* curItem = cart->items;
    while(curItem != NULL) {
        CartItem* next = curItem->next;
        free(curItem);
        curItem = next;
    }
    free(cart);
}

void storeClear(Store* s) {
    // free all products
    Product* nextProduct = NULL;
    for(Product* curProduct = s->products; curProduct != NULL; curProduct = nextProduct) {
        // free all batches of each product
        Batch* nextBatch = NULL;
        for(Batch* curBatch = curProduct->head; curBatch != NULL; curBatch = nextBatch) {
            nextBatch = curBatch->next;
            free(curBatch);
        }
        nextProduct = curProduct->next;
        free(curProduct);
    }

    // free all carts
    Cart* nextCart = NULL;
    for(Cart* curCart = s->carts; curCart != NULL; curCart = nextCart) {
        // free all items of each cart
        CartItem* nextItem = NULL;
        for(CartItem* curItem = curCart->items; curItem != NULL; curItem = nextItem) {
            nextItem = curItem->next;
            free(curItem);
        }
        nextCart = curCart->next;
        free(curCart);
    }

    // leave valid empty store behind
    memset(s, 0, sizeof(*s));
    s->nextBatchId = 1;
}

int productStock(Product* product) {
    int stock = 0;
    Batch* cur = product->head;
    while (cur != NULL) {
        stock += cur->qty;
        cur = cur->next;
    }
    return stock;
}

int productValue(Product* product) {
    int value = 0;
    Batch* cur = product->head;
    while (cur != NULL) {
        value += cur->qty * cur->unitCost;
        cur = cur->next;
    }
    return value;
}

int productTakeStock(Product* product, int qty) {
    int cost = 0;

    while (qty > 0 && product->head != NULL) {
        Batch* batch = product->head;
        int take;

        // amount to be taken from this batch
        if (qty < batch->qty) {
            take = qty;
        } else {
            take = batch->qty;
        }

        // remove that amount
        cost += take * batch->unitCost;
        batch->qty -= take;
        qty -= take;

        // free batch if empty
        if (batch->qty == 0) {
            product->head = batch->next;
            if (product->head == NULL) product->tail = NULL;   // if queue is empty
            free(batch);
        }
    }

    return cost;
}

CartItem* cartFindItem(Cart* cart, char* pid) {
    for (CartItem* cur = cart->items; cur != NULL; cur = cur->next) {
        if (!strcmp(cur->pid, pid)) {
            return cur;
        }
    }
    return NULL;
}