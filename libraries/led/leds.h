#include <avr/io.h>
#include <util/delay.h>


void enableOneLed(int);

void enableMultipleLeds(uint8_t); 

void enableAllLeds ();

void lightUpOneLed(int); 

void lightUpMultipleLeds (uint8_t);

void lightUpAllLeds (); 

void lightDownOneLed(int); 

void lightDownMultipleLeds (uint8_t);

void lightDownAllLeds (); 

void lightToggleOneLed(int);

void ledAnimation();