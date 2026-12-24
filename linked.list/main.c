#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    size_t size;
} List;

void list_init(List *list)
{
    list->head = NULL;
    list->size = 0;
}

bool list_insert_at(List *list, size_t index, int value)
{
    if (index > list->size)
        return false;

    Node *node = malloc(sizeof(Node));
    if (node == NULL)
        return false;

    node->value = value;
    if (index == 0) {
        node->next = list->head;
        list->head = node;
    } else {
        Node *prev = list->head;
        for (size_t i = 1; i < index; i++)
            prev = prev->next;

        node->next = prev->next;
        prev->next = node;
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
    if (index >= list->size || out == NULL)
        return false;

    Node *node = list->head;
    if (index == 0) {
        list->head = node->next;
    } else {
        Node *prev = list->head;
        for (size_t i = 1; i < index; i++)
            prev = prev->next;

        node = prev->next;
        prev->next = node->next;
    }
    *out = node->value;
    free(node);
    list->size--;
    return true;
}

bool list_pop_front(List *list, int *out)
{
    return list_remove_at(list, 0, out);
}

bool list_pop_back(List *list, int *out)
{
    if (list->size == 0)
        return false;
    return list_remove_at(list, list->size - 1, out);
}

void list_clear(List *list)
{
    int value;
    while (list->size > 0)
        list_pop_front(list, &value);
}

int list_find(const List *list, int value)
{
    Node *node = list->head;
    int index = 0;
    while (node != NULL) {
        if (node->value == value)
            return index;
        node = node->next;
        index++;
    }
    return -1;
}

bool list_remove_value(List *list, int value)
{
    int index = list_find(list, value);
    if (index == -1)
        return false;
    int removed;
    return list_remove_at(list, index, &removed);
}

void list_print(const List *list)
{
    Node *node = list->head;
    while (node != NULL) {
        printf("%d -> ", node->value);
        node = node->next;
    }
    puts("NULL");
}

bool test_list(List *list)
{
    int out = 99;
    if (list_pop_front(list, &out)) return false;
    if (list_pop_back(list, &out)) return false;
    if (list_remove_at(list, 0, &out)) return false;
    if (list_remove_value(list, 5)) return false;
    if (out != 99 || list->size != 0) return false;

    if (!list_push_back(list, 10)) return false;
    if (!list_push_back(list, 20)) return false;
    if (!list_push_front(list, 5)) return false;
    list_print(list);
    if (!list_insert_at(list, 1, 7)) return false;
    if (!list_remove_value(list, 10)) return false;
    if (!list_pop_front(list, &out) || out != 5) return false;
    if (!list_pop_back(list, &out) || out != 20) return false;
    if (list_remove_at(list, 3, &out) || out != 20) return false;
    if (!list_remove_at(list, 0, &out) || out != 7) return false;
    if (list->size != 0 || list->head != NULL) return false;

    if (!list_insert_at(list, 0, 2)) return false;
    if (!list_insert_at(list, 0, 1)) return false;
    if (!list_insert_at(list, list->size, 1)) return false;
    if (list_insert_at(list, list->size + 1, 4)) return false;
    if (list_remove_value(list, 8) || list->size != 3) return false;
    if (list_find(list, 1) != 0) return false;
    if (!list_remove_value(list, 1)) return false;
    if (list_find(list, 1) != 1 || list->size != 2) return false;

    list_clear(list);
    list_clear(list);
    if (list->head != NULL || list->size != 0) return false;
    return list_push_front(list, 42);
}

int main(void)
{
    List list;
    list_init(&list);
    bool ok = test_list(&list);
    list_clear(&list);
    if (!ok) {
        puts("List test failed");
        return 1;
    }
    puts("List tests OK");
    return 0;
}
