# Final Project Report: Store Inventory and Multi-Batch Pricing System

## 0. Basic Information

| Item | Content |
| --- | --- |
| Name | Lukas Timothy Graves |
| Student ID | 315591812 |
| GitHub repo URL | <https://github.com/Maliator/Final_Project_Intro_to_C> |
| Development environment | Windows, VSCode, gcc version 16.1.0 |
| Did you use AI? | Yes |

## 1. Program Structure

| File | Job | Main functions / contents |
| --- | --- | --- |
| `main.c` | Reads commands from stdin and dispatches them | `main()` (read loop, QUIT), `handleCommand()` (command name, calls functions) |
| `store.h` | Declares the data model and its list operations | Structs: `Batch`, `Product`, `CartItem`, `Cart`, `Store`. Prototypes of all `store`, `product` and `cart` functions |
| `store.c` | Implements the linked lists and their safe operations | `storeGetProduct()` (sorted insert), `storeAppendBatch()`, `productAddBatch()`, `productTakeStock()` (FIFO, frees empty batches), `storeRemoveCart()`, `storeClear()` |
| `commands.h` | Declares the simple commands | `cmndPrice()`, `cmndPromo()`, `cmndCart()`, `cmndAdd()`, `cmndQuery()`, `cmndReport()`, `cmndQuit()` |
| `commands.c` | Implements commands | Same functions; `cmndAdd()` checks cart before product and keeps items sorted |
| `checkout.h` | Declares the checkout command | `cmndCheckout()` |
| `checkout.c` | Implements checkout: checks, pricing, FIFO, gifts | `cmndCheckout()`, static helpers `validateCart()`, `promoPercent()`, `sellItems()`, `chooseGift()`, `giveGifts()` |
| `storage.h` | Declares the file commands | `cmndImport()`, `cmndSave()`, `cmndLoad()` |
| `storage.c` | Reads and writes the stock and save files | The three functions; `readNextLine()`, strstr finding ###, @@@, &&& |

`main()` reads commands from stdin: `scanf("%15s")` reads the command word. If it is `"QUIT"` (compared with `strcmp()`), main calls `cmndQuit()`, which frees all memory and prints `"BYE"`, and then returns 0. Otherwise `handleCommand()` compares the word with each command name, reads that command's arguments with `scanf()` and calls the matching function, passing the single `Store` variable and required parameters.

## 2. Data Structures
#### Structs:
```c

typedef struct Batch {
   int id;                   // global batch ID
   int qty;                  // quantity still left in this batch
   int unitCost;
   struct Batch *next;       // batches are stored in a linked list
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
   struct Cart *next;        // carts are stored in a linked list
} Cart;

typedef struct Store {        // all data can be accessed through single variable
   Product *products;        // head of product linked list
   Cart *carts;              // head of cart linked list
   int hasPromo;
   char promoA[16], promoB[16];
   int promoN, promoP;
   int nextBatchId;           // starts at 1
   int revenue, cogs, giftCost;
} Store;
```

All data can be accessed through a single `Store` variable. It saves pointers to the heads of linked lists for products and carts, which in turn store pointers to linked lists for batches and items respectively. 

#### Diagram:

<img src="./Q2_Diagram.jpeg" alt="Data structure diagram" height="550">

#### Explanation:

Batches are kept in FIFO order by using a linked list with head and tail pointers. New batches are appended to the tail and batches are used from the head. This ensures FIFO order is always maintained.

Batches are freed either when their remaining quantity becomes zero, or when `storeClear()` is called through the QUIT or LOAD commands. At QUIT the linked list for products is traversed and all batches for each product are freed before freeing the products themselves. The same is done for all carts and their corresponding cart items.

## 3. Key Logic

### 3.1 IMPORT

`cmndImport()` reads a line from the file using `fgets()`, `strstr()` is used to find pointers to the locations of ID, name, quantity and unit cost in the buffer, by using the markers ###, @@@ and &&&. `atoi()` can convert the ascii numbers to integers. By calculating the length of the ID and name using the pointer addresses, `strncpy()` can be used to store names with spaces.

In `storeAppendBatch()`, batch IDs are assigned the value stored in the `store.nextBatchId` variable, which is then incremented. `storeGetProduct()` walks the entire linked list to check if the product already exists, if it does its values are used instead of creating a new product.

### 3.2 CHECKOUT

`cmndCheckout()` first looks the cart up. If it is missing, it prints `"ERR NO_CART"` and returns. Then `validateCart()` goes through the items in product ID order (sorted by `cmndAdd()`) and checks price and stock. On the first error it prints it, and `cmndCheckout()` closes the cart with `storeRemoveCart()`. That is why a failed checkout changes no stock or totals: `sellItems()`, the gifts and the totals update only run after validation has passed.

`productTakeStock()` takes the needed quantity from the head batch (oldest) and adds taken * unitCost to the cost. It frees the batch when it hits 0, and continues with the next batch if more is needed. The price is calculated with `(price*qty*P+50)/100`, where P is the percentage calculated by `promoPercent()`.

`chooseGift()` loops over the product list, comparing them by lowest potential profit (price − unit cost of its oldest batch). The list is sorted by ID, so that the first product (with the smallest ID) wins in case of a tie. `giveGifts()` calls `chooseGift()` for every 1000 of the total price.

### 3.3 SAVE and LOAD

