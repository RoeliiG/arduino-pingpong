#include <avr/io.h>
#include <usart.h>
#define __DELAY_BACKWARD_COMPATIBLE__
#include <util/delay.h>
#include <buzzer.h>



int main()
{

playStartSound();
_delay_ms(1000);

playWinSound();
_delay_ms(1000);
playLossSound();
_delay_ms(1000);

testScale();


return 0;
}