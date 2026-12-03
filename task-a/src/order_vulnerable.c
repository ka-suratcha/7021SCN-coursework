/*
 * order_vulnerable.c
 * Task A (7021SCN): a small shop order program with a deliberate flaw.
 *
 * The customer types how many basket lines they have, then one quantity
 * per line. The program prints the discount and the total price.
 *
 * WARNING: this file is unsafe on purpose. It is for teaching only.
 * The flaw is marked "DELIBERATE FLAW" below. See order_fixed.c for the fix.
 */
#include <stdio.h>

/* The shop sells 9 products, so a basket has at most 9 lines. */
#define MAX_ITEMS 9

/* Price of each product in pence. Line 1 uses PRICE[0], and so on. */
static const int PRICE[MAX_ITEMS] = {250, 120, 499, 89, 1000, 75, 310, 640, 199};

/*
 * One order kept in memory.
 * C keeps struct fields in the order we write them.
 * So discount_percent sits straight after the last quantity in memory.
 * The customer must never be able to set discount_percent.
 */
struct order {
    int quantity[MAX_ITEMS];
    int discount_percent;
};

int main(void)
{
    struct order basket;
    int count = 0;
    long total = 0;

    /* Only the shop sets the discount. Normal customers get 0%. */
    basket.discount_percent = 0;

    printf("How many basket lines (1-%d)? ", MAX_ITEMS);
    scanf("%d", &count);

    printf("Enter the quantity for each line: ");
    /*
     * DELIBERATE FLAW (CWE-787 out-of-bounds write, CWE-129).
     * The loop trusts "count" from the user. It never checks count <= 9.
     * With count = 10, the 10th value is written to quantity[9].
     * quantity[9] does not exist, so the value lands in discount_percent.
     * With a much larger count, writes go past the struct and the stack.
     */
    for (int i = 0; i < count; i++) {
        scanf("%d", &basket.quantity[i]);
    }

    /*
     * Add up the basket.
     * The loop stops at MAX_ITEMS, so the price lookup itself stays in bounds.
     * The damage was already done above, when the input was stored.
     */
    for (int i = 0; i < count && i < MAX_ITEMS; i++) {
        total += (long)basket.quantity[i] * PRICE[i];
    }

    /* Apply the discount. A changed discount gives a cheaper order. */
    total = total * (100 - basket.discount_percent) / 100;

    printf("\nDiscount: %d%%\n", basket.discount_percent);
    printf("Total: GBP %ld.%02ld\n", total / 100, total % 100);
    return 0;
}
