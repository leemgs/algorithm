<p align="center">
  <img src="assets/repo-logo.svg" alt="algorithm logo" width="100%">
</p>

# Algorithm examples in C

Standalone educational programs for simple hash tables, sequential lookup, and singly linked lists. Each file contains its own `main`; compile one at a time.

| File | Example |
| --- | --- |
| `hash-table.c` | Interactive integer hash table (one slot per bucket; collisions are reported and rejected) |
| `hash_table1.c` | Name/score hash table with bounds and key checks |
| `hash-function-seq-search.c` | Dynamically allocated records and linear search |
| `linked_list_two_nodes.c` | Construct and traverse two nodes |
| `linked_list_add_first.c`, `linked_list_add_last.c` | Insert at head or tail |
| `linked_list_remove_first.c`, `linked-list-remove-node.c` | Remove the first or a matching node |

## Build and run

```sh
cc -std=c11 -Wall -Wextra -Wpedantic hash-table.c -o /tmp/hash-table
printf '%s\n' 0 -1 2 3 4 -1 | /tmp/hash-table
```

## Regression checks

```sh
bash tests/smoke.sh
```

The test builds every example and checks representative inputs, including zero,
negative keys, missing keys, invalid input (including out-of-range integers and malformed search keys), and list deletion. These examples
illustrate basic data structures, not production hash tables with full collision resolution.
