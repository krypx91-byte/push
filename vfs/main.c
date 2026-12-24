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

Folder *find_folder(Folder *dir, const char *name)
{
    Folder *f = dir->child;
    while (f != NULL) {
        if (strcmp(f->name, name) == 0)
            return f;
        f = f->next;
    }
    return NULL;
}

int valid_name(Folder *dir, const char *name)
{
    if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0 ||
        name[0] == '\0' || strchr(name, '/') != NULL) {
        puts("Error: invalid name");
        return 0;
    }
    if (find_folder(dir, name) != NULL) {
        puts("Error: folder already exists");
        return 0;
    }
    return 1;
}

void make_folder(Folder *dir, const char *name)
{
    if (!valid_name(dir, name))
        return;

    Folder *f = malloc(sizeof(Folder));
    if (f == NULL) {
        puts("Error: out of memory");
        return;
    }
    f->name = strdup(name);
    if (f->name == NULL) {
        free(f);
        puts("Error: out of memory");
        return;
    }
    f->parent = dir;
    f->child = NULL;
    f->next = dir->child;
    dir->child = f;
}

void rename_folder(Folder *dir, const char *old, const char *name)
{
    Folder *f = find_folder(dir, old);
    if (f == NULL) {
        puts("Error: folder not found");
        return;
    }
    if (!valid_name(dir, name))
        return;

    char *copy = strdup(name);
    if (copy == NULL) {
        puts("Error: out of memory");
        return;
    }
    free(f->name);
    f->name = copy;
}

// Visit children first. A folder can be freed once it has no children.
void clear_children(Folder *start)
{
    Folder *dir = start;
    while (dir != start || dir->child != NULL) {
        if (dir->child != NULL) {
            Folder *child = dir->child;
            dir->child = child->next;
            dir = child;
        } else {
            Folder *parent = dir->parent;
            free(dir->name);
            free(dir);
            dir = parent;
        }
    }
}

void remove_folder(Folder *dir, const char *name)
{
    Folder *prev = NULL;
    Folder *f = dir->child;
    while (f != NULL && strcmp(f->name, name) != 0) {
        prev = f;
        f = f->next;
    }
    if (f == NULL) {
        puts("Error: folder not found");
        return;
    }
    if (prev == NULL)
        dir->child = f->next;
    else
        prev->next = f->next;

    clear_children(f);
    free(f->name);
    free(f);
}

void print_path(Folder *dir)
{
    if (dir->parent == NULL) {
        printf("/");
        return;
    }
    size_t depth = 0;
    for (Folder *f = dir; f->parent != NULL; f = f->parent)
        depth++;

    Folder **path = calloc(depth, sizeof(Folder *));
    if (path == NULL) {
        printf("Error: out of memory");
        return;
    }
    for (size_t i = depth; i > 0; i--) {
        path[i - 1] = dir;
        dir = dir->parent;
    }
    for (size_t i = 0; i < depth; i++)
        printf("/%s", path[i]->name);
    free(path);
}

Folder *change_folder(Folder *dir, const char *name)
{
    if (strcmp(name, "/") == 0) {
        while (dir->parent != NULL)
            dir = dir->parent;
        return dir;
    }
    if (strcmp(name, "..") == 0) {
        if (dir->parent != NULL)
            return dir->parent;
        return dir;
    }
    Folder *child = find_folder(dir, name);
    if (child == NULL) {
        puts("Error: folder not found");
        return dir;
    }
    return child;
}

int main(void)
{
    Folder root = {0};
    Folder *dir = &root;
    char *line = NULL;
    size_t capacity = 0;
    const char *spaces = " \t\r\n\v\f";

    while (1) {
        print_path(dir);
        printf("> ");
        fflush(stdout);
        ssize_t length = getline(&line, &capacity, stdin);
        if (length < 0)
            break;
        if (memchr(line, '\0', length) != NULL) {
            puts("Error: invalid input");
            continue;
        }

        char *cmd = strtok(line, spaces);
        if (cmd == NULL) {
            puts("Error: empty command");
            continue;
        }
        char *a = strtok(NULL, spaces);
        char *b = strtok(NULL, spaces);
        char *extra = strtok(NULL, spaces);

        if (strcmp(cmd, "exit") == 0 && !a) {
            break;
        } else if (strcmp(cmd, "pwd") == 0 && !a) {
            print_path(dir);
            printf("\n");
        } else if (strcmp(cmd, "ls") == 0 && !a) {
            for (Folder *f = dir->child; f != NULL; f = f->next)
                puts(f->name);
        } else if (strcmp(cmd, "cd") == 0 && a && !b) {
            dir = change_folder(dir, a);
        } else if (strcmp(cmd, "mkdir") == 0 && a && !b) {
            make_folder(dir, a);
        } else if (strcmp(cmd, "rmdir") == 0 && a && !b) {
            remove_folder(dir, a);
        } else if (strcmp(cmd, "rename") == 0 && b && !extra) {
            rename_folder(dir, a, b);
        } else {
            puts("Error: unknown command or wrong number of arguments");
        }
    }
    free(line);
    clear_children(&root);
    return 0;
}
