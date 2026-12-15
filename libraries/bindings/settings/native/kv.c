#include <stdlib.h>
#include <string.h>
#include "kv.h"

typedef struct {
    const char *key;
    size_t key_length;
    const char *value;
    size_t value_length;
} kv_entry;

struct kv_table {
    char *text;
    kv_entry *entries;
    size_t count;
};

static int is_space(char c) {
    return c == ' ' || c == '\t' || c == '\r';
}

/* Moves `start` and `end` inward past spaces. */
static void trim(const char **start, const char **end) {
    while (*start < *end && is_space(**start)) {
        *start += 1;
    }
    while (*end > *start && is_space((*end)[-1])) {
        *end -= 1;
    }
}

int kv_parse(const char *text, size_t length, kv_table **table, int *line) {
    kv_table *made = calloc(1, sizeof *made);
    if (!made || !(made->text = malloc(length + 1)) || !(made->entries = calloc(length / 2 + 1, sizeof(kv_entry)))) {
        kv_free(made);
        return KV_NO_MEMORY;
    }
    memcpy(made->text, text, length);
    const char *at = made->text;
    const char *end = made->text + length;
    for (int number = 1; at < end; number++) {
        const char *stop = memchr(at, '\n', (size_t)(end - at));
        if (!stop) {
            stop = end;
        }
        const char *start = at;
        const char *finish = stop;
        at = stop + 1;
        trim(&start, &finish);
        if (start == finish || *start == '#') {
            continue;
        }
        const char *equals = memchr(start, '=', (size_t)(finish - start));
        const char *key_end = equals;
        const char *value = equals ? equals + 1 : NULL;
        if (equals) {
            trim(&start, &key_end);
            trim(&value, &finish);
        }
        if (!equals || start == key_end) {
            *line = number;
            kv_free(made);
            return equals ? KV_EMPTY_KEY : KV_NO_EQUALS;
        }
        kv_entry *entry = &made->entries[made->count++];
        entry->key = start;
        entry->key_length = (size_t)(key_end - start);
        entry->value = value;
        entry->value_length = (size_t)(finish - value);
    }
    *table = made;
    return KV_OK;
}

const char *kv_get(const kv_table *table, const char *key, size_t key_length, size_t *length) {
    for (size_t i = 0; i < table->count; i++) {
        const kv_entry *entry = &table->entries[i];
        if (entry->key_length == key_length && memcmp(entry->key, key, key_length) == 0) {
            *length = entry->value_length;
            return entry->value;
        }
    }
    return NULL;
}

size_t kv_count(const kv_table *table) {
    return table->count;
}

void kv_free(kv_table *table) {
    if (table) {
        free(table->entries);
        free(table->text);
        free(table);
    }
}
