#include <util/delay.h>
#include <avr/io.h>
#include <usart.h>
 
#define MAX 5
 
void printArray(int *arr) {
  printf("Content of array #1:\n");
  for(int i= 0 ; i < MAX; i++) {
    printf("  Address: %p has value %d\n", arr+i, *(arr+i) );
  }
  printf("Content of array #2:\n");
  for(int i= 0 ; i < MAX; i++) {
    printf("  Address: %p has value %d\n", &arr[i], arr[i] );
  }
}
 
void printStr(char *arr ) {
  printf("Content of array #1:\n");
  for(int i= 0 ; i < MAX; i++) {
    printf("  Address: %p has value %d char %c\n", arr+i, *(arr+i), *(arr+i) );
  }
}
 
int main() //Start of the program
{
  int arr[MAX] = { 1, 2, 3, 4, 5 };
  char str1[MAX] = { 't', 'e', 's', 't', '\0' };
  char str2[] = "test";
  initUSART();
  printArray(arr);
  printStr(str1);
  printStr(str2);
}