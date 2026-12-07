// store.h

#ifndef STORE_H
#define STORE_H

typedef struct Batch {
    int id;                    // global batch ID
    int qty;                   // quantity still left in this batch
    int unitCost;
    struct Batch *next;
} Batch;

typedef struct Product {
    char pid[16];              // IDs are text like "P001", not ints
    char name[32];
    int price;                 // -1 means "no price yet"
    Batch *head, *tail;        // FIFO queue: head = oldest batch
    struct Product *next;      // keep the list sorted by pid
} Product;

typedef struct CartItem {
    char pid[16];
    int qty;
    struct CartItem *next;     // keep sorted by pid (checkout order)
} CartItem;

typedef struct Cart {
    char cid[16];
    CartItem *items;
    struct Cart *next;
} Cart;

typedef struct Store {
    Product *products;
    Cart *carts;
    int hasPromo;
    char promoA[16], promoB[16];
    int promoN, promoP;
    int nextBatchId;           // starts at 1
    int revenue, cogs, giftCost;
} Store;

int productStock(Product* product);

int productValue(Product* product);

// Find a product by product ID
Product* storeFindProduct(Store* s, char* pid);

// Finds or creates a product
Product* storeGetProduct(Store* s, char* pid, char* name);

// 
Batch* storeAddBatch(Store* s, Product* product, int qty, int unitCost);

Cart* storeFindCart(Store* s, char* cid);

CartItem* storeFindItem(Cart* cart, char* pid);

void closeCart(Store* s, Cart* cart);

// takes stock from batches and frees empty batches
// returns the cost of the units taken
int takeStock(Product* product, int qty);

// Returns the percentage discount of the current item in the cart
int promoPercent(Store* s, Cart* cart, CartItem* item);

void storeClear(Store* s);

//-----------------------------------------COMMANDS-----------------------------------------//

/*
Sets or updates the selling price of a 
product.
*/
int priceCmnd(Store* s, char* pid, int price);

/*
Sets the promotion: when the quantity of A 
is at least N, B is sold at P% of its price. A 
new promotion replaces the old one.
*/
int promoCmnd(Store* s, char* a, int n, char* b, int p);

/*
Creates an empty cart.
*/
int cartCmnd(Store* s, char* cid);

/*
Adds a product to the cart, adding up 
quantities. Does not check price or stock 
and does not reserve stock.
*/
int addCmnd(Store* s, char* cid, char* pid, int qty);

/*
Checks out as described in Section 3. An 
existing cart is closed whether checkout 
succeeds or fails.
*/
int checkoutCmnd(Store* s, char* cid);

/*
Shows the price, stock and batches of a 
product.
*/
int queryCmnd(Store* s, char* pid);

/*
Shows the stock value and the accumulated 
profit and loss.
*/
int reportCmnd(Store* s);

/*
Frees all dynamic memory and ends the 
program; main must return 0.
*/
int quitCmnd(Store* s);

#endif