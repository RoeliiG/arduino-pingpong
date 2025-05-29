#include <avr/io.h>
#include <avr/interrupt.h>
#include "buttons.h"
#include "leds.h"

volatile uint8_t ledStates = 0;

ISR(PCINT1_vect) {
    if (buttonPushed(1)) {
        ledStates ^= (1 << 0);  // Toggle LED 0
    }
    if (buttonPushed(2)) {
        ledStates ^= (1 << 1);  // Toggle LED 1
    }
    if (buttonPushed(3)) {
        ledStates ^= (1 << 2);  // Toggle LED 2
    }
    _delay_ms(50); 
}

int main(void) {
    initButtons();
    enableAllLeds();
    lightDownAllLeds();
    enableAllButtonInterrupts();
    sei();

    while (1) {
        if (ledStates & (1 << 0)) lightToggleOneLed(0);
        else lightDownOneLed(0);
        
        if (ledStates & (1 << 1)) lightToggleOneLed(1);
        else lightDownOneLed(1);
        
        if (ledStates & (1 << 2)) lightToggleOneLed(2);
        else lightDownOneLed(2);
        
        _delay_ms(500); 
    }
    return 0;
}