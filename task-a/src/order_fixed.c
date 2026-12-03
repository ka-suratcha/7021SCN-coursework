/*
 * order_fixed.c
 * Task A (7021SCN): the same shop order program, with the flaw fixed.
 *
 * Same input and output as order_vulnerable.c.
 * Every value from the user is checked before it is stored or used.
 * Fix comments start with "D-1", the ID of the flaw in the README.
 */
#include <stdio.h>
#include <stdlib.h>

/* The shop sells 9 products, so a basket has at most 9 lines. */
#define MAX_ITEMS 9

/* Largest quantity allowed on one line. It also stops "total" growing too big. */
#define MAX_QUANTITY 99

/* Largest discount the shop ever gives. Used for the check before billing. */
#define MAX_DISCOUNT 50

/*
 * Number of elements in an array, worked out by the compiler.
 * Loops use this, so the bound follows the real array size.
 * If someone changes the array size later, the check changes with it.
 */
#define ARRAY_LEN(a) (sizeof(a) / sizeof((a)[0]))

/* Price of each product in pence. Line 1 uses PRICE[0], and so on. */
static const int PRICE[MAX_ITEMS] = {250, 120, 499, 89, 1000, 75, 310, 640, 199};

/* One order kept in memory. Same layout as the vulnerable version. */
struct order {
    int quantity[MAX_ITEMS];
    int discount_percent;
};

/*
 * Read one whole number from the user and check its range.
 * scanf returns how many values it read. 1 means success.
 * Without this check, letters or end of input leave "value" unset.
 * Returns 1 if the number is valid, 0 if not.
 */
static int read_int_in_range(int *value, int min, int max)
{
    if (scanf("%d", value) != 1) {
        return 0;
    }
    return *value >= min && *value <= max;
}

/* Print an error and stop. No order is made after bad input (fail securely). */
static void reject(const char *message)
{
    /* Show any prompt text first, so the error appears after it. */
    fflush(stdout);
    fprintf(stderr, "Error: %s\n", message);
    exit(EXIT_FAILURE);
}

int main(void)
{
    struct order basket;
    int count = 0;
    long total = 0;

    /* Only the shop sets the discount. Normal customers get 0%. */
    basket.discount_percent = 0;

    printf("How many basket lines (1-%d)? ", MAX_ITEMS);
    /*
     * D-1: check "count" before it is used as a loop bound.
     * The allowed range is 1 to the real array size, so 10 or more is refused.
     * This is the main fix. The array can never be written past its end.
     */
    if (!read_int_in_range(&count, 1, (int)ARRAY_LEN(basket.quantity))) {
        reject("the number of lines must be a whole number from 1 to 9");
    }

    printf("Enter the quantity for each line: ");
    /*
     * D-1: the loop has two limits. "count" is already checked above.
     * "i < ARRAY_LEN(...)" is a second guard (defence in depth).
     * It keeps the write in bounds even if the first check is changed later.
     */
    for (size_t i = 0; i < (size_t)count && i < ARRAY_LEN(basket.quantity); i++) {
        if (!read_int_in_range(&basket.quantity[i], 0, MAX_QUANTITY)) {
            reject("each quantity must be a whole number from 0 to 99");
        }
    }

    /*
     * D-1: check the discount just before it is used ("validate before use").
     * It should still be 0. Any other value means memory was changed.
     * The program stops instead of selling at a wrong price.
     */
    if (basket.discount_percent < 0 || basket.discount_percent > MAX_DISCOUNT) {
        reject("the order data is not valid");
    }

    for (size_t i = 0; i < (size_t)count; i++) {
        total += (long)basket.quantity[i] * PRICE[i];
    }

    total = total * (100 - basket.discount_percent) / 100;

    printf("\nDiscount: %d%%\n", basket.discount_percent);
    printf("Total: GBP %ld.%02ld\n", total / 100, total % 100);
    return EXIT_SUCCESS;
}
