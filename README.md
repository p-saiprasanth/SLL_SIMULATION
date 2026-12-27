# Singly Linked List Simulation in C

A menu-driven implementation of a singly linked list for practicing data structures, pointer manipulation and dynamic allocation.

## Implemented operations

| Menu | Operation | Time complexity |
| --- | --- | --- |
| 1 | Insert at beginning | O(1) |
| 2 | Insert at end | O(n) |
| 3 | Insert at a 1-indexed position | O(n) |
| 4 | Delete at beginning | O(1) |
| 5 | Delete at end | O(n) |
| 6 | Delete at a 1-indexed position | O(n) |
| 7 | Search for an integer | O(n) |
| 8 | Display list | O(n) |
| 9 | Exit | — |

The list uses a `struct Node` with an integer value and a pointer to the next node. Insertions allocate memory; deletion operations free removed nodes.

## Build and run

```bash
gcc -std=c11 -Wall -Wextra SLL_simulation.c -o sll
./sll
```

On Windows, run `sll.exe`. Follow the interactive menu to insert, search, delete and display values.

## Example

Inserting 10 at the beginning, 20 at the end, and 15 at position 2 produces:

```text
10 -> 15 -> 20 -> NULL
```

Deleting position 2 produces `10 -> 20 -> NULL`.

## Verification and future improvements

Compiled with GCC and smoke-tested insertion, display, search and deletion using the example above. The current learning implementation can be improved with explicit handling of invalid or non-numeric input, allocation failures, and freeing all remaining nodes on exit.
