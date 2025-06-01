#include <avr/io.h>
#include <display.h>
#include <util/delay.h>
#include <usart.h>
#include <buttons.h>
#include <string.h>
#include <avr/interrupt.h>

int startNumber = 21;
int maxNumber = 3;
int random;
int currentPlayer;
int stopFlash = 0;
int compMatches = 0;

ISR(PCINT1_vect) {
  if (currentPlayer == 1){
    if (buttonPushed(1)){
        if (maxNumber > 1){
          maxNumber--;
        }
      }

      if (buttonPushed(3)){
        if (maxNumber < 3){
          maxNumber++;
        }
      }

      if (buttonPushed(2) ){
        startNumber-=maxNumber;
        currentPlayer = 0;
        writeStringAndWait("WAIT",1000);
      }
  }

  if (currentPlayer == 0){
    if (buttonPushed(2)){
        if (!stopFlash){
          stopFlash = 1;
          compMatches = (startNumber - 1) %  (maxNumber + 1);
          if (compMatches == 0){
            compMatches = (rand() % 3)+1;
          }
          return;
        }
        _delay_ms(120);
        if (buttonPushed(2)){
          startNumber-=compMatches;
          currentPlayer = 1;
          writeStringAndWait("WAIT",1000);
        }
    }
  }
  
}


void enablePotentiometer(){
    ADMUX |= (1 << REFS0);                                // Set up the reference voltage. We choose 5V as the reference.
    ADMUX &= ~(1 << MUX3  ) & ~(1 << MUX2  ) & ~(1 << MUX1 ) & ~(1 << MUX0 );
                                                          //Set MUX0-3 to zero to read analog input from PC0
                                                          //Default is 0000 so this setting is not really necessary     
    ADCSRA |= (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // Determine the sample rate by setting the division factor to 128.
    ADCSRA |= (1 << ADEN);                                // Enable the ADC
    ADCSRA |= (1 << ADATE);                               // Enable ADC Auto Triggering
    ADCSRB = 0;                                                // Set ADC Auto Trigger Source to Free Running Mode (default)
    ADCSRA |= (1 << ADSC); 
}


void chooseSeed(){
    int initialSeed = ADC;
    
    srand(initialSeed);

    while(1){
      int newSeed = ADC;
      if (initialSeed != newSeed){
        initialSeed = newSeed;
        srand(newSeed);
        random = rand() % 10000;
      }
      writeNumberAndWait(random, 100);
      if (buttonPushed(1) ){
        return;
      } 
    }
}

void endGame(){
  while(1){
  if (currentPlayer == 0 && startNumber == 1){
      writeString("WON");
    }else {
    writeString("LOST");
    }
  }
}

int isGameOver(){
  if (startNumber == 1){
    cli();
    endGame();
    return 1;
  }else return 0;
}

void displayAvailableMatches() {
    while (!(isGameOver())) {
        if (currentPlayer == 0) {
           for (int i = 0; i < 100 / 20; i++) {
            writeNumberToSegment(0, compMatches);
            _delay_ms(5);
            writeCharToSegment(1, 'C');
            _delay_ms(5);
            writeNumberToSegment(2, startNumber / 10);
            _delay_ms(5);
            writeNumberToSegment(3, startNumber % 10);
            _delay_ms(5);
          }
          if (!stopFlash){
            for (int i = 0; i < 100 / 20; i++) {
            writeNumberToSegment(0, compMatches);
            _delay_ms(5);
            writeCharToSegment(1, ' ');
            _delay_ms(5);
            writeNumberToSegment(2, startNumber / 10);
            _delay_ms(5);
            writeNumberToSegment(3, startNumber % 10);
            _delay_ms(5);
            }
          }else {
            for (int i = 0; i < 100 / 20; i++) {
            writeCharToSegment(0, ' ');
            _delay_ms(5);
            writeCharToSegment(1, 'C');
            _delay_ms(5);
            writeNumberToSegment(2, startNumber / 10);
            _delay_ms(5);
            writeNumberToSegment(3, startNumber % 10);
            _delay_ms(5);
          }
        }
          

        } else {
          for (int i = 0; i < 100 / 20; i++) {
            writeNumberToSegment(0, maxNumber);
            _delay_ms(5);
            writeCharToSegment(1, 'P');
            _delay_ms(5);
            writeNumberToSegment(2, startNumber / 10);
            _delay_ms(5);
            writeNumberToSegment(3, startNumber % 10);
            _delay_ms(5);
          }
          for (int i = 0; i < 100 / 20; i++) {
            writeNumberToSegment(0, maxNumber);
            _delay_ms(5);
            writeCharToSegment(1, ' ');
            _delay_ms(5);
            writeNumberToSegment(2, startNumber / 10);
            _delay_ms(5);
            writeNumberToSegment(3, startNumber % 10);
            _delay_ms(5);
          }
      
        }
    }
}

void chooseFirstPlayer(){
  if (random % 2 == 0) {
    currentPlayer = 0;
  } else currentPlayer = 1;
}

int main() {
    enablePotentiometer();
    initUSART();
    initDisplay();
    initButtons();
    enableAllButtonInterrupts();

    chooseSeed();
    chooseFirstPlayer();
    writeStringAndWait("LOAD",1000);
    sei();
    displayAvailableMatches();
    
  }