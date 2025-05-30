#include <avr/io.h>
#include <util/delay.h>

#define POT_PIN PC0    // A0 - Potentiometer
#define LED_PIN PB2    // D10 - LED (OC1B)

void initPWM() {
    // Timer1 Fast PWM, 10-bit, Phase Correct, Inverted
    TCCR1A = (1 << COM1B1) | (1 << COM1B0) |  // Inverted PWM (active low)
             (1 << WGM11);                     // Mode 10 (Phase correct PWM)
    TCCR1B = (1 << WGM13) |                    // Continue Mode 10
             (1 << CS10);                      // No prescaling
    ICR1 = 1023;                               // TOP value for 10-bit
    DDRB |= (1 << LED_PIN);                    // Set PB2 as output
    OCR1B = 1023;                              // Start with LED off
}

void initADC() {
    ADMUX = (1 << REFS0) |                     // AVCC reference
            (0 << MUX3) | (0 << MUX2) |        // ADC0 input (PC0)
            (0 << MUX1) | (0 << MUX0);
    ADCSRA = (1 << ADEN) |                     // Enable ADC
             (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // 128 prescaler
}

uint16_t readADC() {
    ADCSRA |= (1 << ADSC);                     // Start conversion
    while (ADCSRA & (1 << ADSC));              // Wait for completion
    return ADC;                                // Return 10-bit result
}

void initUSART() {
    UBRR0H = 0;
    UBRR0L = 103;                              // 9600 baud at 16MHz
    UCSR0B = (1 << TXEN0);                     // Enable transmitter
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);    // 8-bit data
}

void print(const char *str) {
    while (*str) {
        while (!(UCSR0A & (1 << UDRE0)));
        UDR0 = *str++;
    }
}

void printNumber(uint16_t num) {
    char buffer[5];
    uint8_t i = 0;
    
    do {
        buffer[i++] = num % 10 + '0';
        num /= 10;
    } while (num > 0 && i < sizeof(buffer));
    
    while (i > 0) {
        while (!(UCSR0A & (1 << UDRE0)));
        UDR0 = buffer[--i];
    }
}

int main(void) {
    initPWM();
    initADC();
    initUSART();
    
    print("VMA209 PWM LED Control\n");
    print("Pot=0: Full ON | Pot=1023: Full OFF\n");
    
    while (1) {
        uint16_t potValue = readADC();
        
        // Inverted PWM for active-low LED:
        // 0% duty = always HIGH (LED OFF)
        // 100% duty = always LOW (LED ON)
        OCR1B = potValue;  // Direct mapping
        
        // Debug output
        print("PWM: ");
        printNumber(OCR1B);
        print("/1023\n");
        
        _delay_ms(50);
    }
}