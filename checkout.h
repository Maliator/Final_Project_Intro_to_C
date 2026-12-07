// checkout.h - The CHECKOUT command.

#ifndef CHECKOUT_H
#define CHECKOUT_H

#include "store.h"

// Validates the cart, prints the receipt, takes stock (FIFO) and updates the
// totals. An existing cart is closed whether checkout succeeds or fails.
// Returns 0 on success, 1 on error.
int cmndCheckout(Store* s, char* cid);

#endif