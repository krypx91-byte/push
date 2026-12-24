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

    for (int i = 1; i <= 3; i++) {
        int *tmp = push(arr, size, i * 10);
        if (tmp == NULL) {
            free(arr);
            return 1;
        }
        arr = tmp;
        size++;
    }

    for (size_t i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    free(arr);

    // Check each push, including the first two, zero and negative values.
    arr = NULL;
    size = 0;
    for (int i = 0; i < 1000; i++) {
        int *tmp = push(arr, size, i - 500);
        if (tmp == NULL) {
            free(arr);
            return 1;
        }
        arr = tmp;
        size++;
        for (int j = 0; j <= i; j++) {
            if (arr[j] != j - 500) {
                free(arr);
                return 1;
            }
        }
    }
    free(arr);
    puts("1000 pushes OK");
    return 0;
}
