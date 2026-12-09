// checkout.c - Checkout validation, pricing and receipt output.

#include "checkout.h"
#include "store.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

// Returns the percentage of the original price charged for this item:
// the promotion's P if it applies, otherwise 100.
static int promoPercent(Store* s, Cart* cart, CartItem* item) {
    // if no promo or promo doesn't apply
    if (!s->hasPromo || strcmp(item->pid, s->promoB) != 0) return 100;

    // if there are more than N products of product A
    CartItem* a = cartFindItem(cart, s->promoA);
    if (a != NULL && a->qty >= s->promoN) return s->promoP;

    // else
    return 100;
}

// Prints the first error in product ID order, if any.
// Returns 0 if the cart can be checked out, otherwise 1.
static int validateCart(Store* s, Cart* cart) {
    for(CartItem* curItem = cart->items; curItem != NULL; curItem = curItem->next) {
        // If product has no price
        Product* curProduct = storeFindProduct(s, curItem->pid);
        if (curProduct->price == -1) {
            printf("ERR NO_PRICE\n");
            return 1;
        }
        // If there is insufficient stock
        if(productStock(curProduct) < curItem->qty) {
            printf("ERR INSUFFICIENT %s\n", curItem->pid);
            return 1;
        }
    }
    return 0;
}

// Prints the item lines, takes the stock and sets total and cost.
static int sellItems(Store* s, Cart* cart, int* total, int* cost) {
    *total = 0;
    *cost = 0;

    for(CartItem* curItem = cart->items; curItem != NULL; curItem = curItem->next) {
        Product* product = storeFindProduct(s, curItem->pid);
        int percent = promoPercent(s, cart, curItem);
        int subtotal = (product->price * curItem->qty * percent + 50) / 100;   // rounding

        // print receipt line depending on promo
        if (percent == 100) {
            printf("  %s x%d @%d = %d\n", curItem->pid, curItem->qty, product->price, subtotal);
        } else {
            printf("  %s x%d @%d *%d%% = %d\n", curItem->pid, curItem->qty, product->price, percent, subtotal);
        }

        // update stock
        *cost += productTakeStock(product, curItem->qty);
        *total += subtotal;
    }

    return 0;
}

// Returns the product to give as the next gift: the smallest "price − unit cost of its oldest batch"
// Returns NULL if none qualifies.
static Product* chooseGift(Store* s) {
    Product* best = NULL;
    int lowestProfit = INT_MAX;
    for(Product* cur = s->products; cur != NULL; cur = cur->next) {
        if (cur->price != -1 && productStock(cur) != 0) {
            int profit = cur->price - cur->head->unitCost;
            if (profit < lowestProfit) {
                best = cur;
                lowestProfit = profit;
            }
        }
    }
    return best;
}

// Prints the gift lines and returns the cost of the gifts.
static int giveGifts(Store* s, int total) {
    int giftsOwed = total/1000;
    int totalCost = 0;

    int giftCount = 0;
    while(giftCount < giftsOwed) {
        Product* gift = chooseGift(s);
        if (gift == NULL) break;
        int unitCost = productTakeStock(gift, 1);
        printf("GIFT %s @%d\n", gift->pid, unitCost);
        totalCost += unitCost; 
        giftCount++;
    }

    if (giftCount == 0) printf("GIFT none\n");
    if (giftCount < giftsOwed) printf("GIFT_SHORT %d\n", giftsOwed - giftCount);
    return totalCost;
}

int cmndCheckout(Store* s, char* cid) {
    Cart* cart = storeFindCart(s, cid);
    if (cart == NULL) {
        printf("ERR NO_CART\n");
        return 1;
    }

    if (validateCart(s, cart)) {
        storeRemoveCart(s, cart);
        return 1;
    }

    // Calculate price and take stock
    int total, cost;
    printf("RECEIPT %s\n", cid);
    sellItems(s, cart, &total, &cost);
    printf("TOTAL %d\n", total);
    printf("COST %d\n", cost);
    int giftCost = giveGifts(s, total);
    printf("PROFIT %d\n", total - cost - giftCost);

    s->revenue += total;
    s->cogs += cost;
    s->giftCost += giftCost;
    storeRemoveCart(s, cart);

    return 0;
}