#include <avr/io.h>
#include <util/delay.h>

#define POT_PIN PC0    // A0 - Potentiometer
#define BUZZER_PIN PD3 // D3 - Buzzer (OC2B)

void initPWM() {
    // Timer2 Fast PWM, non-inverted on OC2B (PD3)
    TCCR2A = (1 << COM2B1) | (1 << WGM21) | (1 << WGM20); // Fast PWM, non-inverted
    TCCR2B = (1 << CS20);  // No prescaling
    DDRD |= (1 << BUZZER_PIN); // Set PD3 as output
    OCR2B = 0; // Start silent
}

void initADC() {
    ADMUX = (1 << REFS0) | (0 << MUX3) | (0 << MUX2) | 
            (0 << MUX1) | (0 << MUX0); // AVCC ref, ADC0
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // 128 prescaler
}

uint16_t readADC() {
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC));
    return ADC;
}

void initUSART() {
    UBRR0H = 0;
    UBRR0L = 103; // 9600 baud
    UCSR0B = (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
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
    
    print("VMA209 Buzzer Control\n");
    print("Pot controls volume/frequency\n");
    
    uint16_t potValue;
    uint8_t frequency = 0;
    
    while (1) {
        potValue = readADC();
        
        // Map potentiometer to both frequency and volume
        frequency = (potValue >> 2); // 0-255
        
        // Change frequency by adjusting PWM duty cycle dynamically
        OCR2B = frequency;
        
        // For tone effect, we can also toggle between two frequencies
        if (potValue > 512) {
            // High frequency beep
            _delay_ms(1);
            OCR2B = 0; // Brief silence
            _delay_ms(1);
            OCR2B = frequency;
        }
        
        print("Buzzer: ");
        printNumber(frequency);
        print("\n");
        
        _delay_ms(100);
    }
}

