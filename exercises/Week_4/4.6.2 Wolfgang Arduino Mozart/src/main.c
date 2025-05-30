#define __DELAY_BACKWARD_COMPATIBLE__
#include <avr/io.h>
#include <avr/interrupt.h>
#include <buzzer.h>
#include <potentio.h>
#include <buttons.h>
#include <leds.h>
#include <util/delay.h>
#include <string.h>
#include <usart.h>
#include <stdlib.h>

typedef struct {
    float frequency;     
    uint16_t duration;
} NOTE;

typedef struct {
    char* name;            
    NOTE** notes;          
    int length;       
} SONG;

const float notes[] = {
    C4, D4, E4, F4, G4, A4, B4,
    C5, D5, E5, F5, G5, A5, B5, C6,
    REST
};

int durationOptions[] = {1000, 500, 250};

void playNote(NOTE* note)
{
  if (note->frequency == 0){
    _delay_ms(note->duration);
    return;
  }
   uint32_t periodInMicro = ( uint32_t ) ( 1000000 / note->frequency ); //Calculate the period in microsecs from the freq
   uint32_t durationInMicro = note->duration * 1000; //We express duration in microsecs
   for ( uint32_t time = 0; time < durationInMicro; time += periodInMicro ) //See tutorial on Music for more info!
    {
    PORTD &= ~( 1 << PD3 ); //turn the buzzer on
    _delay_us( periodInMicro / 2 ); //Wait for the half of the period
    PORTD |= ( 1 << PD3 ); //Turn the buzzer off
    _delay_us( periodInMicro / 2 ); //Wait again for half of the period
    }
}

SONG* generateSong(char* name, uint16_t length){
  SONG* song = malloc(sizeof(SONG));

  song->length = length;

  song->name = malloc(strlen(name) + 1);

  strcpy(song->name, name);

  song->notes = malloc(length * sizeof(*song->notes));

  for (int i = 0; i < length; i++)
  {
    NOTE* note = malloc(sizeof(NOTE));
    note->frequency = notes[rand() % 19];              
    note->duration = durationOptions[rand() % 3];             
    song->notes[i] = note;
  }
       
  return song;
}

void playSong(SONG* song) {
    for (int i = 0; i < song->length; i++) {
        playNote(song->notes[i]);
    }
}

int main(void) {
  initUSART();
  enableBuzzer();
  enableButton(1);
  enableOneLed(3);
  int counter = 0;

  while(1){
    while (1){
      lightToggleOneLed(3);
      _delay_ms(250);
      counter++;
      if (buttonPushed(1)){
        srand(counter); 
        lightDownOneLed(3);
        break;
      }
    }

    SONG* mySong = generateSong("Random", 10);

    for (int i = 0; i < 4; i++) {
        playSong(mySong);
    }
  }
}