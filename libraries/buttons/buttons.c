#include "buttons.h"
#include <util/delay.h>
#include <avr/io.h>

void initButtons() {
    BUTTON_DDR &= ~((1 << BUTTON_1) | (1 << BUTTON_2) | (1 << BUTTON_3));
    BUTTON_PORT |= (1 << BUTTON_1) | (1 << BUTTON_2) | (1 << BUTTON_3);
}

void enableButton(int button) {
    switch (button) {
        case 1:
            BUTTON_DDR &= ~(1 << BUTTON_1);
            BUTTON_PORT |= (1 << BUTTON_1);
            break;
        case 2:
            BUTTON_DDR &= ~(1 << BUTTON_2);
            BUTTON_PORT |= (1 << BUTTON_2);
            break;
        case 3:
            BUTTON_DDR &= ~(1 << BUTTON_3);
            BUTTON_PORT |= (1 << BUTTON_3);
            break;
    }
}

void enableButtonInterrupt(int button) {
    switch (button) {
        case 1:
            BUTTON_PCMSK |= (1 << PCINT9);  // PC1 
            break;
        case 2:
            BUTTON_PCMSK |= (1 << PCINT10); // PC2 
            break;
        case 3:
            BUTTON_PCMSK |= (1 << PCINT11); // PC3 
            break;
    }
    PCICR |= (1 << BUTTON_PCICR);
}

void enableAllButtonInterrupts() {
    BUTTON_PCMSK |= (1 << PCINT9) | (1 << PCINT10) | (1 << PCINT11);  // Updated
    PCICR |= (1 << BUTTON_PCICR);
}

int buttonPushed(int button) {
    switch (button) {
        case 1: return !(BUTTON_PIN & (1 << BUTTON_1));
        case 2: return !(BUTTON_PIN & (1 << BUTTON_2));
        case 3: return !(BUTTON_PIN & (1 << BUTTON_3));
        default: return 0;
    }
}

int buttonReleased(int button) {
    switch (button) {
        case 1: return (BUTTON_PIN & (1 << BUTTON_1));
        case 2: return (BUTTON_PIN & (1 << BUTTON_2));
        case 3: return (BUTTON_PIN & (1 << BUTTON_3));
        default: return 0;
    }
}