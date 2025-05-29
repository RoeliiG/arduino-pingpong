#include <stdio.h>

//Complete the function arrchar2 to print the requested character. 
// The result should be the same as for arrchar1 function.

char arr[] = { 'H', 'e', 'l', 'l', 'o', ' ', 'W', 'o', 'r', 'l', 'd', '!', '\0' };

void arrchar1(char *arr, int pos) {
    printf("[%d]: %c\n", pos, arr[pos]);
}

void arrchar2(char *arr, int pos) {
    printf("[%d]: %c\n", pos, *(arr + pos));
}

int main() {
    printf("size of arr: %d\n", (int) sizeof(arr));
    arrchar1(arr, 6);
    arrchar2(arr, 6);
    return 0;
}