// commands.h - Handlers for the commands that do not involve files or checkout.

#ifndef COMMANDS_H
#define COMMANDS_H

#include "store.h"

//Sets or updates the selling price of a product.
int cmndPrice(Store* s, char* pid, int price);

// Sets the promotion: when the quantity of A is at least N, B is sold at P% of its price.
// A new promotion replaces the old one.
int cmndPromo(Store* s, char* a, int n, char* b, int p);

// Creates an empty cart.
int cmndCart(Store* s, char* cid);

// Adds a product to the cart, adding up quantities. 
// Does not check price or stock and does not reserve stock.
int cmndAdd(Store* s, char* cid, char* pid, int qty);

// Shows the price, stock and batches of a product.
int cmndQuery(Store* s, char* pid);

// Shows the stock value and the accumulated profit and loss.
int cmndReport(Store* s);

// Frees all dynamic memory and ends the program; main must return 0.
int cmndQuit(Store* s);

#endif