#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "commands.h"

#define MAX_ARGS 3
#define SEPARATORS " \t\r\n\v\f"

typedef struct Entry {
    char *line;
    struct Entry *next;
} Entry;

typedef struct {
    Entry *first;
    Entry *last;
} History;

typedef enum { LINE_OK, LINE_END, LINE_INVALID, LINE_NO_MEMORY } LineStatus;

static LineStatus read_line(char **out)
{
    size_t length = 0;
    size_t capacity = 64;
    char *line = malloc(capacity);
    bool invalid = false;
    bool failed = line == NULL;
    int c;

    while ((c = getchar()) != EOF && c != '\n') {
        if (c == '\0') {
            invalid = true;
        }
        if (failed) {
            continue;
        }
        if (length + 1 == capacity) {
            char *grown = realloc(line, capacity * 2);
            if (grown == NULL) {
                failed = true;
                continue;
            }
            line = grown;
            capacity *= 2;
        }
        line[length++] = (char)c;
    }

    if (c == EOF && length == 0 && !invalid) {
        free(line);
        return LINE_END;
    }

    if (failed || invalid) {
        free(line);
        return failed ? LINE_NO_MEMORY : LINE_INVALID;
    }

    line[length] = '\0';
    *out = line;
    return LINE_OK;
}

static bool history_add(History *history, const char *line)
{
    Entry *entry = malloc(sizeof *entry);

    if (entry == NULL) {
        return false;
    }

    entry->line = malloc(strlen(line) + 1);
    if (entry->line == NULL) {
        free(entry);
        return false;
    }
    strcpy(entry->line, line);
    entry->next = NULL;

    if (history->last != NULL) {
        history->last->next = entry;
    } else {
        history->first = entry;
    }
    history->last = entry;
    return true;
}

static void history_print(const History *history)
{
    size_t number = 1;

    for (const Entry *entry = history->first; entry != NULL;
         entry = entry->next) {
        printf("%zu  %s\n", number++, entry->line);
    }
}

static void history_free(History *history)
{
    while (history->first != NULL) {
        Entry *next = history->first->next;
        free(history->first->line);
        free(history->first);
        history->first = next;
    }
    history->last = NULL;
}

static void print_path(const Folder *folder)
{
    if (folder->parent == NULL) {
        return;
    }
    print_path(folder->parent);
    printf("/%s", folder->name);
}

static void print_location(const Folder *folder)
{
    if (folder->parent == NULL) {
        putchar('/');
    } else {
        print_path(folder);
    }
}

static void print_tree(const Folder *folder, int depth)
{
    for (const Folder *child = folder->children; child != NULL;
         child = child->next) {
        for (int i = 0; i < depth; i++) {
            fputs("  ", stdout);
        }
        printf("%s/\n", child->name);
        print_tree(child, depth + 1);
    }
}

static void report(VfsStatus status)
{
    switch (status) {
    case VFS_OK:
        break;
    case VFS_INVALID_NAME:
        puts("Error: invalid folder name");
        break;
    case VFS_EXISTS:
        puts("Error: folder already exists");
        break;
    case VFS_NOT_FOUND:
        puts("Error: folder not found");
        break;
    case VFS_NO_MEMORY:
        puts("Error: out of memory");
        break;
    }
}

static bool has_args(int count, int expected, const char *usage)
{
    if (count == expected + 1) {
        return true;
    }
    printf("Error: usage: %s\n", usage);
    return false;
}

static bool execute(char *line, Folder **current, const History *history)
{
    char *args[MAX_ARGS];
    int count = 0;

    for (char *token = strtok(line, SEPARATORS); token != NULL;
         token = strtok(NULL, SEPARATORS)) {
        if (count < MAX_ARGS) {
            args[count] = token;
        }
        if (count <= MAX_ARGS) {
            count++;
        }
    }

    if (count == 0) {
        return true;
    }

    if (strcmp(args[0], "exit") == 0) {
        return !has_args(count, 0, "exit");
    }

    if (strcmp(args[0], "pwd") == 0) {
        if (has_args(count, 0, "pwd")) {
            print_location(*current);
            putchar('\n');
        }
    } else if (strcmp(args[0], "ls") == 0) {
        if (has_args(count, 0, "ls")) {
            for (const Folder *child = (*current)->children; child != NULL;
                 child = child->next) {
                puts(child->name);
            }
        }
    } else if (strcmp(args[0], "mkdir") == 0) {
        if (has_args(count, 1, "mkdir name")) {
            report(vfs_mkdir(*current, args[1]));
        }
    } else if (strcmp(args[0], "cd") == 0) {
        if (has_args(count, 1, "cd path")) {
            report(vfs_cd(current, args[1]));
        }
    } else if (strcmp(args[0], "rmdir") == 0) {
        if (has_args(count, 1, "rmdir name")) {
            report(vfs_rmdir(*current, args[1]));
        }
    } else if (strcmp(args[0], "rename") == 0) {
        if (has_args(count, 2, "rename old new")) {
            report(vfs_rename(*current, args[1], args[2]));
        }
    } else if (strcmp(args[0], "tree") == 0) {
        if (has_args(count, 0, "tree")) {
            print_location(*current);
            putchar('\n');
            print_tree(*current, 1);
        }
    } else if (strcmp(args[0], "history") == 0) {
        if (has_args(count, 0, "history")) {
            history_print(history);
        }
    } else {
        puts("Error: unknown command");
    }

    return true;
}

void commands_run(Folder *root)
{
    Folder *current = root;
    History history = {NULL, NULL};
    bool running = true;

    while (running) {
        char *line = NULL;
        LineStatus status;

        print_location(current);
        fputs("> ", stdout);
        fflush(stdout);

        status = read_line(&line);
        if (status == LINE_END) {
            putchar('\n');
            break;
        }
        if (status == LINE_INVALID) {
            puts("Error: invalid input");
            continue;
        }
        if (status == LINE_NO_MEMORY) {
            puts("Error: out of memory");
            continue;
        }

        if (line[strspn(line, SEPARATORS)] != '\0' &&
            !history_add(&history, line)) {
            puts("Error: out of memory");
        }
        running = execute(line, &current, &history);
        free(line);
    }

    history_free(&history);
}
