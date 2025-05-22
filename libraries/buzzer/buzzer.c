    #include "buzzer.h"


    void enableBuzzer() {
        DDRD |= (1 << BUZZER_PIN);  
    }

    void disableBuzzer() {
        DDRD &= ~(1 << BUZZER_PIN);  
        PORTD &= ~(1 << BUZZER_PIN); 
    }


    void buzz(int duration){
        PORTD &= ~(1 << PD3);
        _delay_ms(duration);
        PORTD |= (1 << PD3);
        _delay_ms(duration);

    }



  void playTone(float frequency, uint32_t duration_ms) {
    if (frequency <= 0 || duration_ms <= 0) {
        _delay_ms(duration_ms); // Handle rests or invalid inputs
        return;
    }
    
    // Calculate the period in microseconds
    uint32_t period_us = (uint32_t)(500000.0f / frequency);
    uint32_t duration_us = duration_ms * 1000;
    uint32_t cycles = duration_us / (period_us * 2);
    
    for (uint32_t i = 0; i < cycles; i++) {
        PORTD |= (1 << BUZZER_PIN);  
        _delay_us(period_us);
        PORTD &= ~(1 << BUZZER_PIN); 
        _delay_us(period_us);
    }
}


void playMusic(const float *notes, const uint32_t *durations, uint16_t count) {
    enableBuzzer();
    
    for (uint16_t i = 0; i < count; i++) {
        playTone(notes[i], durations[i]);
        
        // Add a small pause between notes (10% of note duration)
        if (i < count - 1) {
            uint16_t pause = durations[i] / 10;
            if (pause < 5) pause = 5;  // Minimum 5ms pause
            if (pause > 30) pause = 30; // Maximum 30ms pause
            _delay_ms(pause);
        }
    }
    
    disableBuzzer();
}


    // Game sound effects implementations
void playStartSound() {
    float notes[] = {E5, G5, C6};
    uint32_t durations[] = {120, 120, 300};
    playMusic(notes, durations, 3);
}

void playWinSound() {
    float notes[] = {C5, E5, G5, C6, G5, E5, C5};
    uint32_t durations[] = {120, 120, 120, 300, 120, 120, 400};
    playMusic(notes, durations, 7);
}

void playLossSound() {
    float notes[] = {C5, B4, A4, G4, F4, E4, D4, C4};
    uint32_t durations[] = {150, 150, 150, 150, 150, 150, 150, 400};
    playMusic(notes, durations, 8);
}


void testScale() {
    float notes[] = {C4, D4, E4, F4, G4, A4, B4, C5, D5, E5, F5, G5, A5, B5, C6};
    uint32_t durations[] = {200,200,200,200,200,200,200,200,200,200,200,200,200,200,400};
    playMusic(notes, durations, 15);
}