#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

struct Node { int data; struct Node *next; };
static struct Node *head = NULL;

/* Return 0 for EOF, -1 for invalid input, and 1 for a valid integer. */
static int readValues(const char *prompt, int *a, int *b) {
    char line[100], *end;
    printf("%s", prompt);
    if (!fgets(line, sizeof line, stdin)) return 0;
    size_t len = strlen(line);
    if (len && line[len - 1] != '\n' && !feof(stdin)) {
        int c; while ((c = getchar()) != '\n' && c != EOF) {}
        puts("Input too long.");
        return -1;
    }
    errno = 0;
    long first = strtol(line, &end, 10);
    if (errno || end == line || first < INT_MIN || first > INT_MAX) {
        puts("Invalid integer."); return -1;
    }
    if (b) {
        char *start = end;
        errno = 0;
        long second = strtol(start, &end, 10);
        if (errno || end == start || second < INT_MIN || second > INT_MAX) {
            puts("Enter two integers."); return -1;
        }
        *b = (int)second;
    }
    while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') end++;
    if (*end) { puts("Unexpected input."); return -1; }
    *a = (int)first;
    return 1;
}

static struct Node *createNode(int value) {
    struct Node *node = malloc(sizeof *node);
    if (!node) { puts("Could not allocate a node."); return NULL; }
    node->data = value;
    node->next = NULL;
    return node;
}

static void insertAtBeginning(int value) {
    struct Node *node = createNode(value);
    if (!node) return;
    node->next = head;
    head = node;
    printf("Inserted %d at beginning.\n", value);
}

static void insertAtEnd(int value) {
    struct Node *node = createNode(value);
    if (!node) return;
    struct Node **link = &head;
    while (*link) link = &(*link)->next;
    *link = node;
    printf("Inserted %d at end.\n", value);
}

static void insertAtPosition(int value, int pos) {
    if (pos < 1) { puts("Position out of range!"); return; }
    if (pos == 1) { insertAtBeginning(value); return; }
    struct Node **link = &head;
    for (int i = 1; i < pos; i++) {
        if (!*link) { puts("Position out of range!"); return; }
        link = &(*link)->next;
    }
    struct Node *node = createNode(value);
    if (!node) return;
    node->next = *link;
    *link = node;
    printf("Inserted %d at position %d.\n", value, pos);
}

static void deleteAtBeginning(void) {
    if (!head) { puts("List is empty."); return; }
    struct Node *node = head;
    head = node->next;
    printf("Deleted %d from beginning.\n", node->data);
    free(node);
}

static void deleteAtEnd(void) {
    if (!head) { puts("List is empty."); return; }
    struct Node **link = &head;
    while ((*link)->next) link = &(*link)->next;
    printf("Deleted %d from end.\n", (*link)->data);
    free(*link);
    *link = NULL;
}

static void deleteAtPosition(int pos) {
    if (pos < 1) { puts("Position out of range!"); return; }
    if (!head) { puts("List is empty."); return; }
    struct Node **link = &head;
    for (int i = 1; i < pos; i++) {
        if (!*link) { puts("Position out of range!"); return; }
        link = &(*link)->next;
    }
    if (!*link) { puts("Position out of range!"); return; }
    struct Node *node = *link;
    *link = node->next;
    printf("Deleted %d at position %d.\n", node->data, pos);
    free(node);
}

static void search(int value) {
    int pos = 1;
    for (struct Node *node = head; node; node = node->next, pos++) {
        if (node->data == value) { printf("Value %d found at position %d.\n", value, pos); return; }
    }
    printf("Value %d NOT found in list.\n", value);
}

static void display(void) {
    if (!head) { puts("List is empty."); return; }
    printf("Linked List: ");
    for (struct Node *node = head; node; node = node->next) printf("%d -> ", node->data);
    puts("NULL");
}

static void freeList(void) {
    while (head) {
        struct Node *node = head;
        head = node->next;
        free(node);
    }
}

int main(void) {
    int choice, value, pos, status;
    for (;;) {
        puts("\n===== Singly Linked List Menu ====="
             "\n1. Insert at Beginning\n2. Insert at End\n3. Insert at Position"
             "\n4. Delete at Beginning\n5. Delete at End\n6. Delete at Position"
             "\n7. Search an Element\n8. Display List\n9. Exit");
        status = readValues("Enter your choice: ", &choice, NULL);
        if (!status || (status > 0 && choice == 9)) break;
        if (status < 0) continue;
        switch (choice) {
            case 1:
            case 2:
            case 7:
                status = readValues("Enter value: ", &value, NULL);
                if (status > 0) {
                    if (choice == 1) insertAtBeginning(value);
                    else if (choice == 2) insertAtEnd(value);
                    else search(value);
                }
                break;
            case 3:
                status = readValues("Enter value and position: ", &value, &pos);
                if (status > 0) insertAtPosition(value, pos);
                break;
            case 4: deleteAtBeginning(); break;
            case 5: deleteAtEnd(); break;
            case 6:
                status = readValues("Enter position: ", &pos, NULL);
                if (status > 0) deleteAtPosition(pos);
                break;
            case 8: display(); break;
            default: puts("Invalid choice! Try again."); break;
        }
        if (!status) break;
    }
    freeList();
    puts("Exiting...");
    return 0;
}
