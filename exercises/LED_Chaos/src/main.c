#define __DELAY_BACKWARD_COMPATIBLE__
#include <avr/io.h>
#include <util/delay.h>
#include <leds.h>
#include <stdlib.h>  

void initialize() {
    enableAllLeds();  
    lightDownAllLeds();  
    srand(0);  
}

int main(void) {
    initialize();
    
    while(1) {

        uint8_t random_leds = rand() % 16;
        uint16_t random_delay = (rand() % 900) + 100;
        
        lightUpMultipleLeds(random_leds);
        _delay_ms(random_delay);
        
        lightDownMultipleLeds(random_leds);
        _delay_ms(random_delay);
    }
    
    return 0;
}