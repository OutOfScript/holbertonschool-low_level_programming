# C - Hash tables

A hash table implementation in C using the djb2 hash function and chaining to handle collisions.

## Files

| File | Description |
| --- | --- |
| `hash_tables.h` | Header file: data structures and prototypes |
| `0-hash_table_create.c` | Creates a hash table |
| `1-djb2.c` | djb2 hash function |
| `2-key_index.c` | Gets the index of a key in the array |
| `3-hash_table_set.c` | Adds or updates a key/value pair (new nodes go at the head of the list) |
| `4-hash_table_get.c` | Retrieves the value associated with a key |
| `5-hash_table_print.c` | Prints the hash table as `{'key': 'value', ...}` |
| `6-hash_table_delete.c` | Frees the hash table and all its nodes |

## Compilation

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 main.c *.c -o hash
```

## Author

Lama Al-Dhubyani
