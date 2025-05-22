#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include "usart.h"
#include "leds.h"
#include "buzzer.h"
#include "display.h"
#include "buttons.h"
#define __DELAY_BACKWARD_COMPATIBLE__

// Game configuration
#define INITIAL_DELAY 500  // ms between ball movements (adjusted by potentiometer)
#define NEAR_DISTANCE 5     // How close ball needs to be for button to work
#define MAX_SCORE 5         // Points needed to win

// Game state
typedef struct {
    uint8_t ballPosition;  // 0-10 (0=left edge, 10=right edge)
    int8_t direction;      // 1 for right, -1 for left
    uint8_t scores[2];     // Player 1 and 2 scores
    uint16_t delay;        // Current ball speed
    uint8_t gameActive;    // 1 if game is running
    uint8_t countdown;     // Countdown phase (4-1)
    uint8_t lastButton;    // Last button pressed (for debounce)
} GameState;

volatile GameState game;
volatile uint16_t adcValue = 0;  // For potentiometer reading

// Function prototypes
void initADC();
uint16_t readADC(uint8_t channel);
void updateVelocity();
void startGame();
void updateGame();
void drawGame();
void handleInput();
void playCountdown();
void playVictorySound(uint8_t player);
void showScore();

// Timer1 interrupt for ADC reading
ISR(TIMER1_COMPA_vect) {
    adcValue = readADC(0);  // Read from ADC0 (potentiometer)
}

int main() {
    // Initialize all hardware
    initUSART();
    initADC();
    initButtons();
    initDisplay();
    enableBuzzer();
    enableAllLeds();
    
    // Set up Timer1 for periodic ADC reading (every 100ms)
    TCCR1B |= (1 << WGM12);  // CTC mode
    OCR1A = 15624;           // 100ms at 16MHz/1024 prescaler
    TIMSK1 |= (1 << OCIE1A); // Enable compare interrupt
    TCCR1B |= (1 << CS12) | (1 << CS10); // 1024 prescaler
    
    sei();  // Enable global interrupts
    
    // Game introduction
    printString("Ping Pong Game!\n");
    printString("Adjust speed with potentiometer\n");
    printString("Press any button to start\n");
    
    while (1) {
        updateVelocity();  // Update speed from potentiometer
        
        if (!game.gameActive) {
            // Show current speed setting
            printf("Speed: %d\n", game.delay);
            writeNumber(game.delay);
            
            // Wait for button press to start game
            if (buttonPushed(1) || buttonPushed(2)) {
                startGame();
            }
        } else {
            // Game is active
            if (game.countdown > 0) {
                playCountdown();
            } else {
                drawGame();
                updateGame();
                _delay_ms(game.delay);
            }
        }
        
        handleInput();
    }
    
    return 0;
}

