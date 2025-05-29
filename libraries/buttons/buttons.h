#ifndef BUTTON_H
#define BUTTON_H

#include <avr/io.h>
#include <avr/interrupt.h>

#define BUTTON_DDR DDRC
#define BUTTON_PORT PORTC
#define BUTTON_PIN PINC
#define BUTTON_PCMSK PCMSK1
#define BUTTON_PCICR PCIE1

#define BUTTON_1 PC1
#define BUTTON_2 PC2
#define BUTTON_3 PC3

void enableButton(int button);
int buttonPushed(int button);
int buttonReleased(int button);
void initButtons();
void enableButtonInterrupt(int button);
void enableAllButtonInterrupts();

#endif