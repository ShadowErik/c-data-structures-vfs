#include <stdint.h>
#include <stdlib.h>

#include "push.h"

int *push(int *arr, size_t size, int value)
{
    int *grown;

    if ((arr == NULL && size > 0) || size >= SIZE_MAX / sizeof *arr) {
        return NULL;
    }

    grown = malloc((size + 1) * sizeof *grown);
    if (grown == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < size; i++) {
        grown[i] = arr[i];
    }
    grown[size] = value;

    free(arr);
    return grown;
}

int *pop(int *arr, size_t size)
{
    int *shrunk;

    if (arr == NULL || size == 0) {
        return NULL;
    }

    if (size == 1) {
        free(arr);
        return NULL;
    }

    shrunk = malloc((size - 1) * sizeof *shrunk);
    if (shrunk == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < size - 1; i++) {
        shrunk[i] = arr[i];
    }

    free(arr);
    return shrunk;
}
