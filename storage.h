// storage.h

#ifndef STORAGE_H
#define STORAGE_H

#include "store.h"

/*
Imports a stock file and creates products as 
needed. New products have no price yet.
*/
int importCmnd(Store* s, char* fileName);

/*
Saves the system data to the given file. 
Carts are not saved.
*/
int saveCmnd(Store* s, char* fileName);

/*
Replaces the current data with the data in 
the file. On success, all carts are closed.
*/
int loadCmnd(Store* s, char* fileName);

#endif