void initADC() {
    ADMUX |= (1 << REFS0);  // AVcc as reference
    ADCSRA |= (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // Enable ADC, prescaler 128
}

uint16_t readADC(uint8_t channel) {
    ADMUX = (ADMUX & 0xF8) | (channel & 0x07); // Set channel
    ADCSRA |= (1 << ADSC);  // Start conversion
    while (ADCSRA & (1 << ADSC)); // Wait for conversion
    return ADC;
}

void updateVelocity() {
    // Map ADC value (0-1023) to delay range (100-1000ms)
    game.delay = 100 + (adcValue / 1.14);  // 1023/900 ≈ 1.14
}

void startGame() {
    // Reset game state
    game.ballPosition = 5;
    game.direction = (buttonPushed(1)) ? 1 : -1;  // Start toward button that was pressed
    game.scores[0] = 0;
    game.scores[1] = 0;
    game.gameActive = 1;
    game.countdown = 4;
    
    // Play start sound (ascending tone)
    for (int i = 200; i < 800; i += 50) {
        playTone(i, 50);
    }
    
    lightDownAllLeds();
}

void playCountdown() {
    // Flash LEDs for countdown
    lightUpMultipleLeds((1 << game.countdown) - 1);
    _delay_ms(500);
    lightDownAllLeds();
    _delay_ms(500);
    
    game.countdown--;
    
    if (game.countdown == 0) {
        // Countdown finished, start game
        lightDownAllLeds();
    }
}

void updateGame() {
    // Move the ball
    game.ballPosition += game.direction;
    
    // Check for edge collision
    if (game.ballPosition == 0 || game.ballPosition == 10) {
        // Player scores
        uint8_t scoringPlayer = (game.ballPosition == 10) ? 0 : 1;
        game.scores[scoringPlayer]++;
        
        // Check for winner
        if (game.scores[scoringPlayer] >= MAX_SCORE) {
            game.gameActive = 0;
            showScore();
            playVictorySound(scoringPlayer);
            return;
        }
        
        // Reset ball
        game.ballPosition = 5;
        game.direction = (game.direction == 1) ? -1 : 1;
        
        // Flash LED for scoring player
        for (uint8_t i = 0; i < 3; i++) {
            lightUpOneLed((scoringPlayer == 0) ? 3 : 0);
            _delay_ms(200);
            lightDownAllLeds();
            _delay_ms(200);
        }
    }
}

void drawGame() {
    // Clear line and move cursor to start
    printString("\r");
    
    // Player 1 side
    printString("P1[");
    for (uint8_t i = 0; i < 20; i++) {
        printString("-");
    }
    printString("]");
    
    // Ball and net
    for (uint8_t i = 0; i < 11; i++) {
        if (i == game.ballPosition) {
            printString("0");
        } else if (i == 5) {
            printString("|");
        } else {
            printString("-");
        }
    }
    
    // Player 2 side
    printString("[");
    for (uint8_t i = 0; i < 20; i++) {
        printString("-");
    }
    printString("]P2");
    
    // Show current speed
    printf(" Speed:%d", game.delay);
}

void handleInput() {
    // Check if buttons are pressed when ball is near
    uint8_t nearPlayer1 = (game.ballPosition >= (5 - NEAR_DISTANCE)) && (game.direction == -1);
    uint8_t nearPlayer2 = (game.ballPosition <= (5 + NEAR_DISTANCE)) && (game.direction == 1);
    
    if (nearPlayer1 && buttonPushed(1) && game.lastButton != 1) {
        game.direction = 1;  // Return ball
        game.lastButton = 1;
        playTone(800, 50);
    } 
    else if (nearPlayer2 && buttonPushed(2) && game.lastButton != 2) {
        game.direction = -1;  // Return ball
        game.lastButton = 2;
        playTone(800, 50);
    } 
    else if (buttonReleased(1)) {
        game.lastButton = 0;
    } 
    else if (buttonReleased(2)) {
        game.lastButton = 0;
    }
    
    // Adjust speed during game
    if (buttonPushed(3)) {
        updateVelocity();
        _delay_ms(200);  // Debounce
    }
}

void playVictorySound(uint8_t player) {
    float notes[] = {523.25, 659.25, 783.99, 1046.50};  // C5, E5, G5, C6
    uint32_t durations[] = {200, 200, 200, 400};
    
    playMusic(notes, durations, 4);
    
    // Player-specific ending
    if (player == 0) {
        playTone(1046.50, 500);  // High C
    } else {
        playTone(523.25, 500);   // Low C
    }
}

void showScore() {
    // Show winner and score on display
    char winnerText[5];
    sprintf(winnerText, "P%d%2d", (game.scores[0] > game.scores[1]) ? 1 : 2, 
            (game.scores[0] > game.scores[1]) ? game.scores[0] : game.scores[1]);
    
    for (uint8_t i = 0; i < 4; i++) {
        writeNumberToSegment(i, winnerText[i] - '0');
    }
    
    // Print to serial
    printf("\nGame Over! Winner: Player %d with %d points\n", 
           (game.scores[0] > game.scores[1]) ? 1 : 2,
           (game.scores[0] > game.scores[1]) ? game.scores[0] : game.scores[1]);
}