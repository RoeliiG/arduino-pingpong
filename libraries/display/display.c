#include "display.h"

#include <avr/io.h>
#include <util/delay.h>

#define SPACE 0xFF

/* Segment byte maps for numbers 0 to 9 */
const uint8_t SEGMENT_MAP[] = {
    0xC0, // 0
    0xF9, // 1
    0xA4, // 2
    0xB0, // 3
    0x99, // 4
    0x92, // 5
    0x82, // 6
    0xF8, // 7
    0X80, // 8
    0X90, // 9
    0x8C, // P (added at index 10)
     0xBF, // - (added hyphen/dash)

};

/* Byte maps to select digit 1 to 4 */
const uint8_t SEGMENT_SELECT[] = {0xF1, 0xF2, 0xF4, 0xF8};

const uint8_t ALPHABET_MAP[] = {0x88, 0x83, 0xC6, 0xA1, 0x86, 0x8E, 0xC2,
                                0x89, 0xCF, 0xE1, 0x8A, 0xC7, 0xEA, 0xC8,
                                0xC0, 0x8C, 0x4A, 0xCC, 0x92, 0x87, 0xC1,
                                0xC1, 0xD5, 0x89, 0x91, 0xA4};



void initDisplay() {
  sbi(DDRD, LATCH_DIO);
  sbi(DDRD, CLK_DIO);
  sbi(DDRB, DATA_DIO);
  clearDisplay();
}

// loop through seven segments of LED display and shift the correct bits in the
// data register
void shift(uint8_t val, uint8_t bitorder) {
  uint8_t bit;

  for (uint8_t i = 0; i < NUMBER_OF_SEGMENTS; i++) {
    if (bitorder == LSBFIRST) {
      bit = !!(val & (1 << i));
    } else {
      bit = !!(val & (1 << (7 - i)));
    }
    // write bit to register
    if (bit == HIGH)
      sbi(PORTB, DATA_DIO);
    else
      cbi(PORTB, DATA_DIO);

    // Trigger the clock pin so the display updates
    sbi(PORTD, CLK_DIO);
    cbi(PORTD, CLK_DIO);
  }
}

//Writes a digit to a certain segment. Segment 0 is the leftmost.
void writeNumberToSegment(uint8_t segment, uint8_t value) {
  if (segment > 3) return; // Only 4 segments available
  
  cbi(PORTD, LATCH_DIO);
  shift(SEGMENT_MAP[value], MSBFIRST);
  shift(SEGMENT_SELECT[segment], MSBFIRST);
  sbi(PORTD, LATCH_DIO);
}

//Writes a nuber between 0 and 9999 to the display. To be used in a loop...
void writeNumber(int number) {
  
  if (number < 0 || number > 9999) {
    clearDisplay();
    return;
  }
    // Display each digit with proper multiplexing
  writeNumberToSegment(0, number / 1000);
  _delay_ms(2);
  writeNumberToSegment(1, (number / 100) % 10);
  _delay_ms(2);
  writeNumberToSegment(2, (number / 10) % 10);
  _delay_ms(2);
  writeNumberToSegment(3, number % 10);
  _delay_ms(2);
  clearDisplay();
}


//Writes a number between 0 and 9999 to the display and makes sure that it stays there a certain number of millisecs.
//Note: the timing is approximate; the amount of time writeNumberToSegment takes is not accounted for...
void writeNumberAndWait(int number, int delay_ms) {
  if (number < 0 || number > 9999) {
    clearDisplay();
    return;
  }

  uint32_t iterations = delay_ms / 10;
  for (uint32_t i = 0; i < iterations; i++) {
    writeNumber(number);
  }
}



void clearDisplay() {
  cbi(PORTD, LATCH_DIO);
  shift(0xFF, MSBFIRST); // Turn off all segments
  shift(0x00, MSBFIRST); // Deselect all digits
  sbi(PORTD, LATCH_DIO);
}


void showPlayerAndScore(uint8_t player, uint8_t score) {
    // Show for approximately 2 seconds (100 iterations × 20ms)
    for (int i = 0; i < 200; i++) {
        // Display pattern: P 1 - score
        writeNumberToSegment(0, 10);      // 'P'
        _delay_ms(2);
        writeNumberToSegment(1, player);  // '1' or '2'
        _delay_ms(2);
        writeNumberToSegment(2, 11);      // '-' 
        _delay_ms(2);
        writeNumberToSegment(3, score);   // score (0-9)
        _delay_ms(2);
        clearDisplay();
    }
} 

void writeCharToSegment(uint8_t segment, char letter){
    if (letter == '0') {
      return;
    }
    
    if (letter > '0' && letter <= '9') {
        writeNumberToSegment(segment, letter - '0');
        return;
    }
    if (letter >= 'a' && letter <= 'z') {
          letter -= 32;
      }

    uint8_t value;

    if (letter >= 'A' && letter <= 'Y') {
        value = ALPHABET_MAP[letter - 'A'];
    } else {
        value = SPACE;
    }

    cbi(PORTD, LATCH_DIO);
    shift(value, MSBFIRST);
    shift(SEGMENT_SELECT[segment], MSBFIRST);
    sbi(PORTD, LATCH_DIO);
}

void writeString(char* string){
  for (int i = 0; i < 4; i++)
  {
    writeCharToSegment(i,*(string + i));
  }
}

void writeStringAndWait(char* string, int delay){
  for (int i = 0; i < delay / 20; i++) {
      writeCharToSegment(0, *(string + 0));
      _delay_ms(5);
      writeCharToSegment(1, *(string + 1));
      _delay_ms(5);
      writeCharToSegment(2, *(string + 2));
      _delay_ms(5);
      writeCharToSegment(3, *(string + 3));
      _delay_ms(5);
    }
}

void clearCharDisplay(){
  for (int i = 0; i < 4; i++)
  {
    writeCharToSegment(i,' ');
  }
}


void displaySweepText(const char* text, uint8_t repeats, uint16_t speed_ms) {
 uint8_t text_len = 0;
    while (text[text_len] != '\0') text_len++;
  
    // Add 4 spaces at the beginning and end for smoother entry/exit
    char padded_text[text_len + 8];
    memset(padded_text, ' ', 4);
    strcpy(padded_text + 4, text);
    memset(padded_text + 4 + text_len, ' ', 4);
    text_len += 8; 
    
    uint16_t frames_per_position = speed_ms / 20; // 20ms per frame
    
    for (uint8_t r = 0; r < repeats; r++) {
        for (int offset = 0; offset <= text_len - 4; offset++) {
            for (uint16_t frame = 0; frame < frames_per_position; frame++) {
                for (uint8_t seg = 0; seg < 4; seg++) {
                    writeCharToSegment(seg, padded_text[offset + seg]);
                    _delay_ms(4); 
                }
            }
        }
    }
    clearDisplay();
}