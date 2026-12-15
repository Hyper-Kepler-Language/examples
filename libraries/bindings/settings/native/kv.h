/* kv: settings as text, one `key = value` on a line. Empty lines and lines that
   start with `#` are left out. A plain library of C, which knows nothing of hkl. */

#ifndef KV_H
#define KV_H

#include <stddef.h>

typedef struct kv_table kv_table;

enum {
    KV_OK = 0,
    KV_NO_MEMORY = 1,
    KV_NO_EQUALS = 2,
    KV_EMPTY_KEY = 3
};

/* Reads `text`. On success `*table` is a new table, to be given to kv_free. On a
   mistake in the text, `*line` is the number of the line, counted from 1. */
int kv_parse(const char *text, size_t length, kv_table **table, int *line);

/* The value of `key`, or NULL. Its length goes to `*length`; it is not followed by
   a zero. It belongs to the table and lives as long as the table does. */
const char *kv_get(const kv_table *table, const char *key, size_t key_length, size_t *length);

size_t kv_count(const kv_table *table);

void kv_free(kv_table *table);

#endif
