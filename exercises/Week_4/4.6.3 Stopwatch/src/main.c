#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/delay.h>
#include "display.h"
#include "usart.h"
#include "buttons.h"


volatile uint8_t seconds = 0;
volatile uint8_t minutes = 0;
volatile uint8_t running = 0;
volatile uint16_t ms_counter = 0;


void initTimer() {
    // Set CTC mode
    TCCR2A = (1 << WGM21);
    // Set prescaler to 64 and start timer
    TCCR2B = (1 << CS22);
    // Set compare value for 1ms 
    OCR2A = 249;
    // Enable compare interrupt
    TIMSK2 = (1 << OCIE2A);
}

// Timer2 compare interrupt (1ms)
ISR(TIMER2_COMPA_vect) {
    if (running) {
        ms_counter++;
        if (ms_counter >= 1000) {  // 1 second elapsed
            ms_counter = 0;
            seconds++;
            if (seconds >= 60) {
                seconds = 0;
                minutes++;
                if (minutes >= 60) {
                    minutes = 0;
                }
            }
        }
    }
}


ISR(PCINT1_vect) {
    
    _delay_ms(20);
    
    if (buttonPushed(1)) {  // Start
        running = 1;
    } 
    else if (buttonPushed(2)) {  // Stop
        running = 0;
    } 
    else if (buttonPushed(3)) {  // Reset
        seconds = 0;
        minutes = 0;
        ms_counter = 0;
    }
}

void updateDisplay() {
    writeNumberToSegment(0, minutes / 10);
    _delay_ms(2);
    writeNumberToSegment(1, minutes % 10);
    _delay_ms(2);
    writeNumberToSegment(2, seconds / 10);
    _delay_ms(2);
    writeNumberToSegment(3, seconds % 10);
    _delay_ms(2);
}

int main() {
    initUSART();
    initDisplay();
    initButtons();
    initTimer();
    
    enableAllButtonInterrupts();
    
    sei();
    
    printf("Stopwatch Ready\n");
    printf("S1:Start  S2:Stop  S3:Reset\n");
    
    while (1) {
        updateDisplay();
        
        static uint8_t last_seconds = 0;
        if (running && (seconds != last_seconds)) {
            printf("%02d:%02d\n", minutes, seconds);
            last_seconds = seconds;
        }
    }
    
    return 0;
}