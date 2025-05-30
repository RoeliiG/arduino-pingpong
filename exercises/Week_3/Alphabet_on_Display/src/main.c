#include <avr/io.h>
#include <display.h>
#include <util/delay.h>
#include <usart.h>


int main(){
  initDisplay();
  while(0){
  // writeCharToSegment(0,'E');
  // writeCharToSegment(1,'A');
  // writeCharToSegment(2,'S');
  // writeCharToSegment(3,'Y');
  // writeString("EASY");
  }
  writeStringAndWait("Easy",5000);
  clearDisplay();
}