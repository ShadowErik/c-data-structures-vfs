#include <stdio.h>
#include <stdlib.h>

#include "commands.h"

int main(void)
{
    Folder *root = vfs_create_root();

    if (root == NULL) {
        fputs("Error: out of memory\n", stderr);
        return EXIT_FAILURE;
    }

    commands_run(root);
    vfs_destroy(root);
    return EXIT_SUCCESS;
}
