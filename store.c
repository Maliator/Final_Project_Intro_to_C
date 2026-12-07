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

Cart* storeFindCart(Store* s, char* cid) {
    for(Cart* cur = s->carts; cur != NULL; cur = cur->next) {
        if (!strcmp(cid, cur->cid)) {
            return cur;
        }
    }
    return NULL;
}

CartItem* storeFindItem(Cart* cart, char* pid) {
    for (CartItem* cur = cart->items; cur != NULL; cur = cur->next)
        if (!strcmp(cur->pid, pid)) return cur;
    return NULL;
}

void closeCart(Store* s, Cart* cart) {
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

// takes stock from batches and frees empty batches
// returns the cost of the units taken
int takeStock(Product* product, int qty) {
    int cost = 0;
    while (qty > 0 && product->head != NULL) {
        Batch* batch = product->head;
        int take;
        if (qty < batch->qty) {
            take = qty;
        } else {
            take = batch->qty;
        }
        cost += take * batch->unitCost;
        batch->qty -= take;
        qty -= take;
        if (batch->qty == 0) {
            product->head = batch->next;
            if (product->head == NULL) product->tail = NULL;   // queue is now empty
            free(batch);
        }
    }
    return cost;
}

// Returns the percentage discount of the current item in the cart
int promoPercent(Store* s, Cart* cart, CartItem* item) {
    if (!s->hasPromo || strcmp(item->pid, s->promoB) != 0) return 100;
    CartItem* a = storeFindItem(cart, s->promoA);
    if (a != NULL && a->qty >= s->promoN) return s->promoP;
    return 100;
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
    s->hasPromo = 1;
    
    strcpy(s->promoA, a);
    strcpy(s->promoB, b);
    s->promoN = n;
    s->promoP = p;

    printf("OK PROMO\n");
    return 0;
}

/*
Creates an empty cart.
*/
int cartCmnd(Store* s, char* cid) {
    Cart* cart = calloc(1, sizeof(Cart));
    if (cart == NULL) {
        printf("ERR NO_CART\n");
        return 1;
    }

    cart->next = s->carts;
    s->carts = cart;
    strcpy(cart->cid, cid);

    printf("OK CART %s\n", cid);
    return 0;
}

/*
Adds a product to the cart, adding up 
quantities. Does not check price or stock 
and does not reserve stock.
*/
int addCmnd(Store* s, char* cid, char* pid, int qty) {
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
        item = calloc(1, sizeof(CartItem));
        if (item == NULL) return 1;  

        strcpy(item->pid, pid);
        item->qty = qty;
        item->next = cur;

        if (prev == NULL) cart->items = item;
        else prev->next = item;
    }

    printf("OK ADD %s %s %d\n", cid, pid, item->qty);
    return 0;
}

/*
Checks out as described in Section 3. An 
existing cart is closed whether checkout x
succeeds or fails.
*/
int checkoutCmnd(Store* s, char* cid) {
    Cart* cart = storeFindCart(s, cid);
    if (cart == NULL) {
        printf("ERR NO_CART\n");
        return 1;
    }

    // Validation
    for(CartItem* curItem = cart->items; curItem != NULL; curItem = curItem->next) {
        // If product has no price
        Product* curProduct = storeFindProduct(s, curItem->pid);
        if (curProduct->price == -1) {
            printf("ERR NO_PRICE\n");
            closeCart(s, cart);
            return 1;
        }
        // If there is insufficient stock
        if(productStock(curProduct) < curItem->qty) {
            printf("ERR INSUFFICIENT %s\n", curItem->pid);
            closeCart(s, cart);
            return 1;
        }
    }

    // Calculate price and take stock
    int total = 0, cost = 0;
    printf("RECEIPT %s\n", cid);
    for(CartItem* curItem = cart->items; curItem != NULL; curItem = curItem->next) {
        Product* product = storeFindProduct(s, curItem->pid);
        int percent = promoPercent(s, cart, curItem);
        int price = product->price, qty = curItem->qty;
        int subtotal = (price * qty * percent + 50) / 100;   // rounding
        if (percent == 100) {
            printf("  %s x%d @%d = %d\n", curItem->pid, curItem->qty, product->price, subtotal);
        } else {
            printf("  %s x%d @%d *%d%% = %d\n", curItem->pid, curItem->qty, product->price, percent, subtotal);
        }
        total += subtotal;
        cost += takeStock(product, curItem->qty);
    }
    printf("TOTAL %d\n", total);
    printf("COST %d\n", cost);
    printf("GIFT none\n");
    printf("PROFIT %d\n", total - cost);

    s->revenue += total;
    s->cogs += cost;
    closeCart(s, cart);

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