#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "leds.h"
#include "buttons.h"

#define LED1 PB2
#define LED2 PB3
#define LED3 PB4
#define LED4 PB5
#define BUTTON1 PC1
#define BUTTON2 PC2

volatile uint8_t isr_active = 0;
volatile uint8_t main_led_state = 0;


ISR(PCINT1_vect) {

    // Button S1 handling
       if ( bit_is_clear( BUTTON_PIN, BUTTON1 )){
        _delay_us( 1000 );
        
        if ( bit_is_clear( BUTTON_PIN, BUTTON1 ))
        {
            lightDownAllLeds();
            
            lightUpMultipleLeds(0b0110);  
            _delay_ms(5000);
            lightDownAllLeds(); 
            _delay_ms(5000);
        }
    }
    
    // Button S2 handling
    if (bit_is_clear(BUTTON_PIN, BUTTON2)) {
        _delay_us(1000); 

        if (bit_is_clear(BUTTON_PIN, BUTTON2)) {
            uint8_t saved_isr = isr_active;
            isr_active = 1;
            
            // Save current state of D2
            uint8_t d2_state = PORTB & (1 << LED2);
            
            
            for (uint8_t i = 0; i < 7; i++) {
                lightUpOneLed(LED2);
                _delay_ms(500);
                lightDownOneLed(LED2);
                _delay_ms(500);
            }
            
            // Restore D2 to previous state
            if (d2_state) lightUpOneLed(LED2);
            isr_active = saved_isr;
        }
    }
}

int main(void) {

    enableAllLeds();
    lightDownAllLeds();
    initButtons();
    
    enableButtonInterrupt(1);
    enableButtonInterrupt(2);
    sei();
    
    while (1) {
        if (!isr_active) {
             lightUpOneLed(LED1);
            lightUpOneLed(LED2) ;
            _delay_ms(2000);
            lightDownOneLed(LED1);   
            lightDownOneLed(LED2);  
            _delay_ms(2000);
        }
    }
    return 0;
}