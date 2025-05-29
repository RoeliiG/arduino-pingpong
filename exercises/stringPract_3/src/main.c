#include <avr/io.h>
#include <usart.h>
#include <string.h>


// In the main declare an array of 7 strings of 10 characters and put the names of your friends in it. Preferably as follows:
// char names[MAX][10] = {"Moe", "Larry", "Curly", ...};
// Create a function printFirstLetters, which prints the 7 first letters of the names on one line.
// Create a function printLastLetters, which prints the 7 last letters of the names on one line.
// Write a function searchShortestName, which returns the alphabetically smallest name. The call from the main is done as follows:
// char* smallest = searchShortestName(names);
// Print this name in the main.

#define MAX 7
#define NAME_LENGTH 10


void printFirstLetters(char names[MAX][NAME_LENGTH]) {
    printString("First letters: ");
    for (int i = 0; i < MAX; i++) {
        transmitByte(names[i][0]);
    }
    printString("\n");
}

void printLastLetters(char names[MAX][NAME_LENGTH]) {
    printString("Last letters: ");
    for (int i = 0; i < MAX; i++) {
        int len = strlen(names[i]);
        if (len > 0) {
            transmitByte(names[i][len-1]);
        }
    }
    printString("\n");
}

char* searchShortestName(char names[MAX][NAME_LENGTH]) {
    char* shortest = names[0];
    size_t shortest_len = strlen(names[0]);
    
    for (int i = 1; i < MAX; i++) {
        size_t current_len = strlen(names[i]);
        if (current_len < shortest_len) {
            shortest = names[i];
            shortest_len = current_len;
        }
    }
    return shortest;
}

int main() {
    initUSART();
    
    char names[MAX][NAME_LENGTH] = {"Moe", "Larry", "John", "Andu", "Sanja", "Roeli", "Joe"};
     
    printFirstLetters(names);
    printLastLetters(names);
    
    char* smallest = searchShortestName(names);
    printString("Shortest = ");
    printString(smallest);
    printString("\n");
    
    return 0;
}