#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdbool.h>
#include <stddef.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
    size_t size;
} List;

void list_init(List *list);
void list_clear(List *list);

bool list_push_front(List *list, int value);
bool list_push_back(List *list, int value);
bool list_insert_at(List *list, size_t index, int value);

bool list_pop_front(List *list, int *out);
bool list_pop_back(List *list, int *out);
bool list_remove_at(List *list, size_t index, int *out);
bool list_remove_value(List *list, int value);

int list_find(const List *list, int value);
void list_print(const List *list);
void list_reverse(List *list);

#endif
