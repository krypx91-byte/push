#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int *push(int *arr, size_t size, int value) {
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

int main(void) {
  int values[1000] = {7, 15, 23, 45, 100};
  for (int i = 5; i < 1000; i++) {
    values[i] = i - 500;
  }

  int *arr = NULL;
  size_t size = 0;
  for (int i = 0; i < 1000; i++) {
    int *result = push(arr, size, values[i]);
    if (result == NULL) {
      free(arr);
      return 1;
    }
    arr = result;
    size++;
  }

  for (size_t i = 0; i < size; i++) {
    if (arr[i] != values[i]) {
      free(arr);
      return 1;
    }
  }
  for (int i = 0; i < 5; i++) {
    printf("%d ", arr[i]);
  }
  printf("\n");
  free(arr);
  return 0;
}
