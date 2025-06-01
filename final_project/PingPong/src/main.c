/*
 * Ping Pong Game for AVR Microcontroller
 * 
 * Features:
 * - Two-player game 
 * - Adjustable ball speed via potentiometer
 * - Sound effects and visual feedback
 * - Best-of-three rounds match system
 */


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

// Game configuration constants
#define FIELD_WIDTH 40          // Width of the playing field
#define NET_POSITION 20         // Center position where the net is
#define HIT_RANGE 5             // Range where players can hit the ball
#define INITIAL_VELOCITY 100    // Initial ball speed (ms delay)
#define MAX_ROUNDS 3            // Best of 3 rounds match

// Hardware pin definitions
#define BUTTON_P1 PC1           // Player 1 button pin
#define BUTTON_P3 PC2           // Player 2 button pin
#define BUTTON_P2 PC3           // Rematch button pin
#define POT_PIN PC0             // Potentiometer pin for speed control

// Game state structure
typedef struct {
    // Gameplay variables
    uint8_t ball_position;      // Current position of the ball (0-39)
    int8_t ball_direction;      // Direction (-1 left, 1 right)
    uint8_t game_active;        // Is game currently active?
    uint16_t velocity;          // Ball speed (delay in ms)
    uint8_t scores[2];          // Player scores [P1, P2]
    uint8_t serving_player;     // Who is serving (0 or 1)
    uint8_t last_button_state;  // Previous button states
    uint8_t can_hit[2];         // Can players hit the ball? [P1, P2]
    uint8_t current_round;      // Current round number
    uint8_t round_scores[2][MAX_ROUNDS]; // Scores per round
    uint8_t last_printed_position; // For optimizing display updates

    // Interrupt-related variables
    volatile uint8_t button1_pressed;  // Player 1 button flag
    volatile uint8_t button2_pressed;  // Rematch button flag
    volatile uint8_t button3_pressed;  // Player 2 button flag
    volatile uint8_t update_game_flag; // Game update flag
    volatile uint16_t game_timer;      // Game timing counter
} GameState;

GameState game; 

/*
 * Timer1 Compare Match A Interrupt
 * Handles game timing and update triggering
 */
ISR(TIMER1_COMPA_vect) {
    if (game.game_active) {
        game.game_timer++;
        if (game.game_timer >= game.velocity) {
            game.game_timer = 0;
            game.update_game_flag = 1; // Set flag to update game state
        }
    }
}

/*
 * Pin Change Interrupt for buttons
 * Detects button presses with debouncing
 */
ISR(PCINT1_vect) {
    _delay_ms(20); // Simple debounce delay
    
    if (buttonPushed(1)) {
        game.button1_pressed = 1; // Player 1 button pressed
    }
    if (buttonPushed(2)) {  
        game.button2_pressed = 1; // Menu/rematch button pressed
    }
    if (buttonPushed(3)) {
        game.button3_pressed = 1; // Player 2 button pressed
    }
}

/*
 * Initialize all hardware components
 */
void initHardware() {
    initUSART();                // Initialize serial communication
    enableAllLeds();            // Set up LED outputs
    lightDownAllLeds();         // Turn off all LEDs
    initDisplay();              // Initialize 7-segment display
    initButtons();              // Set up button inputs
    enableAllButtonInterrupts(); // Enable button interrupts
    
    
    // ADC setup for potentiometer
    ADMUX = (1 << REFS0);  // Use AVcc as reference, ADC0 as input
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // Enable ADC, prescaler 128

    // Timer1 setup for game timing (CTC mode, prescaler 256)
    TCCR1B |= (1 << WGM12); // CTC mode
    TCCR1B |= (1 << CS12);  // Prescaler 256
    OCR1A = 625;            // Compare value for ~10ms interrupt
    TIMSK1 |= (1 << OCIE1A); // Enable compare interrupt

    sei(); // Enable global interrupts
}

/*
 * Update ball velocity based on potentiometer reading
 */
void updateVelocity() {
    static uint16_t last_display_time = 0;
    static uint16_t last_value = 0;
    
    ADCSRA |= (1 << ADSC);          // Start ADC conversion
    while (ADCSRA & (1 << ADSC));   // Wait for conversion
    game.velocity = ADC >> 2;       // Gives range 0-255 (1023/4≈255) for wider speed adjustment
    
    // Only update display every 200ms or when value changes significantly
    if ((game.game_timer - last_display_time > 200) || (abs(game.velocity - last_value) > 3)) {
        writeNumber(game.velocity); // Display speed on 7-segment
        last_value = game.velocity;
        last_display_time = game.game_timer;
    }
}

