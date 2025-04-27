#include <avr/io.h>
#include <util/delay.h>


void enableAllLeds() {
    DDRB = 0b00111100;
}

void enableOneLed(int index) {
    if (index >= 0 && index < 4) {
        DDRB |= (1 << (PB2 + index));
    }
}

void enableMultipleLeds(uint8_t mask) {
    DDRB |= (mask << 2);
}


void lightUpOneLed(int index) {
    if (index >= 0 && index < 4) {
        PORTB &= ~(1 << (PB2 + index));
    }
}

void lightUpMultipleLeds(uint8_t mask) {
    PORTB &= (mask << 2);
}

void lightUpAllLeds() {
    PORTB = 0x00;
}

void lightDownOneLed(int index) {
    if (index >= 0 && index < 4) {
        PORTB |= (1 << (PB2 + index));
    }
}

void lightDownMultipleLeds(uint8_t mask) {
    PORTB = (mask << 2);
}

void lightDownAllLeds() {
    PORTB = 0b00111100;
}

void lightToggleOneLed(int index) {
    if (index >= 0 && index < 4) {
        PORTB ^= (1 << (PB2 + index));
    }
}

