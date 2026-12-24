#include <stdio.h>
#include <stdlib.h>

int *push(int *arr, int size, int value) {
  int *new_arr = malloc((size +1) * sizeof(int));
  if (new_arr == NULL){
    return NULL;
  }
  for (int i = 0; i < size; i++){
    new_arr[i]  = arr[i];
  }
  new_arr[size] = value;
   return new_arr;
}
int main(void){
  int arr[4] = {7, 15, 23, 45};
  int *result = push(arr, 4, 100);
    if (result == NULL){
      return 1;
 }
 for (int i = 0; i < 5; i++){
    printf("%d " , result[i]);
 }
 printf ("\n");
 free(result);
    return 0;
}