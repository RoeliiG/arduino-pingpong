#include <avr/io.h>
#include <util/delay.h>
#include <display.h>

int numberToDisplay[4] = {4,30,200,1000};

int main(){
  initDisplay();
  while(1){
    writeNumberAndWait((numberToDisplay[0]+numberToDisplay[1]+numberToDisplay[2]+numberToDisplay[3]),1000);
    for (int i = 0; i < 4; i++) {
    int power = 1;
      for (int j = 0; j < i; ++j) power *= 10;
      numberToDisplay[i] += power;
      if (numberToDisplay[i] / (power*10) == 1){
        numberToDisplay[i] %= 10;
      }
    }
  }
}