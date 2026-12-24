#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Folder {
    char *name;
    struct Folder *parent;
    struct Folder *child;
    struct Folder *next;
} Folder;

Folder *find_folder(Folder *parent, const char *name)
{
    Folder *folder = parent->child;
    while (folder != NULL) {
        if (strcmp(folder->name, name) == 0) {
            return folder;
        }
        folder = folder->next;
    }
    return NULL;
}

int valid_name(const char *name)
{
    return name[0] != '\0' && strcmp(name, ".") != 0 &&
           strcmp(name, "..") != 0 && strpbrk(name, "/ \t\r\n") == NULL;
}

void make_folder(Folder *parent, const char *name)
{
    if (find_folder(parent, name) != NULL) {
        puts("Error: folder already exists");
        return;
    }
    Folder *folder = malloc(sizeof(Folder));
    if (folder == NULL) {
        puts("Error: out of memory");
        return;
    }
    folder->name = strdup(name);
    if (folder->name == NULL) {
        free(folder);
        puts("Error: out of memory");
        return;
    }
    folder->parent = parent;
    folder->child = NULL;
    folder->next = parent->child;
    parent->child = folder;
}

void rename_folder(Folder *parent, const char *old, const char *name)
{
    Folder *folder = find_folder(parent, old);
    if (folder == NULL) {
        puts("Error: folder not found");
        return;
    }
    if (find_folder(parent, name) != NULL) {
        puts("Error: folder already exists");
        return;
    }
    char *copy = strdup(name);
    if (copy == NULL) {
        puts("Error: out of memory");
        return;
    }
    free(folder->name);
    folder->name = copy;
}

// Detach each child before visiting it. Return to the parent after freeing it.
void clear_children(Folder *start)
{
    Folder *folder = start;
    while (folder != start || folder->child != NULL) {
        if (folder->child != NULL) {
            Folder *child = folder->child;
            folder->child = child->next;
            folder = child;
        } else {
            Folder *parent = folder->parent;
            free(folder->name);
            free(folder);
            folder = parent;
        }
    }
}

void remove_folder(Folder *parent, const char *name)
{
    Folder *prev = NULL;
    Folder *folder = parent->child;
    while (folder != NULL && strcmp(folder->name, name) != 0) {
        prev = folder;
        folder = folder->next;
    }
    if (folder == NULL) {
        puts("Error: folder not found");
        return;
    }
    if (prev == NULL) {
        parent->child = folder->next;
    } else {
        prev->next = folder->next;
    }
    clear_children(folder);
    free(folder->name);
    free(folder);
}

void print_path(Folder *current)
{
    size_t depth = 0;
    Folder *folder = current;
    while (folder->parent != NULL) {
        depth++;
        folder = folder->parent;
    }
    if (depth == 0) {
        printf("/");
        return;
    }
    Folder **path = calloc(depth, sizeof(Folder *));
    if (path == NULL) {
        printf("Error: out of memory");
        return;
    }
    for (size_t i = depth; i > 0; i--) {
        path[i - 1] = current;
        current = current->parent;
    }
    for (size_t i = 0; i < depth; i++) {
        printf("/%s", path[i]->name);
    }
    free(path);
}

void show_folders(Folder *current)
{
    for (Folder *f = current->child; f != NULL; f = f->next) {
        puts(f->name);
    }
}

Folder *change_folder(Folder *current, const char *name)
{
    if (strcmp(name, "/") == 0) {
        while (current->parent != NULL) {
            current = current->parent;
        }
        return current;
    }
    if (strcmp(name, "..") == 0) {
        if (current->parent != NULL) {
            return current->parent;
        }
        return current;
    }
    Folder *folder = find_folder(current, name);
    if (folder == NULL) {
        puts("Error: folder not found");
        return current;
    }
    return folder;
}

int main(void)
{
    Folder root = {0};
    Folder *current = &root;
    char *line = NULL;
    size_t capacity = 0;
    const char *spaces = " \t\r\n\v\f";

    while (1) {
        print_path(current);
        printf("> ");
        fflush(stdout);
        ssize_t length = getline(&line, &capacity, stdin);
        if (length < 0) {
            break;
        }
        if (memchr(line, '\0', (size_t)length) != NULL) {
            puts("Error: invalid input");
            continue;
        }
        char *cmd = strtok(line, spaces);
        if (cmd == NULL) {
            puts("Error: empty command");
            continue;
        }
        char *first = strtok(NULL, spaces);
        char *second = strtok(NULL, spaces);
        char *extra = strtok(NULL, spaces);

        if (strcmp(cmd, "exit") == 0 && first == NULL) {
            break;
        } else if (strcmp(cmd, "pwd") == 0 && first == NULL) {
            print_path(current);
            printf("\n");
        } else if (strcmp(cmd, "ls") == 0 && first == NULL) {
            show_folders(current);
        } else if (strcmp(cmd, "cd") == 0 && first && !second) {
            current = change_folder(current, first);
        } else if (strcmp(cmd, "mkdir") == 0 && first && !second && valid_name(first)) {
            make_folder(current, first);
        } else if (strcmp(cmd, "rmdir") == 0 && first && !second && valid_name(first)) {
            remove_folder(current, first);
        } else if (strcmp(cmd, "rename") == 0 && first && second && !extra &&
                   valid_name(first) && valid_name(second)) {
            rename_folder(current, first, second);
        } else {
            puts("Error: invalid command, name or argument count");
        }
    }
    free(line);
    clear_children(&root);
    return 0;
}
