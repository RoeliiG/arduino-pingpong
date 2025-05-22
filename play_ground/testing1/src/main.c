#include <avr/io.h>
#include <leds.h>
#include <util/delay.h>


int main(){
DDRD |= ( 1 << PD3 );
    for (uint32_t time = 0; time < 5000000; time += 1912) { 
//5 seconds is 5000000 microseconds
    PORTD &= ~(1 << PD3);
    _delay_us(956);//wait for half the period
    PORTD |= (1 << PD3);//turn the buzzer off
    _delay_us(956);//wait for the other half of the period
}

    return 0;
}
