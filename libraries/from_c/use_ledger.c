/* A C program that uses the dynamic library `ledger` through the header that hklc
   writes. It is linked with `ledger.lib` on Windows (the import library beside
   `ledger.dll`) and with `-lledger` elsewhere. */

#include <stdio.h>
#include <string.h>
#include "ledger.h"

static const char *names[] = { "?", "food", "rent", "travel" };

/* Called by the library for every entry, with the pointer given to `ledger_each`. */
static void show_entry(Entry *entry, uint8_t *context) {
    int *seen = (int *)context;
    *seen += 1;
    printf("  %d. %-6s %6.2f\n", *seen, names[entry->category], entry->cents / 100.0);
}

static void add_line(Ledger *ledger, const char *line) {
    Status status = ledger_add_text(ledger, (uint8_t *)line, strlen(line));
    printf("add \"%s\": %s\n", line, status == Status_Ok ? "ok" : status == Status_NotACategory ? "not a category" : "not an amount");
}

int main(void) {
    Ledger *ledger = ledger_new();
    Entry rent = { 85000, Category_Rent };
    Entry entry;
    char small[8];
    char line[64];
    int seen = 0;

    ledger_add(ledger, &rent);
    add_line(ledger, "food 12.50");
    add_line(ledger, "travel 39.90");
    add_line(ledger, "games 20");
    add_line(ledger, "food lots");

    printf("%lld entries, food %lld cents, average %.2f\n", (long long)ledger_count(ledger), (long long)ledger_total(ledger, Category_Food), ledger_average(ledger));
    if (ledger_get(ledger, 1, &entry) == Status_Ok) {
        printf("entry 1: %lld cents of %s\n", (long long)entry.cents, names[entry.category]);
    }
    if (ledger_get(ledger, 7, &entry) == Status_NoSuchEntry) {
        printf("entry 7: there is none\n");
    }

    /* Too small: the result says how long the whole text is. */
    uint64_t needed = ledger_summary(ledger, (uint8_t *)small, sizeof small);
    printf("summary needs %llu bytes, got \"%s\"\n", (unsigned long long)needed, small);
    ledger_summary(ledger, (uint8_t *)line, sizeof line);
    printf("summary: %s\n", line);

    ledger_each(ledger, show_entry, (uint8_t *)&seen);
    ledger_free(ledger);
    return 0;
}
