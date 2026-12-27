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

The implementation validates integer input and 1-based positions, checks allocation failures, rejects out-of-range insertions/deletions without changing the list, and frees the remaining nodes on exit (including end-of-input).

Run the reproducible local tests (Python 3 and GCC):

```bash
python tests/test_cli.py -v
```

The suite compiles with C11 and warnings treated as errors, then verifies insertion, deletion, search, display, invalid positions, invalid input and EOF handling.
