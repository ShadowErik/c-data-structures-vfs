#ifndef VFS_H
#define VFS_H

typedef struct Folder {
    char *name;
    struct Folder *parent;
    struct Folder *children;
    struct Folder *next;
} Folder;

typedef enum {
    VFS_OK,
    VFS_INVALID_NAME,
    VFS_EXISTS,
    VFS_NOT_FOUND,
    VFS_NO_MEMORY
} VfsStatus;

Folder *vfs_create_root(void);
void vfs_destroy(Folder *folder);
VfsStatus vfs_mkdir(Folder *current, const char *name);
VfsStatus vfs_rmdir(Folder *current, const char *name);
VfsStatus vfs_rename(Folder *current, const char *old_name,
                     const char *new_name);
VfsStatus vfs_cd(Folder **current, const char *path);

#endif
