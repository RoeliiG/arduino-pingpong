#include "leds.h"


int main() {
    enableAllLeds(); 
    
    while (1) {
      
        for (int i = 0; i < 4; i++) {
            dimLed(i, 25, 1000);  
            dimLed(i, 50, 1000);  
            dimLed(i, 75, 1000);  
            dimLed(i, 100, 1000); 
        }
        
        //fading in all LEDs
        for (int i = 0; i < 4; i++) {
            fadeInLed(i, 2000); 
        }
        
        //fading out all LEDs
        for (int i = 0; i < 4; i++) {
            fadeOutLed(i, 2000);
        }
        
        //combined fade in/out
        for (int i = 0; i < 4; i++) {
            fadeInLed(i, 1000);
            fadeOutLed(i, 1000);
        }
    }
    
    return 0;
}