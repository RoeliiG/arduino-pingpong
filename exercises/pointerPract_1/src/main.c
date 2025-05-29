#include <avr/io.h>
#include <usart.h>
#include <util/delay.h>
#include <string.h>

#define MAX 5
#define SEVENFOLD(x) (x * 7)


void printArray(int arr[]) {
    printString("Content of array:\n");
    for (int i = 0; i < MAX; i++) {
        printString("  Address: ");
        printHexByte((uint8_t)((uint16_t)&arr[i] >> 8));
        printHexByte((uint8_t)((uint16_t)&arr[i]));
        printString(" has value: ");
        printByte(arr[i]);
        printString("\n");
    }
}

void makeArray(int arr[]) {
    for (int i = 0; i < MAX; i++) {
        arr[i] = SEVENFOLD(i);
    }
}



int main() {
    initUSART();
    
    int array[MAX] = {0};
    
    printArray(array);
    
    makeArray(array);
    
    printArray(array);
    
    return 0;
}