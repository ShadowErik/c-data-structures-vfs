#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include "linked_list.h"

void list_init(List *list)
{
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

void list_clear(List *list)
{
    Node *node = list->head;

    while (node != NULL) {
        Node *next = node->next;
        free(node);
        node = next;
    }
    list_init(list);
}

bool list_insert_at(List *list, size_t index, int value)
{
    Node **link = &list->head;
    Node *node;

    if (index > list->size) {
        return false;
    }

    node = malloc(sizeof *node);
    if (node == NULL) {
        return false;
    }

    if (index == list->size && list->tail != NULL) {
        link = &list->tail->next;
    } else {
        for (size_t i = 0; i < index; i++) {
            link = &(*link)->next;
        }
    }

    node->value = value;
    node->next = *link;
    *link = node;

    if (node->next == NULL) {
        list->tail = node;
    }
    list->size++;
    return true;
}

bool list_push_front(List *list, int value)
{
    return list_insert_at(list, 0, value);
}

bool list_push_back(List *list, int value)
{
    return list_insert_at(list, list->size, value);
}

bool list_remove_at(List *list, size_t index, int *out)
{
    Node **link = &list->head;
    Node *previous = NULL;
    Node *removed;

    if (index >= list->size) {
        return false;
    }

    for (size_t i = 0; i < index; i++) {
        previous = *link;
        link = &(*link)->next;
    }

    removed = *link;
    *out = removed->value;
    *link = removed->next;

    if (removed == list->tail) {
        list->tail = previous;
    }
    free(removed);
    list->size--;
    return true;
}

bool list_pop_front(List *list, int *out)
{
    return list_remove_at(list, 0, out);
}

bool list_pop_back(List *list, int *out)
{
    if (list->size == 0) {
        return false;
    }
    return list_remove_at(list, list->size - 1, out);
}

bool list_remove_value(List *list, int value)
{
    size_t index = 0;
    int removed;

    for (const Node *node = list->head; node != NULL; node = node->next) {
        if (node->value == value) {
            return list_remove_at(list, index, &removed);
        }
        index++;
    }
    return false;
}

int list_find(const List *list, int value)
{
    int index = 0;

    for (const Node *node = list->head; node != NULL; node = node->next) {
        if (node->value == value) {
            return index;
        }
        if (index == INT_MAX) {
            break;
        }
        index++;
    }
    return -1;
}

void list_print(const List *list)
{
    for (const Node *node = list->head; node != NULL; node = node->next) {
        printf("%d -> ", node->value);
    }
    puts("NULL");
}

void list_reverse(List *list)
{
    Node *previous = NULL;
    Node *node = list->head;

    list->tail = list->head;
    while (node != NULL) {
        Node *next = node->next;
        node->next = previous;
        previous = node;
        node = next;
    }
    list->head = previous;
}
