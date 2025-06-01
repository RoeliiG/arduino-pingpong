#define __DELAY_BACKWARD_COMPATIBLE__
#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include <stdlib.h>
#include <usart.h>
#include <buzzer.h>
#include <leds.h>
#include <display.h>
#include <buttons.h>

// Button pins
#define BUTTON_PIN1 PC1  // Player 1 button (left)
#define BUTTON_PIN2 PC3  // Player 2 button (right)
#define POT_PIN PC0      // Potentiometer for speed control

// Game constants
#define FIELD_WIDTH 40
#define NET_POSITION 20
#define INITIAL_VELOCITY 300
#define HIT_RANGE 5

// Game state
uint8_t ball_position = NET_POSITION;
int8_t ball_direction = 1;  // 1 = right, -1 = left
uint8_t game_started = 0;
uint8_t game_over = 0;
uint16_t velocity = INITIAL_VELOCITY;
uint8_t scores[2] = {0, 0};

void setup() {
    initUSART();
    initDisplay();
    enableAllLeds();
    lightDownAllLeds();
    
    DDRC &= ~((1 << BUTTON_PIN1) | (1 << BUTTON_PIN2));
    PORTC |= (1 << BUTTON_PIN1) | (1 << BUTTON_PIN2);
}


void print_game_field() {
    printf("\r[");
    
    // Left side
    for (uint8_t i = 1; i < NET_POSITION; i++) {
        printf(i == ball_position ? "0" : "-");
    }
    
    printf("|");
    
    // Right side
    for (uint8_t i = NET_POSITION + 1; i < FIELD_WIDTH - 1; i++) {
        printf(i == ball_position ? "0" : "-");
    }
    
    printf("] P1: %d | P2: %d | Speed: %dms | ", scores[0], scores[1], velocity);
    fflush(stdout);
}

void update_velocity() {
    ADMUX = (1 << REFS0) | (0 << MUX0);
    ADCSRA = (1 << ADEN) | (1 << ADSC) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
    while (ADCSRA & (1 << ADSC));
    velocity = 100 + (ADC >> 4);
    writeNumber(velocity);
}

void countdown() {
      for (int i = 4; i > 0; i--) {
        lightUpMultipleLeds((1 << i) - 1);  // Light i LEDs
        writeNumberAndWait(i, 300); 
        buzz(300);
        _delay_ms(300);
        lightDownAllLeds();
        _delay_ms(300);
    }
}

void check_buttons() {
    // Player 1 (left wall) can hit when ball is near left wall
    if (!(PINC & (1 << BUTTON_PIN1))) {
        if (!game_started) {
          countdown();
            game_started = 1;
            ball_direction = 1;  // Serve to the right
            printf("\nGame started! Player 1 serves!\n");
            buzz(100);
        } 
        else if (ball_direction == -1 && ball_position <= HIT_RANGE) {
            ball_direction = 1;
            buzz(100);
            printf(" P1 hit!");
        }
        _delay_ms(300);
    }
    
    // Player 2 (right wall) can hit when ball is near right wall
    if (!(PINC & (1 << BUTTON_PIN2))) {
        if (!game_started) {
          countdown();
            game_started = 1;
            ball_direction = -1;  // Serve to the left
            printf("\nGame started! Player 2 serves!\n");
            buzz(100);
        }
        else if (ball_direction == 1 && ball_position >= (FIELD_WIDTH - 1 - HIT_RANGE)) {
            ball_direction = -1;
            buzz(100);
            printf(" P2 hit!");
        }
        _delay_ms(300);
    }
}

void game_loop() {
    while (!game_over) {
        update_velocity();
        check_buttons();
        
        if (game_started) {
            ball_position += ball_direction;
            
            if (ball_position == 0 || ball_position == FIELD_WIDTH - 1) {
                game_over = 1;
                if (ball_position == 0) scores[1]++;
                else scores[0]++;
                
                printf("\n%s scores!\n", ball_position == 0 ? "Player 2" : "Player 1");
            }
            
            print_game_field();
            // Replace the writeNumber loop with proper display handling
            _delay_ms(velocity);
        } else {
            // Show velocity when waiting to start
            writeNumber(velocity);
        }
    }
    
    // Victory sound
    buzz(200);
    _delay_ms(200);
    buzz(500);
    _delay_ms(200);
    printf("\nGame over! Final: P1 %d - %d P2\n", scores[0], scores[1]);
    
    if (scores[0] > scores[1]) {
        printf("Player 1 wins!\n");
        buzz(500); _delay_ms(100); buzz(500); _delay_ms(100); buzz(500);
         showPlayerAndScore(1, scores[0]);
    } 
    else if (scores[1] > scores[0]) {
        printf("Player 2 wins!\n");
        buzz(300); _delay_ms(50); buzz(300); _delay_ms(50); buzz(700);
          showPlayerAndScore(2, scores[1]);
    }
    else {
        printf("It's a tie!\n");
        buzz(400); _delay_ms(100); buzz(400);
    }
}

void testDisplay() {
    // Test all segments
    for(uint8_t i = 0; i < 12; i++) { // 0-9, P, -
        for(uint8_t seg = 0; seg < 4; seg++) {
            writeNumberToSegment(seg, i);
            _delay_ms(200);
        }
        _delay_ms(500);
        clearDisplay();
    }
    
    // Test all digits simultaneously
    writeNumberToSegment(0, 1);
    writeNumberToSegment(1, 2);
    writeNumberToSegment(2, 3);
    writeNumberToSegment(3, 4);
    _delay_ms(2000);
    clearDisplay();
}

int main() {
     setup();
    
    // First test the display
    printf("Testing display...\n");
    testDisplay();
    printf("Display test complete\n");
    
    // Then proceed with game
    printf("Ping Pong Game\n");
    printf("Controls:\n");
    printf("- Button1 (PC1): Left player\n");
    printf("- Button2 (PC3): Right player\n");
    printf("- Potentiometer: Adjust speed\n");
    printf("Press either button to start...\n");
    
    while (1) {
        game_over = game_started = 0;
        ball_position = NET_POSITION;
        
        game_loop();
        
        printf("\nPress any button to replay\n");
        while ((PINC & (1 << BUTTON_PIN1)) && (PINC & (1 << BUTTON_PIN2)));
        _delay_ms(300);
    }
    
    return 0;
}