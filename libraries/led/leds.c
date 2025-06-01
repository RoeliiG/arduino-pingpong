#define __DELAY_BACKWARD_COMPATIBLE__  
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
    PORTB &= ~(mask << 2);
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


void dimLed(int lednumber, int percentage, int duration){

    if(lednumber >= 0 &&lednumber <4 ){
      enableOneLed(lednumber);
    }

    int dimPeriod = (percentage * 10) / 100;
    int offPeriod = 10 - dimPeriod;

    for (int i = 0; i < duration / 10; i++) {
        lightUpOneLed(lednumber);
        _delay_ms(dimPeriod);
        lightDownOneLed(lednumber);
        _delay_ms(offPeriod);
    }
}

void fadeInLed (int led, int duration){
      if (led < 0 || led >= 4) return;
      int brightnessSteps = 20;
      int timePerStep = duration / brightnessSteps;
      for (int i = 0; i <= 100; i += (100 / brightnessSteps)) {
          dimLed(led, i, timePerStep);
      }
}

void fadeOutLed(int lednumber, int duration){
    if (lednumber < 0 || lednumber >= 4) return;
    int brightnessSteps = 100;
    int timePerStep = duration / brightnessSteps;
    for (int i = 100; i >= 0; i -= (100 / brightnessSteps)) {
        dimLed(lednumber, i, timePerStep);
    }

}

void ledAnimation() {
    // LED scanning pattern
    for (uint8_t cycles = 0; cycles < 10; cycles++) {
        // Left to right sweep
        for (uint8_t led = 0; led < 4; led++) {
            lightUpOneLed(led);
            _delay_ms(50);
            lightDownOneLed(led);
        }
        
        // Right to left sweep
        for (int8_t led = 3; led >= 0; led--) {
            lightUpOneLed(led);
            _delay_ms(50);
            lightDownOneLed(led);
        }
    }
    
    // Celebration blinking
    for (uint8_t flashes = 0; flashes < 20; flashes++) {
        lightUpMultipleLeds(0b0001 << (flashes % 4));
        _delay_ms(50);
        lightDownAllLeds();
        _delay_ms(50);
    }
    
    lightDownAllLeds();
}