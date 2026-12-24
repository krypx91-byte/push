#include <stdio.h>
#include <stdlib.h>

int *push(int *arr, size_t size, int value) {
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

int main(void) {
  int *arr = NULL;
  size_t size = 0;

  for (int i = 0; i < 1000; i++) {
    int *tmp = push(arr, size, i - 5);
    if (tmp == NULL) {
      free(arr);
      return 1;
    }
    arr = tmp;
    size++;
  }

  for (int i = 0; i < 1000; i++) {
    if (arr[i] != i - 5) {
      printf("Error\n");
      free(arr);
      return 1;
    }
  }

  printf("OK, size: %zu\n", size);
  free(arr);
  return 0;
}
