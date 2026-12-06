// store.c

#include "store.h"
#include "storage.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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

// Find a product by product ID
Product* storeFindProduct(Store* s, char* pid) {
    for(Product* cur = s->products; cur != NULL; cur = cur->next) {
        if (!strcmp(pid, cur->pid)) {
            return cur;
        }
    }
    return NULL;
}

// Finds or creates a product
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

// 
Batch* storeAddBatch(Store* s, Product* product, int qty, int unitCost) {
    Batch* batch = calloc(1, sizeof(Batch));
    if (batch == NULL) return NULL;
    batch->id = s->nextBatchId;
    s->nextBatchId++;
    batch->qty = qty;
    batch->unitCost = unitCost;
 
    if (product->tail == NULL) product->head = batch;   // If no batches exist yet
    else (product->tail->next = batch);
    product->tail = batch;

    return batch;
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
}

//-----------------------------------------COMMANDS-----------------------------------------//

/*
Sets or updates the selling price of a 
product.
*/
int priceCmnd(Store* s, char* pid, int price) {
    Product* product = storeFindProduct(s, pid);
    if (product == NULL) {
        printf("ERR NO_PRODUCT\n");
        return 1;
    }

    product->price = price;
    printf("OK PRICE %s %d\n", pid, price);
    return 0;
}

/*
Sets the promotion: when the quantity of A 
is at least N, B is sold at P% of its price. A 
new promotion replaces the old one.
*/
int promoCmnd(Store* s, char* a, int n, char* b, int p) {
    printf("OK PROMO\n");
    return 0;
}

/*
Creates an empty cart.
*/
int cartCmnd(Store* s, char* cid) {
    printf("OK CART %s\n", cid);
    return 0;
}

/*
Adds a product to the cart, adding up 
quantities. Does not check price or stock 
and does not reserve stock.
*/
int addCmnd(Store* s, char* cid, char* pid, int qty) {
    printf("OK ADD %s %s %d\n", cid, pid, qty);
    return 0;
}

/*
Checks out as described in Section 3. An 
existing cart is closed whether checkout 
succeeds or fails.
*/
int checkoutCmnd(Store* s, char* cid) {
    // Print a receipt; see Section 4.
    return 0;
}

/*
Shows the price, stock and batches of a 
product.
*/
int queryCmnd(Store* s, char* pid) {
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

    Batch* cur = product->head;
    while (cur != NULL) {
        printf("  #%d qty=%d cost=%d\n", cur->id, cur->qty, cur->unitCost);
        cur = cur->next;
    }

    return 0;
}

/*
Shows the stock value and the accumulated 
profit and loss.
*/
int reportCmnd(Store* s) {
    // Print stock and profit report; see Section 4.
    printf("REPORT\n");
    for (Product* cur = s->products; cur != NULL; cur = cur->next) {
        int stock = productStock(cur);
        int value = productValue(cur);
        if (stock != 0) {
            printf("  %s stock=%d value=%d\n", cur->pid, stock, value);
        }
    }
    printf("REVENUE %d\n", s->revenue);
    printf("COGS %d\n", s->cogs);
    printf("GIFTCOST %d\n", s->giftCost);
    printf("PROFIT %d\n", s->revenue - s->cogs - s->giftCost);
    return 0;
}

/*
Frees all dynamic memory and ends the 
program; main must return 0.
*/
int quitCmnd(Store* s) {
    storeClear(s);
    printf("BYE\n");
    return 0;
}