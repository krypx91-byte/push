#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int *push(int *arr, size_t size, int value)
{
    if (size >= SIZE_MAX / sizeof(int)) {
        return NULL;
    }

    int *new_arr = malloc((size + 1) * sizeof(int));
    if (new_arr == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < size; i++) {
        new_arr[i] = arr[i];
    }
    new_arr[size] = value;
    free(arr);
    return new_arr;
}

int main(void)
{
    int *arr = NULL;
    size_t size = 0;

    for (int i = 0; i < 1000; i++) {
        int *tmp = push(arr, size, i - 1);
        if (tmp == NULL) {
            free(arr);
            return 1;
        }
        arr = tmp;
        size++;
        if (size <= 3) {
            printf("%d ", arr[size - 1]);
        }
    }
    printf("\n");

    for (int i = 0; i < 1000; i++) {
        if (arr[i] != i - 1) {
            printf("Error at index %d\n", i);
            free(arr);
            return 1;
        }
    }
    free(arr);
    puts("1000 pushes OK");
    return 0;
}
