#include <stdio.h>
#include <stdlib.h>

#include "push.h"

int main(void)
{
    int *arr = NULL;
    size_t size = 0;

    for (int i = 1; i <= 3; i++) {
        int *tmp = push(arr, size, i * 10);
        if (tmp == NULL) {
            free(arr);
            return 1;
        }
        arr = tmp;
        size++;
    }

    for (size_t i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("(size %zu)\n", size);

    free(arr);
    return 0;
}
