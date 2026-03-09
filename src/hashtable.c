/*
 * hashtable.c — The core data structure of micro-db
 *
 * A hash table maps keys to values in (roughly) constant time.
 * This is the same idea behind Python dicts, Redis, and most caches.
 *
 * How it works:
 * 1. We have an array of "buckets" (slots)
 * 2. To store a key, we hash it to get a bucket index
 * 3. If two keys land in the same bucket (collision), we chain them
 *    in a linked list
 *
 * If you know Python dicts, this is what's happening under the hood
 * when you do my_dict["key"] = "value"
 */

#include <stdio.h>    /* printf */
#include <stdlib.h>   /* malloc, free */
#include <string.h>   /* strcmp, strdup */
#include "microdb.h"

/*
 * Hash function: turns a string into a number.
 *
 * This is the "djb2" algorithm — a classic, simple hash function.
 * It's not cryptographic (not for security), just for spreading
 * keys evenly across buckets.
 *
 * In Python terms: this is like __hash__() on a string.
 */
static unsigned long hash_function(const char *str)
{
    unsigned long hash = 5381;
    int c;

    /*
     * Walk through each character of the string.
     * For each char, we: hash = hash * 33 + char
     * The bit shift (hash << 5) is the same as hash * 32,
     * so (hash << 5) + hash = hash * 33.
     */
    while ((c = *str++) != '\0') {
        hash = ((hash << 5) + hash) + c;
    }

    return hash;
}

/*
 * Create a new hash table.
 *
 * Think of this like: ht = {} in Python, but we have to build
 * the dict ourselves! We allocate an array of bucket pointers,
 * all starting as NULL (empty).
 */
HashTable *ht_create(size_t capacity)
{
    /* Allocate memory for the HashTable struct itself */
    HashTable *ht = malloc(sizeof(HashTable));
    if (ht == NULL) {
        return NULL;  /* malloc failed — out of memory */
    }

    /*
     * Allocate the array of bucket pointers.
     * calloc sets all bytes to 0, so all buckets start as NULL.
     * calloc(count, size) = malloc(count * size) + memset to 0
     */
    ht->buckets = calloc(capacity, sizeof(Entry *));
    if (ht->buckets == NULL) {
        free(ht);
        return NULL;
    }

    ht->capacity = capacity;
    ht->size = 0;

    return ht;
}

/*
 * Free all memory used by the hash table.
 *
 * In Python you never think about this — the garbage collector
 * handles it. In C, if you malloc it, you MUST free it,
 * or you get a memory leak.
 *
 * We walk through every bucket, free every entry in the chain,
 * then free the bucket array, then the table itself.
 */
void ht_destroy(HashTable *ht)
{
    if (ht == NULL) {
        return;
    }

    for (size_t i = 0; i < ht->capacity; i++) {
        Entry *entry = ht->buckets[i];
        while (entry != NULL) {
            Entry *next = entry->next;  /* save next before freeing */
            free(entry->key);
            free(entry->value);
            free(entry);
            entry = next;
        }
    }

    free(ht->buckets);
    free(ht);
}

/*
 * Store a key-value pair in the hash table.
 *
 * Like Python's: my_dict[key] = value
 *
 * Steps:
 * 1. Hash the key to find which bucket it goes in
 * 2. Check if the key already exists (update it)
 * 3. If not, create a new entry at the front of the chain
 */
bool ht_set(HashTable *ht, const char *key, const char *value)
{
    /* Step 1: hash the key and find the bucket index */
    unsigned long hash = hash_function(key);
    size_t index = hash % ht->capacity;  /* modulo to stay in bounds */

    /* Step 2: walk the chain to see if this key already exists */
    Entry *entry = ht->buckets[index];
    while (entry != NULL) {
        if (strcmp(entry->key, key) == 0) {
            /* Key exists! Replace the value. */
            char *new_value = strdup(value);  /* copy the string */
            if (new_value == NULL) {
                return false;
            }
            free(entry->value);  /* free the old value */
            entry->value = new_value;
            return true;
        }
        entry = entry->next;
    }

    /* Step 3: key doesn't exist — create a new entry */
    Entry *new_entry = malloc(sizeof(Entry));
    if (new_entry == NULL) {
        return false;
    }

    /*
     * strdup = "string duplicate" — it mallocs a new string and
     * copies the content. We need our own copies because the caller
     * might free or change their strings later.
     */
    new_entry->key = strdup(key);
    new_entry->value = strdup(value);

    if (new_entry->key == NULL || new_entry->value == NULL) {
        free(new_entry->key);
        free(new_entry->value);
        free(new_entry);
        return false;
    }

    /* Insert at the front of the chain (prepend to linked list) */
    new_entry->next = ht->buckets[index];
    ht->buckets[index] = new_entry;
    ht->size++;

    return true;
}

/*
 * Look up a key and return its value.
 *
 * Like Python's: my_dict.get(key)  (returns None/NULL if missing)
 *
 * We hash the key, go to the right bucket, then walk the chain
 * comparing keys until we find a match (or reach the end).
 */
const char *ht_get(HashTable *ht, const char *key)
{
    unsigned long hash = hash_function(key);
    size_t index = hash % ht->capacity;

    Entry *entry = ht->buckets[index];
    while (entry != NULL) {
        if (strcmp(entry->key, key) == 0) {
            return entry->value;  /* found it! */
        }
        entry = entry->next;
    }

    return NULL;  /* not found */
}

/*
 * Delete a key from the hash table.
 *
 * Like Python's: del my_dict[key]
 *
 * This is trickier because we need to fix the linked list chain
 * when we remove an entry from the middle.
 */
bool ht_delete(HashTable *ht, const char *key)
{
    unsigned long hash = hash_function(key);
    size_t index = hash % ht->capacity;

    Entry *entry = ht->buckets[index];
    Entry *prev = NULL;

    while (entry != NULL) {
        if (strcmp(entry->key, key) == 0) {
            /* Found the entry to delete */
            if (prev == NULL) {
                /* It's the first in the chain */
                ht->buckets[index] = entry->next;
            } else {
                /* Skip over it in the chain */
                prev->next = entry->next;
            }

            free(entry->key);
            free(entry->value);
            free(entry);
            ht->size--;
            return true;
        }
        prev = entry;
        entry = entry->next;
    }

    return false;  /* key not found */
}

/*
 * Print all entries in the hash table.
 * Useful for debugging. Like doing print(my_dict) in Python.
 */
void ht_dump(HashTable *ht)
{
    printf("=== micro-db dump (%zu entries) ===\n", ht->size);
    for (size_t i = 0; i < ht->capacity; i++) {
        Entry *entry = ht->buckets[i];
        while (entry != NULL) {
            printf("  %s = %s\n", entry->key, entry->value);
            entry = entry->next;
        }
    }
    printf("==================================\n");
}
