#include <avr/io.h>
#include <util/delay.h>
#include "buttons.h"
#include "usart.h"
#include "leds.h"


int main(){
while (1) {
    for (int i = 1; i <= 3; ++i) {
        if (buttonPushed(i)) {
            enableAllLeds;
            lightUpAllLeds;
            doSomething(i);
            _delay_ms(300);  
        }
    }
    _delay_ms(50); 
}

return 0;

}
