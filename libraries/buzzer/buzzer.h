#ifndef BUZZER_H
#define BUZZER_H
#define __DELAY_BACKWARD_COMPATIBLE__
#include <avr/io.h>
#include <util/delay.h>

#define BUZZER_PIN PD3
//FREQUENCIES OF THE NOTES
#define C4 262
#define D4 294
#define E4 330
#define F4 349
#define G4 392
#define A4 440
#define B4 494
#define C5 523
#define D5 587
#define E5 659
#define F5 698
#define G5 784
#define A5 880
#define B5 988
#define C6 1047
#define REST 0

void enableBuzzer();
void disableBuzzer();
void buzz(int duration);
void playTone(float frequency, uint32_t duration);
void playMusic(const float *notes, const uint32_t *durations, uint16_t count);

// Game sound effects
void playStartSound();    // Simple rising tone
void playWinSound();      // Happy 3-note tune
void playLossSound();     // Sad 3-note tune
void testScale();         // Testing the notes 

#endif