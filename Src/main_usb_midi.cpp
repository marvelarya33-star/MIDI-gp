#include <Arduino.h>
#include <USBComposite.h>

// USB MIDI tunggal untuk STM32F103C8 Blue Pill.
USBMIDI midi;

const uint8_t testNotes[] = {60, 64, 67, 72};
const uint8_t noteCount = sizeof(testNotes) / sizeof(testNotes[0]);

void setup() {
    // Memulai USB MIDI.
    midi.begin();

    // Tunggu sampai perangkat USB siap dikenali host.
    while (!USBComposite) {
        delay(10);
    }
}

void loop() {
    // Kirim empat nada uji secara bergantian.
    for (uint8_t i = 0; i < noteCount; i++) {
        midi.sendNoteOn(0, testNotes[i], 100);
        delay(250);

        midi.sendNoteOff(0, testNotes[i], 0);
        delay(500);
    }

    delay(1000);
}
