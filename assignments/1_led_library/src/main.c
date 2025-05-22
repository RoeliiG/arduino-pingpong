#include <util/delay.h>
#include <avr/io.h>
#include <usart.h>
#include <leds.h>


int main(){
  initUSART();
  printf ("Testing led library functions\n");
  enableAllLeds();
  while(1){
    printf ("Turning led 1 on\n");
    lightUpAllLeds();
    _delay_ms(1000);
     printf ("Turning led 1 off\n");
     lightDownAllLeds();
    _delay_ms(1000);
  }
  return 0;
}