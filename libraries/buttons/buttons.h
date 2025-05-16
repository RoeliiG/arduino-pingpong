#ifndef BUTTON_H
#define BUTTON_H

#include <avr/io.h>
#include <avr/interrupt.h>

#define BUTTON_DDR DDRC
#define BUTTON_PORT PORTC
#define BUTTON_PIN PINC

#define BUTTON_1 PC0
#define BUTTON_2 PC1
#define BUTTON_3 PC2

void enableButton(int button);
int buttonPushed(int button);
int buttonReleased(int button);
void initButtons();

#endif