/*
 * Draw the playing field on the serial console
 */
void drawField() {
    // Only redraw if ball position changed (optimization)
    if (game.ball_position != game.last_printed_position) {
        printf("\r[");
    
        // Draw left side of field (Player 1)
        for (uint8_t i = 0; i < NET_POSITION; i++) {
            if (i == game.ball_position) printf("0"); // Ball
            else if (i >= NET_POSITION - 3) printf(">"); // Player 1 paddle
            else printf("-"); // Empty space
        }

        printf("|"); // Net

        // Draw right side of field (Player 2)
        for (uint8_t i = NET_POSITION + 1; i < FIELD_WIDTH; i++) {
            if (i == game.ball_position) printf("0"); // Ball
            else if (i <= NET_POSITION + 3) printf("<"); // Player 2 paddle
            else printf("-"); // Empty space
        }

        // Display game status information
        printf("] P1:%d P2:%d Rnd:%d/%d Speed: %dms", 
               game.scores[0], game.scores[1],
               game.current_round + 1, MAX_ROUNDS,
               game.velocity);

        fflush(stdout); // Ensure output is displayed immediately
        game.last_printed_position = game.ball_position;
    }
}

/*
 * Display a countdown before starting the game
 */
void countdown() {
    for (uint8_t i = 4; i > 0; i--) {
        playTone(C5, 300); 
        lightUpMultipleLeds((1 << i) - 1); 
        writeNumberAndWait(i,300); 
        _delay_ms(300);
        lightDownAllLeds();
        _delay_ms(300);
    }
    // GO! effect
    playTone(G5, 300);
    lightUpAllLeds();
    writeNumberAndWait(0,200);
    _delay_ms(200);
    lightDownAllLeds();
}

/*
 * Serve the ball to start play
 */
void serveBall() {
    game.ball_position = NET_POSITION;  // Start at net
    game.ball_direction = (game.serving_player == 0) ? 1 : -1; // Direction based on server
    game.last_printed_position = FIELD_WIDTH; // Force field redraw
    printf("\nPlayer %d serves! \n", game.serving_player + 1);
    playTone(E5, 100); // Serve sound
}

/*
 * Check player input and handle button presses
 */
void checkInput() {
    // Player 1 button (PC1)
    if (game.button1_pressed) {
        game.button1_pressed = 0;
        
        if (!game.game_active) {

            game.serving_player = 0;  // Start game with Player 1 serving
            game.game_active = 1;
            countdown();
            serveBall();
        } 
        else if (game.can_hit[0]) {
            game.ball_direction = 1; // Player 1 hits the ball (reverse direction)
            playTone(A4, 100); // Hit sound
        }
    }
    
    // Player 2 button (PC3)
    if (game.button3_pressed) {
        game.button3_pressed = 0;
        
        if (!game.game_active) {
            game.serving_player = 1; // Start game with Player 2 serving
            game.game_active = 1;
            countdown();
            serveBall();
        }
        else if (game.can_hit[1]) {
            game.ball_direction = -1; // Player 2 hits the ball (reverse direction)
            playTone(A4, 100); // Hit sound
        }
    }
    
    // Determine if players can hit the ball (in their hit zones)
    game.can_hit[0] = (game.ball_direction == -1) && 
                     (game.ball_position >= 0) && 
                     (game.ball_position < HIT_RANGE);
    
    game.can_hit[1] = (game.ball_direction == 1) && 
                     (game.ball_position >= FIELD_WIDTH - HIT_RANGE - 1) && 
                     (game.ball_position < FIELD_WIDTH);
}

/*
 * Update game state (ball movement and scoring)
 */
void updateGame() {
    if (!game.game_active) return;

    // Pointer to the scoring player's score
    uint8_t* scorer_score = (game.ball_direction == -1) ? &game.scores[1] : &game.scores[0];
    
    // Move ball in current direction
    game.ball_position += game.ball_direction;

    // Handle scoring when ball reaches either end
    if (game.ball_position == 0 || game.ball_position == FIELD_WIDTH) {
        (*scorer_score)++; // Increment through pointer
        uint8_t scorer = (scorer_score == &game.scores[0]) ? 1 : 2;
        
        // Record score for current round
        game.round_scores[scorer-1][game.current_round] = *scorer_score;
        game.game_active = 0;
        playWinSound(); // Play scoring sound
        showPlayerAndScore(scorer, *scorer_score % 10); // Display on 7-segment
    }
}

