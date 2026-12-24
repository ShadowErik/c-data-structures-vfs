#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "vfs.h"

static char *copy_text(const char *text, size_t length)
{
    char *copy = malloc(length + 1);

    if (copy != NULL) {
        memcpy(copy, text, length);
        copy[length] = '\0';
    }
    return copy;
}

static bool is_valid_name(const char *name)
{
    if (*name == '\0' || strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
        return false;
    }

    for (; *name != '\0'; name++) {
        if (*name == '/' || isspace((unsigned char)*name)) {
            return false;
        }
    }
    return true;
}

static Folder **find_link(Folder *parent, const char *name)
{
    Folder **link = &parent->children;

    while (*link != NULL && strcmp((*link)->name, name) != 0) {
        link = &(*link)->next;
    }
    return link;
}

static Folder *folder_create(const char *name, Folder *parent)
{
    Folder *folder = calloc(1, sizeof *folder);

    if (folder == NULL) {
        return NULL;
    }

    folder->name = copy_text(name, strlen(name));
    if (folder->name == NULL) {
        free(folder);
        return NULL;
    }

    folder->parent = parent;
    return folder;
}

Folder *vfs_create_root(void)
{
    return folder_create("", NULL);
}

void vfs_destroy(Folder *folder)
{
    Folder *child;

    if (folder == NULL) {
        return;
    }

    child = folder->children;
    while (child != NULL) {
        Folder *next = child->next;
        vfs_destroy(child);
        child = next;
    }

    free(folder->name);
    free(folder);
}

VfsStatus vfs_mkdir(Folder *current, const char *name)
{
    Folder **link;

    if (!is_valid_name(name)) {
        return VFS_INVALID_NAME;
    }

    link = find_link(current, name);
    if (*link != NULL) {
        return VFS_EXISTS;
    }

    *link = folder_create(name, current);
    return *link != NULL ? VFS_OK : VFS_NO_MEMORY;
}

VfsStatus vfs_rmdir(Folder *current, const char *name)
{
    Folder **link;
    Folder *removed;

    if (!is_valid_name(name)) {
        return VFS_INVALID_NAME;
    }

    link = find_link(current, name);
    removed = *link;
    if (removed == NULL) {
        return VFS_NOT_FOUND;
    }

    *link = removed->next;
    vfs_destroy(removed);
    return VFS_OK;
}

VfsStatus vfs_rename(Folder *current, const char *old_name,
                     const char *new_name)
{
    Folder *folder;
    Folder *duplicate;
    char *copy;

    if (!is_valid_name(old_name) || !is_valid_name(new_name)) {
        return VFS_INVALID_NAME;
    }

    folder = *find_link(current, old_name);
    if (folder == NULL) {
        return VFS_NOT_FOUND;
    }

    duplicate = *find_link(current, new_name);
    if (duplicate != NULL && duplicate != folder) {
        return VFS_EXISTS;
    }

    copy = copy_text(new_name, strlen(new_name));
    if (copy == NULL) {
        return VFS_NO_MEMORY;
    }

    free(folder->name);
    folder->name = copy;
    return VFS_OK;
}

VfsStatus vfs_cd(Folder **current, const char *path)
{
    Folder *folder = *current;

    if (*path == '\0') {
        return VFS_NOT_FOUND;
    }

    if (*path == '/') {
        while (folder->parent != NULL) {
            folder = folder->parent;
        }
    }

    while (*path != '\0') {
        size_t length = strcspn(path, "/");

        if (length == 2 && strncmp(path, "..", length) == 0) {
            if (folder->parent != NULL) {
                folder = folder->parent;
            }
        } else if (length > 0 && !(length == 1 && *path == '.')) {
            char *name = copy_text(path, length);

            if (name == NULL) {
                return VFS_NO_MEMORY;
            }
            folder = *find_link(folder, name);
            free(name);
            if (folder == NULL) {
                return VFS_NOT_FOUND;
            }
        }

        path += length;
        if (*path == '/') {
            path++;
        }
    }

    *current = folder;
    return VFS_OK;
}
