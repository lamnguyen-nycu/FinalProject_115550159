#include <stdio.h>
#include <string.h>
#include "store.h"

int main(void)
{
    Store store;
    inside(&store);

    char command[16];
    char filename[129];
    char id[16];
    char cart_id[16];
    int quantity;
    int new_price;

    while (scanf("%15s", command) == 1) {
        if (strcmp(command, "QUIT") == 0) {
            printf("BYE\n");
            break;

        } else if (strcmp(command, "IMPORT") == 0) {
            scanf("%128s", filename);
            int count = import(&store, filename);

            if (count == -1) {
                printf("ERR FILE_OPEN\n");
            } else {
                printf("OK IMPORT %d\n", count);
            }

        } else if (strcmp(command, "PRICE") == 0) {
            scanf("%15s %d", id, &new_price);

            if (price(&store, id, new_price)) {
                printf("OK PRICE %s %d\n", id, new_price);
            } else {
                printf("ERR NO_PRODUCT\n");
            }

        } else if (strcmp(command, "PROMO") == 0) {
            char a[16], b[16];
            int n, p;

            scanf("%15s %d %15s %d", a, &n, b, &p);
            set_promo(&store, a, n, b, p);
            printf("OK PROMO\n");

        } else if (strcmp(command, "CART") == 0) {
            scanf("%15s", cart_id);

            if (create_cart(&store, cart_id) != NULL) {
                printf("OK CART %s\n", cart_id);
            }

        } else if (strcmp(command, "ADD") == 0) {
            scanf("%15s %15s %d", cart_id, id, &quantity);
            int result = add_cart(&store, cart_id, id, quantity);

            if (result == -1) {
                printf("ERR NO_CART\n");
            } else if (result == -2) {
                printf("ERR NO_PRODUCT\n");
            } else if (result > 0) {
                printf("OK ADD %s %s %d\n", cart_id, id, result);
            }

        } else if (strcmp(command, "CHECKOUT") == 0) {
            scanf("%15s", cart_id);
            checkout(&store, cart_id);

        } else if (strcmp(command, "QUERY") == 0) {
            scanf("%15s", id);
            query(&store, id);

        } else if (strcmp(command, "REPORT") == 0) {
            report(&store);

        } else if (strcmp(command, "SAVE") == 0) {
            scanf("%128s", filename);

            if (save_store(&store, filename)) {
                printf("OK SAVE\n");
            } else {
                printf("ERR FILE_OPEN\n");
            }

        } else if (strcmp(command, "LOAD") == 0) {
            scanf("%128s", filename);

            if (load_store(&store, filename)) {
                printf("OK LOAD\n");
            } else {
                printf("ERR FILE_OPEN\n");
            }
        }
    }

    while (store.carts != NULL) {
        close_cart(&store, store.carts);
    }
    free_products(&store);
    return 0;
}