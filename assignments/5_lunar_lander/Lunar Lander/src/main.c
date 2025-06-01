#include <avr/interrupt.h>
#include <avr/io.h>
#define __DELAY_BACKWARD_COMPATIBLE__
#include <util/delay.h>
#include "display.h"
#include "usart.h"
#include "buttons.h"
#include "leds.h"
#include "buzzer.h"
#include <stdlib.h>
#include <stdio.h>

#define MULTIPLE 250
volatile int counter = 0;

volatile int distance = 9999;
volatile int fuelReserve = 1500; 
volatile int landed = 0;
volatile double currentSpeed = 100.0;
const double gravity = 1.622;
volatile int burst = 0;
volatile int buttonPressed = 0;

typedef struct {
    int distance;
    double currentSpeed;
    int burst;
    int fuelReserve;
} Log;

Log *logBook = NULL;
int logSize = 0;
int logCapacity = 0;

void initTimer() {
    TCCR2A |= (1 << WGM21);  // CTC mode
    TCCR2B |= (1 << CS22) | (1 << CS21) | (1 << CS20); // Prescaler 1024
    TIMSK2 |= (1 << OCIE2A);  // Enable compare match interrupt
    OCR2A = 156;              // ~10ms interrupt at 16MHz with 1024 prescaler
    sei();                    // Enable global interrupts
}

void updateDisplay() {
    writeNumber(distance);
    
    int fuelPercentage = (fuelReserve * 100) / 1500;
    for (int i = 0; i < 4; i++) {
        if (fuelPercentage > (i * 25)) {
            if (fuelPercentage < ((i + 1) * 25)) {
                static int blinkCounter = 0;
                if (blinkCounter++ > (fuelPercentage - (i * 25))) {
                    lightToggleOneLed(i);
                    blinkCounter = 0;
                }
            } else {
               
                lightUpOneLed(i);
            }
        } else {
          
            lightDownOneLed(i);
        }
    }
}

void crashedSound() {
    playLossSound();
}

void landedSound() {
    playWinSound();
}

void logData() {
    if (logSize >= logCapacity) {
        logCapacity = (logCapacity == 0) ? 10 : logCapacity * 2;
        Log *temp = realloc(logBook, logCapacity * sizeof(Log));
        if (temp) {
            logBook = temp;
        } else {
            return;
        }
    }

    logBook[logSize].distance = distance;
    logBook[logSize].currentSpeed = currentSpeed;
    logBook[logSize].burst = burst;
    logBook[logSize].fuelReserve = fuelReserve;
    logSize++;
}

void showLog() {
    printf("\nLUNAR LANDER LOG\n");
    printf("-----------------------------------------\n");
    printf("Sec | Distance | Speed  | Burst | Fuel\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < logSize; i++) {
        printf("%3d | %7d | %6.1f | %5d | %4d\n",
               i + 1,
               logBook[i].distance,
               logBook[i].currentSpeed,
               logBook[i].burst,
               logBook[i].fuelReserve);
    }
}

ISR(TIMER2_COMPA_vect) {
    counter++;
    
    
    if (counter >= 100) {
        counter = 0;
        
        // Physics update
        currentSpeed += gravity - (burst / 5.0);
        distance -= (int)currentSpeed;
        fuelReserve -= burst;
        burst = 0;
        
      
        if (distance <= 0) {
            distance = 0;
            if (currentSpeed <= 5.0) {
                landed = 1; 
            } else {
                landed = -1;
            }
        }
        
        // Log data
        logData();
    }
    
    
    static int displayCounter = 0;
    if (displayCounter++ >= 10) { 
        displayCounter = 0;
        updateDisplay();
    }
}

ISR(PCINT1_vect) {
    if (buttonPushed(2)) {
        buttonPressed = 1;
    } else {
        buttonPressed = 0;
    }
}

int main() {
   
    initUSART();
    initDisplay();
    initButtons();
    enableAllLeds();
    
   
    enableButtonInterrupt(2);
    PCICR |= (1 << PCIE1);
    PCMSK1 |= (1 << PCINT10);
    
  
    initTimer();
    
    
    logData();
    
    
    playStartSound();
    
    
    while (!landed) {
        
        if (buttonPressed) {
            while (buttonPushed(2) && burst < 50) {
                burst++;
                _delay_ms(20);
            }
        }
        
        
        if (distance <= 0 || fuelReserve <= 0) {
            if (distance <= 0) {
                landed = (currentSpeed <= 5.0) ? 1 : -1;
            } else {
                landed = -1; 
            }
            break;
        }
    }
    
    
    cli(); 
    
   
    clearDisplay();
    if (landed == 1) {
        writeStringAndWait("LAND", 2000);
        landedSound();
    } else {
        writeStringAndWait("CRSH", 2000);
        crashedSound();
    }
    
    
    printf("\nGAME OVER - ");
    if (landed == 1) {
        printf("SUCCESSFUL LANDING!\n");
    } else {
        printf("CRASHED!\n");
    }
    printf("Final speed: %.1f m/s\n", currentSpeed);
    printf("Remaining fuel: %d liters\n", fuelReserve);
    
  
    showLog();
    
   
    if (logBook) {
        free(logBook);
    }
    
    while (1) {} 
    
    return 0;
}