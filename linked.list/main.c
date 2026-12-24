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

void list_clear(List *list)
{
    while (list->head != NULL) {
        Node *first = list->head;
        list->head = first->next;
        free(first);
    }
    list->size = 0;
}

bool list_push_front(List *list, int value)
{
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        return false;
    }
    node->value = value;
    node->next = list->head;
    list->head = node;
    list->size++;
    return true;
}

bool list_insert_at(List *list, size_t index, int value)
{
    if (index > list->size) {
        return false;
    }
    if (index == 0) {
        return list_push_front(list, value);
    }

    Node *prev = list->head;
    for (size_t i = 1; i < index; i++) {
        prev = prev->next;
    }

    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        return false;
    }
    node->value = value;
    node->next = prev->next;
    prev->next = node;
    list->size++;
    return true;
}

bool list_push_back(List *list, int value)
{
    return list_insert_at(list, list->size, value);
}

bool list_pop_front(List *list, int *out)
{
    if (list->head == NULL || out == NULL) {
        return false;
    }
    Node *first = list->head;
    *out = first->value;
    list->head = first->next;
    free(first);
    list->size--;
    return true;
}

bool list_remove_at(List *list, size_t index, int *out)
{
    if (index >= list->size || out == NULL) {
        return false;
    }
    if (index == 0) {
        return list_pop_front(list, out);
    }

    Node *prev = list->head;
    for (size_t i = 1; i < index; i++) {
        prev = prev->next;
    }
    Node *node = prev->next;
    *out = node->value;
    prev->next = node->next;
    free(node);
    list->size--;
    return true;
}

bool list_pop_back(List *list, int *out)
{
    if (list->size == 0) {
        return false;
    }
    return list_remove_at(list, list->size - 1, out);
}

bool list_remove_value(List *list, int value)
{
    Node *node = list->head;
    size_t index = 0;
    while (node != NULL) {
        if (node->value == value) {
            int removed;
            return list_remove_at(list, index, &removed);
        }
        node = node->next;
        index++;
    }
    return false;
}

int list_find(const List *list, int value)
{
    int index = 0;
    Node *node = list->head;
    while (node != NULL) {
        if (node->value == value) {
            return index;
        }
        node = node->next;
        index++;
    }
    return -1;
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

int main(void)
{
    List list;
    int out = 99;
    list_init(&list);

    if (list_pop_front(&list, &out) || list_pop_back(&list, &out) ||
        list_remove_at(&list, 0, &out) || list_remove_value(&list, 5) ||
        out != 99 || list.size != 0) {
        goto failed;
    }

    if (!list_push_back(&list, 10) || !list_push_back(&list, 20) ||
        !list_push_front(&list, 5)) {
        goto failed;
    }
    list_print(&list);

    if (!list_insert_at(&list, 1, 7) || !list_remove_value(&list, 10) ||
        !list_pop_front(&list, &out) || out != 5 ||
        !list_pop_back(&list, &out) || out != 20 ||
        list_remove_at(&list, 3, &out) || out != 20 || list.size != 1) {
        goto failed;
    }
    if (!list_remove_at(&list, 0, &out) || out != 7 || list.head != NULL) {
        goto failed;
    }

    if (!list_insert_at(&list, 0, 2) || !list_insert_at(&list, 0, 1) ||
        !list_insert_at(&list, list.size, 1) ||
        list_insert_at(&list, list.size + 1, 4) || list.size != 3 ||
        list_find(&list, 1) != 0 || list_remove_value(&list, 8) ||
        !list_remove_value(&list, 1) || list_find(&list, 1) != 1 ||
        list_find(&list, 8) != -1 || list.size != 2) {
        goto failed;
    }

    list_clear(&list);
    list_clear(&list);
    if (list.head != NULL || list.size != 0 || !list_push_front(&list, 42)) {
        goto failed;
    }
    list_clear(&list);
    puts("List tests OK");
    return 0;

failed:
    list_clear(&list);
    puts("List test failed");
    return 1;
}
