#include <avr/io.h>
#include <avr/interrupt.h>
#include <potentio.h>
#include <display.h>
#include <buttons.h>
#include <buzzer.h>
#include <util/delay.h>

int playing = 0;

ISR(PCINT1_vect){
    _delay_ms(50); //debounce
    if(buttonPushed(1)){
        if (playing != 1){
            playing = 1;
        }else{
            playing = 0;
        }
    }
   
}

int main() {
  initButtons();
  enablePotentiometer();
  initDisplay();
  enableBuzzer();
    
    sei();

    while(1){
       writeNumberAndWait(ADC, 100); 
       if(playing == 1){
        playTone(ADC, 500);
       }
    }
  }