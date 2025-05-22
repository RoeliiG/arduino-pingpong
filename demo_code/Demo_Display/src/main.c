#include <util/delay.h>
#include <avr/io.h>
#include <usart.h>
#include <display.h>


int main()
{
    initDisplay();
    int current_sequence = 1234;  // Starting sequence
    
    while(1) {
        // Display current sequence for 1 second
        writeNumberAndWait(current_sequence, 1000);
        
        // Calculate next sequence
        current_sequence = (current_sequence % 1000) * 10 + ((current_sequence / 1000 + 1) % 10);
    }
    
    return 0;
}