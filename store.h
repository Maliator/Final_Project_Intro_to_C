// store.h - Core data model of the store (products, FIFO batches, carts,
// totals) and the operations on these linked lists.

#ifndef STORE_H
#define STORE_H

typedef struct Batch {
    int id;                    // global batch ID
    int qty;                   // quantity still left in this batch
    int unitCost;
    struct Batch *next;
} Batch;

typedef struct Product {
    char pid[16];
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

// Returns the product with this ID, or NULL if it does not exist.
Product* storeFindProduct(Store* s, char* pid);

// Returns the product with this ID. If it does not exist, creates it without
// a price and inserts it in ID order. Returns NULL if allocation fails.
Product* storeGetProduct(Store* s, char* pid, char* name);

// Appends a batch with explicit batch ID to the product's queue.
// Returns NULL if allocation fails.
Batch* stoerAddBatch(Store* s, Product* product, int id, int qty, int unitCost);

// Appends a batch with the next global batch ID to the product's queue.
// Returns NULL if allocation fails.
Batch* storeAppendBatch(Store* s, Product* product, int qty, int unitCost);

// Returns the open cart with this ID, or NULL if there is none.
Cart* storeFindCart(Store* s, char* cid);

// Unlinks an open cart from the store and frees it and its items.
void storeRemoveCart(Store* s, Cart* cart);

// Frees all products, batches and carts.
void storeClear(Store* s);

// Returns the total quantity left across all batches of a product.
int productStock(Product* product);

// Returns the stock value: sum of qty * unitCost over all batches.
int productValue(Product* product);

// Takes qty units from the oldest batches first and frees emptied batches.
// The caller must check that there is enough stock.
// Returns the total cost of the units taken.
int productTakeStock(Product* product, int qty);

// Returns the cart's entry for this product, or NULL if it is not in the cart.
CartItem* cartFindItem(Cart* cart, char* pid);

#endif