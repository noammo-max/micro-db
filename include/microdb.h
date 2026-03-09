/*
 * micro-db: A key-value store built from scratch in C
 * Learning project: how databases work under the hood
 */

#ifndef MICRODB_H
#define MICRODB_H

#include <stddef.h>
#include <stdbool.h>

/* ---- Hash Table (Phase 1) ---- */

/*
 * An entry in our hash table.
 * Each entry stores a key-value pair and a pointer to the next entry
 * in case of hash collisions (this is called "chaining").
 */
typedef struct Entry {
    char *key;            /* dynamically allocated key string */
    char *value;          /* dynamically allocated value string */
    struct Entry *next;   /* next entry in the chain (for collisions) */
} Entry;

/*
 * The hash table itself.
 * It holds an array of "buckets" — each bucket is a pointer to the
 * first entry in a linked list (chain).
 */
typedef struct {
    Entry **buckets;      /* array of pointers to entry chains */
    size_t capacity;      /* number of buckets */
    size_t size;          /* number of key-value pairs stored */
} HashTable;

/* Create a new hash table with the given number of buckets */
HashTable *ht_create(size_t capacity);

/* Free all memory used by the hash table */
void ht_destroy(HashTable *ht);

/* Store a key-value pair. Overwrites if key already exists. */
bool ht_set(HashTable *ht, const char *key, const char *value);

/* Retrieve the value for a key. Returns NULL if not found. */
const char *ht_get(HashTable *ht, const char *key);

/* Delete a key-value pair. Returns true if the key was found. */
bool ht_delete(HashTable *ht, const char *key);

/* Print all key-value pairs (for debugging) */
void ht_dump(HashTable *ht);

#endif /* MICRODB_H */
