#include <stdio.h>

#include "linked_list.h"

int main(void)
{
    List list;
    int out;

    list_init(&list);
    list_print(&list);

    if (!list_push_back(&list, 10) || !list_push_back(&list, 20) ||
        !list_push_front(&list, 5) || !list_insert_at(&list, 1, 7)) {
        fputs("Error: out of memory\n", stderr);
        list_clear(&list);
        return 1;
    }
    list_print(&list);

    list_remove_value(&list, 10);
    list_print(&list);

    if (list_pop_front(&list, &out)) {
        printf("popped %d\n", out);
    }
    if (list_pop_back(&list, &out)) {
        printf("popped %d\n", out);
    }
    if (!list_remove_at(&list, 3, &out)) {
        puts("remove_at(3) failed");
    }
    list_print(&list);

    list_clear(&list);
    return 0;
}
