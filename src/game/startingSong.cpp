#include "./startingSong.h"
#include "./config.h"
#include "../hardware/buzzer.h"
#include <Arduino.h>
#include <avr/pgmspace.h>

const int notes[] PROGMEM = {392, 494, 587, 784, 659, 523, 392, 0};
const unsigned long durations[] PROGMEM = {120, 100, 100, 180,
                                           100, 100, 250, 1200};

const uint8_t NOTE_COUNT = sizeof(notes) / sizeof(notes[0]);

uint8_t currentNote = 0;
unsigned long noteStarted = 0;

void startingSong(void) {
    if (currentNote != 0 && !songPlaying) {
        currentNote = 0;
    }

    if (currentNote == 0 && !songPlaying) {
        noteStarted = millis();
        int note = pgm_read_word(&notes[0]);
        if (note > 0) {
            tone(BZR_PIN, note);
        }
        songPlaying = true;
        return;
    }

    unsigned long duration = pgm_read_dword(&durations[currentNote]);

    if (songPlaying && (millis() - noteStarted > duration)) {
        currentNote++;
        noteStarted = millis();

        if (currentNote >= NOTE_COUNT) {
            songPlaying = false;
            currentNote = 0;
            noTone(BZR_PIN);
            return;
        }

        int note = pgm_read_word(&notes[currentNote]);
        if (note == 0) {
            noTone(BZR_PIN);
        } else {
            tone(BZR_PIN, note);
        }
    }
}
