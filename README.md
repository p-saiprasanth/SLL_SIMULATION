# Singly Linked List Simulation

An interactive C implementation of a singly linked list for exploring pointer operations, dynamic memory management and basic data structures.

## Features

| Operation | Complexity |
| --- | --- |
| Insert or delete at beginning | O(1) |
| Insert or delete at end or a specified position | O(n) |
| Search or display | O(n) |

The application validates input and positions, checks allocation failures, and frees remaining nodes before exit.

## Tech Stack

C11 · GCC · Dynamic memory allocation

## Getting Started

```bash
gcc -std=c11 -Wall -Wextra SLL_simulation.c -o sll
./sll
```

Use the interactive menu to insert, delete, search and display values. On Windows run `sll.exe`.

## Example

```text
10 -> 15 -> 20 -> NULL
```

## Testing

```bash
python tests/test_cli.py -v
```

Regression tests passed for list operations, invalid positions, invalid input and end-of-input handling.