/*
 * Display the result of the current round 
 */
void showRoundResult() {
    if (game.round_scores[0][game.current_round] > game.round_scores[1][game.current_round]) {
        printf("\nPlayer 1 wins this round!\n");
    } else {
        printf("\nPlayer 2 wins this round!\n");
    }
    _delay_ms(2000);
}

/*
 * Display the final match results
 */
void showFinalResult() {
    uint8_t p1_wins = 0, p2_wins = 0;
    
    // Count wins for each player
    for (uint8_t i = 0; i < MAX_ROUNDS; i++) {
        if (game.round_scores[0][i] > game.round_scores[1][i]) p1_wins++;
        else if (game.round_scores[1][i] > game.round_scores[0][i]) p2_wins++;
    }
    
    // Display final results
    printf("\nFINAL RESULTS:\n");
    printf("Player 1: %d rounds\n", p1_wins);
    printf("Player 2: %d rounds\n", p2_wins);
    
    // Determine and display match winner
    if (p1_wins > p2_wins) {
        printf("\nPLAYER 1 WINS THE MATCH!\n");
    } 
    else if (p2_wins > p1_wins) {
        printf("\nPLAYER 2 WINS THE MATCH!\n");
    }
    else {
        printf("\nMATCH ENDS IN A DRAW!\n");
    }
    
    displaySweepText("GAME OVER", 1, 300); // Display animation
    playWinSound(); // Victory sound
    ledAnimation(); // LED celebration
    _delay_ms(4000);
}

/*
 * Main game loop
 */
int main() {
    initHardware(); 
    playStartSound(); 
    displaySweepText("PING PONG GAME", 1, 300); // Show welcome message
    
    // Display game instructions
    printf("\n~~~~~~~~~~ Ping Pong Game ~~~~~~~~~~\n");
    printf("Controls:\n");
    printf("- Player 1 (Left Button) \n");
    printf("- Player 2 (Right Button)\n");
    printf("- Potentiometer: Adjust the ball speed\n");
    printf("- Best of %d Wins!\n",MAX_ROUNDS);
    drawField(); // Initial field draw

    // Main game loop
    while (1) {
        // Reset match state for new game
        game.scores[0] = game.scores[1] = 0;
        game.current_round = 0;
        
        // Clear round scores
        for (uint8_t i = 0; i < MAX_ROUNDS; i++) {
            game.round_scores[0][i] = game.round_scores[1][i] = 0;
        }

        // Play all rounds in the match
        while (game.current_round < MAX_ROUNDS) {
            // Round setup 
            game.ball_position = NET_POSITION;
            game.ball_direction = 0;
            game.game_active = 0;
            game.velocity = INITIAL_VELOCITY;
            game.can_hit[0] = game.can_hit[1] = 0;
            game.last_printed_position = FIELD_WIDTH;
            game.button1_pressed = game.button3_pressed = 0;
            game.update_game_flag = 0;
            game.game_timer = 0;
            
            printf("\n\nRound %d", game.current_round + 1);
            printf("\nPress button to serve...\n");

            // Wait for serve (either player)
            while (!game.game_active) {
                updateVelocity(); // Check speed setting
                checkInput();    // Check for button presses
                _delay_ms(20);  // Small delay to reduce CPU usage
            }
            
            // Main gameplay loop (while round is active)
            while (game.game_active) {
                updateVelocity(); // Update speed setting
                checkInput();    // Check player input
                             
                if (game.update_game_flag) {
                    game.update_game_flag = 0;
                    updateGame(); // Update ball position and check scoring
                    drawField();  // Redraw playing field
                }
            }
            
            // Round ended - show result
            showRoundResult();
            game.current_round++; // Advance to next round
        }
        
        // Match ended - show final results
        showFinalResult();
        printf("\nPress BUTTON 2 (PC2) to start new match...\n");
        lightUpAllLeds(); // Visual prompt for rematch

        // Wait for rematch button press
        while (1) {
            if (game.button2_pressed) {  
                game.button2_pressed = 0;  
                displaySweepText("REMATCH", 1, 300); // Show rematch message
            
                _delay_ms(50); 
                while (buttonPushed(2)) { 
                    _delay_ms(50); 
                }
                _delay_ms(300);
                lightDownAllLeds();
                break; 
            }
            _delay_ms(10);
        }
    }
    return 0;
}