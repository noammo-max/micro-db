/*
 * repl.c — Read-Eval-Print Loop for micro-db
 *
 * This is the interactive command line interface.
 * Like a Python REPL, but for our database.
 *
 * Supported commands:
 *   SET key value   — store a key-value pair
 *   GET key         — retrieve a value by key
 *   DEL key         — delete a key
 *   DUMP            — show all entries
 *   QUIT            — exit
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "microdb.h"

#define MAX_INPUT 1024    /* max characters per command */
#define INITIAL_CAPACITY 64  /* starting number of hash table buckets */

/*
 * Parse and execute a single command.
 *
 * We use sscanf to parse the input — it's like a simple version of
 * Python's str.split() but with format patterns.
 */
static void execute_command(HashTable *ht, char *input)
{
    char command[16];
    char key[256];
    char value[512];

    /* Remove trailing newline if present */
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    /* Skip empty lines */
    if (strlen(input) == 0) {
        return;
    }

    /* Try to parse as: COMMAND KEY VALUE */
    int parts = sscanf(input, "%15s %255s %511[^\n]", command, key, value);

    if (parts < 1) {
        return;
    }

    /* Compare commands (case-insensitive would be nicer, but keeping it simple) */
    if (strcmp(command, "SET") == 0 || strcmp(command, "set") == 0) {
        if (parts < 3) {
            printf("Usage: SET <key> <value>\n");
            return;
        }
        if (ht_set(ht, key, value)) {
            printf("OK\n");
        } else {
            printf("ERROR: failed to set key\n");
        }

    } else if (strcmp(command, "GET") == 0 || strcmp(command, "get") == 0) {
        if (parts < 2) {
            printf("Usage: GET <key>\n");
            return;
        }
        const char *result = ht_get(ht, key);
        if (result != NULL) {
            printf("%s\n", result);
        } else {
            printf("(nil)\n");
        }

    } else if (strcmp(command, "DEL") == 0 || strcmp(command, "del") == 0) {
        if (parts < 2) {
            printf("Usage: DEL <key>\n");
            return;
        }
        if (ht_delete(ht, key)) {
            printf("OK (deleted)\n");
        } else {
            printf("(nil) key not found\n");
        }

    } else if (strcmp(command, "DUMP") == 0 || strcmp(command, "dump") == 0) {
        ht_dump(ht);

    } else if (strcmp(command, "QUIT") == 0 || strcmp(command, "quit") == 0
               || strcmp(command, "EXIT") == 0 || strcmp(command, "exit") == 0) {
        printf("Bye!\n");
        ht_destroy(ht);
        exit(0);

    } else {
        printf("Unknown command: %s\n", command);
        printf("Commands: SET, GET, DEL, DUMP, QUIT\n");
    }
}

/*
 * Main entry point.
 *
 * Creates the hash table, prints a welcome message,
 * then loops forever reading and executing commands.
 */
int main(void)
{
    char input[MAX_INPUT];

    printf("micro-db v0.1.0\n");
    printf("Type QUIT to exit. Commands: SET, GET, DEL, DUMP\n\n");

    HashTable *ht = ht_create(INITIAL_CAPACITY);
    if (ht == NULL) {
        fprintf(stderr, "Failed to create hash table\n");
        return 1;
    }

    /* The REPL loop — just like Python's input() in a while loop */
    while (1) {
        printf("micro-db> ");

        /*
         * fgets reads a line from stdin (the terminal).
         * It returns NULL on EOF (Ctrl+D) or error.
         */
        if (fgets(input, MAX_INPUT, stdin) == NULL) {
            printf("\nBye!\n");
            break;
        }

        execute_command(ht, input);
    }

    ht_destroy(ht);
    return 0;
}
