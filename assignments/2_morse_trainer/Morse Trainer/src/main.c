#define __DELAY_BACKWARD_COMPATIBLE__
#include "buttons.h"
#include "leds.h"
#include "usart.h"
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include <stdlib.h>

#define DOT_DURATION 300
#define DASH_DURATION (DOT_DURATION * 3)
#define SYMBOL_GAP (DOT_DURATION)
#define LETTER_GAP (DOT_DURATION * 3)
#define WORD_GAP (DOT_DURATION * 7)

// Morse code patterns (1=short, 2=long, 0=end)
const uint8_t morseCodes[26][5] = {
    {1, 2, 0},      // A
    {2, 1, 1, 1, 0}, // B
    {2, 1, 2, 1, 0}, // C
    {2, 1, 1, 0},    // D
    {1, 0},          // E
    {1, 1, 2, 1, 0}, // F
    {2, 2, 1, 0},    // G
    {1, 1, 1, 1, 0}, // H
    {1, 1, 0},       // I
    {1, 2, 2, 2, 0}, // J
    {2, 1, 2, 0},    // K
    {1, 2, 1, 1, 0}, // L
    {2, 2, 0},       // M
    {2, 1, 0},       // N
    {2, 2, 2, 0},    // O
    {1, 2, 2, 1, 0}, // P
    {2, 2, 1, 2, 0}, // Q
    {1, 2, 1, 0},    // R
    {1, 1, 1, 0},    // S
    {2, 0},          // T
    {1, 1, 2, 0},    // U
    {1, 1, 1, 2, 0}, // V
    {1, 2, 2, 0},    // W
    {2, 1, 1, 2, 0}, // X
    {2, 1, 2, 2, 0}, // Y
    {2, 2, 1, 1, 0}  // Z
};

const char letters[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

uint8_t buttonPressed = 0;



void countdown() {
    lightUpAllLeds();
    _delay_ms(1000);
    
    for (int i = 4; i > 0; i--) {
        printf("%d...\n", i);
        lightDownOneLed(i);
        _delay_ms(500);
    }
    lightDownAllLeds();
    printf("Go!\n");
    _delay_ms(3000);

}


void showMorseCode(uint8_t letterIndex) {
    const uint8_t *code = morseCodes[letterIndex];
    printf("Playing Morse for %c: ", letters[letterIndex]);
    
    for (uint8_t i = 0; i < 5; i++) {
        uint8_t symbol = code[i];
        if (symbol == 0) break;
        
        printf("%s", symbol == 1 ? "." : "-");
        
        lightUpAllLeds();
        _delay_ms(symbol == 1 ? DOT_DURATION : DASH_DURATION);
        lightDownAllLeds();
        
        if (code[i+1] != 0) {
            _delay_ms(SYMBOL_GAP);
        }
    }
    
  
    _delay_ms(LETTER_GAP);
    printf("\n");
}

uint8_t getButtonPress() {
    printf("Press button 1, 2, or 3 to answer...\n");
    
    while (1) {
        if (buttonPushed(1)) {
            while (buttonPushed(1)); 
            printf("You selected: 1\n");
            return 1;
        }
        if (buttonPushed(2)) {
            while (buttonPushed(2)); 
            printf("You selected: 2\n");
            return 2;
        }
        if (buttonPushed(3)) {
            while (buttonPushed(3)); 
            printf("You selected: 3\n");
            return 3;
        }
    }
}

void ledDance() {
    // Knight Rider style animation
    for (uint8_t i = 0; i < 10; i++) {
       
        for (uint8_t j = 0; j < 4; j++) {
            lightUpOneLed(j);
            _delay_ms(100);
            lightDownOneLed(j);
        }
        
        
        for (int8_t j = 3; j >= 0; j--) {
            lightUpOneLed(j);
            _delay_ms(100);
            lightDownOneLed(j);
        }
    }
    
    for (uint8_t i = 0; i < 20; i++) {
        lightUpMultipleLeds(0b0001 << (i % 4));
        _delay_ms(50);
        lightDownAllLeds();
        _delay_ms(50);
    }
    
    lightDownAllLeds();
}


void showScore(uint8_t score) {
    lightDownAllLeds();
    for (uint8_t i = 0; i < score; i++) {
        lightUpOneLed(i);
        _delay_ms(500);
    }
    _delay_ms(2000);
    lightDownAllLeds();
}


int main() {
    initUSART();
    initButtons();
    enableAllLeds();
    
    printf("\nMorse Code Trainer\n");
    printf("Get ready! Starting in...\n");
    
    countdown();
    
    uint8_t score = 0;
    
    for (uint8_t round = 0; round < 5; round++) {
        // Select a random letter (simplified to sequential for demo)
        uint8_t letterIndex = round % 26;
        
        printf("\nRound %d: ", round + 1);
        
        showMorseCode(letterIndex);
        
        printf("\nWhat letter was this?\n");
        _delay_ms(1500);
        
        // Display multiple choice options
        uint8_t options[3];
        options[0] = letterIndex; // Correct answer
        options[1] = (letterIndex + 5) % 26; // Wrong answer 1
        options[2] = (letterIndex + 10) % 26; // Wrong answer 2
        
        // Shuffle options (simplified rotation for demo)
        if (round % 2) {
            uint8_t temp = options[0];
            options[0] = options[1];
            options[1] = options[2];
            options[2] = temp;
        }
        
        printf("1: %c  2: %c  3: %c\n", 
               letters[options[0]], 
               letters[options[1]], 
               letters[options[2]]);
        
        // Get user input
        uint8_t selected = getButtonPress();
        
        // Check answer
        if (selected == 0) {
            // No button pressed (shouldn't happen)
            continue;
        }
        
        if (options[selected-1] == letterIndex) {
            score++;
            printf("Correct! ");
        } else {
            printf("Wrong! ");
        }
        
        printf("The answer was %c\n", letters[letterIndex]);
        printf("Current score: %d/5\n", score);
    }
    

    showScore(score);
    
    printf("\nTraining complete! Final score: %d/5\n", score);
    printf("Enjoy the light show!\n");
    ledDance();
    
    return 0;
}