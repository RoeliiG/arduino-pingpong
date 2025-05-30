#include "buttons.h"
#include "usart.h"
#include <avr/io.h>
#include <util/delay.h>
#include <string.h>
#include <stdlib.h>

size_t total_heap_used = 0;

void writeLinesOnHeap(char sentence[]) {
    size_t len = strlen(sentence) + 1;
    
    char *heap_sentence = (char *)malloc(len);
    
    if (heap_sentence != NULL) {
        strcpy(heap_sentence, sentence);
        
        total_heap_used += len;
        
        printf("\"%s\" is on heap...\n", heap_sentence);
        printf("%u bytes are now occupied on heap...\n", total_heap_used);
        
22        free(heap_sentence);
        heap_sentence = NULL;
    } else {
        printf("Failed to allocate memory on heap!\n");
    }
}

int main() {
    initUSART();
    initButtons();
    
    printf("Bart's Punishment Program\n");
    printf("Press button 1 to begin writing lines...\n");
    
    while (!buttonPushed(1)) {
        _delay_ms(100);
    }
    
    const char sentence[] = "I am not allowed to speak in class.";
    
    for (int i = 1; i <= 100; i++) {
        printf("%d: %s\n", i, sentence);
        writeLinesOnHeap(sentence);
        
        _delay_ms(50);
    }
    
    printf("Punishment complete!\n");
    
    return 0;
}