`cmndLoad()` calls `readNextLine()` which uses `fgets()` to store each line and strip the newline character. Then `sscanf()` is used to parse the information. Since name is on its own line `readNextLine()` can be used directly to store the name including whitespaces. 

Lists are given in FIFO order and inserted at the end to preserve said order. Batch IDs are passed to `productAddBatch()`, which sets the value directly instead of using the `nextBatchId` variable. 

### 3.4 Error Handling

Errors are not centrally handled but are printed and handled directly in each function.

`cmndAdd()` first checks if the cart exists by comparing the given cid to all known cart cids. If none match `"ERR NO_CART"` is printed and the function is ended, so `"ERR NO_PRODUCT"` is never reached. After this check the same is done for the pid. Only if the correct cart and product are found will the product be added to the cart. 

`cmndLoad()` first checks to see if the file can be opened and ends the function with the error message before changing any of the current data.

- `"ERR NO_PRODUCT"`: `cmndAdd()`, `cmndQuery()`, `cmndPrice()`
- `"ERR NO_CART"`: `cmndCheckout()`, `cmndAdd()`
- `"ERR NO_PRICE"`: `validateCart()` (in `cmndCheckout()`)
- `"ERR INSUFFICIENT"`: `validateCart()` (in `cmndCheckout()`)
- `"ERR FILE_OPEN"`: `cmndImport()`, `cmndSave()`, `cmndLoad()`

## 4. Testing

```text
Program: C:\Users\grave\My Files\Uni\7. Semester (Taiwan)\Introduction to Computers and Programming\Final Project\inventory.exe
Tests:   C:\Users\grave\My Files\Uni\7. Semester (Taiwan)\Introduction to Computers and Programming\Final Project\tests

PASS P01
PASS P02
PASS P03
PASS P04
PASS P05
PASS P06
PASS P07
PASS P08
PASS P09
PASS P10

Result: 10 of 10 tests passed.
```

Known issues: `calloc()` failure and invalid input are not handled, because the assignment guarantees valid input and valid save files.

## 5. Problems and Fixes

### Problem 1: `cmndQuery()` and `cmndReport()` crash

- **Problem:** `cmndQuery()` and `cmndReport()` crash when running test P02 (segfault)
- **Cause:** by using `malloc()` when creating new batches, the `next` nodes weren't initialized with NULL and allowed the loops to continue with random memory instead of ending:
```c

Batch* cur = product->head;
while (cur != NULL) {
   ...
   cur = cur->next;
}
```
- **Fix:** replace malloc with calloc to zero initialize all fields including `next` in `storeGetProduct()` and `productAddBatch()` in `store.c`

### Problem 2: Closing Closed Cart

- **Problem:** P09 crash caused by double free
- **Cause:** `validateCart()` closed the cart in case of an error and then `cmndCheckout()` attempted to close said cart again.
- **Fix:** Now only `cmndCheckout()` (`checkout.c`) closes the cart

### Problem 3: Shadowed Variable

- **Problem:** `item` was `NULL` and was dereferenced by `printf()`
- **Cause:** An inner `CartItem* item` in `cmndAdd()` shadowed an outer item causing its zero-initialized value to be used in place of the outer variable's.
- **Fix:** Remove inner definition in `cmndAdd()` in `commands.c`

### Problem 4: Incorrect batch IDs

- **Problem:** Incorrect batch IDs after calling `cmndLoad()`
- **Cause:** `storeAppendBatch()` was incrementing the batch ID from nextBatchId, instead of the actual batch ID given. 
- **Fix:** Implemented a new function in `store.c` `productAddBatch()` which has the same function as `storeAppendBatch()` but it takes the batch ID as a parameter.

## 6. AI Usage

I used Claude (Anthropic) during this project. The majority of the code was written by myself. I regularly gave my code to Claude to check for bugs and then adapted my code based on its feedback. The data structure was recommended by Claude and some functions (the checkout helpers in `checkout.c`) were adopted and adjusted by myself.

| Item | Content |
| --- | --- |
| AI tools used | Claude |
| Overall amount | Most code written by me. AI-written first versions for helpers, which I adapted. Otherwise explanations, code review and debugging. |

| # | What you used it for | What you adopted, changed or rejected | How you verified it |
| --- | --- | --- | --- |
| 1 | Advice on the program structure | Adopted the split into five files (`main`, `store`, `commands`, `checkout`, `storage`) | Build with `make`, checker |
| 2 | Debugging `cmndLoad()`. It found that batch IDs were wrong, that names were read with `%s` instead of a whole line (so they stopped at spaces), that the old store was never cleared before loading, and that `s->hasPromo` was not set. | Adopted the fixes, renamed the functions and kept my own `readNextLine()` | Checker P01, P07, P08 |
| 3 | First versions of the checkout helpers | Adopted the logic, renamed functions, split checkout into `validateCart()`, `sellItems()` and `giveGifts()` | Checker P03, P04, P10 |
| 4 | Gift selection (`chooseGift()`, `giveGifts()`) | Same algorithm, but I wrote my own version | Checker P06 |
| 5 | Code review of the other files, including a run with AddressSanitizer and edge-case tests | I fixed the bugs it found (e.g. the shadowed variable in `cmndAdd()`) | Re-ran the checker, compiled with `-Wall -Wextra -Wshadow` |
| 6 | Review of this report | Fixed inconsistencies and wording | Compared the text against my code |

I verified AI suggestions by running the public tests, and by making sure I understood every change before adopting it. Final fresh-clone build was done on Windows.