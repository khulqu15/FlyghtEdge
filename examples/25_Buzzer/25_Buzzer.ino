// FlyghtEdge — 25 Buzzer: beeps, alarms and tunes, on an active or a passive buzzer.
//
// Two kinds of buzzer exist and they are not interchangeable:
//   * an ACTIVE buzzer makes its own tone. It only knows on and off, so it beeps a rhythm.
//   * a PASSIVE buzzer (a piezo element) needs a frequency, so it can play notes and melodies.
// If yours sounds when you touch it to 3.3 V and GND, it is active; if it only clicks, it is passive.
//
// Melodies are written in RTTTL, the Nokia ringtone format, so a tune can be pasted from anywhere,
// typed into the dashboard card, sent over MQTT or started from a flow. Notes are stepped from
// loop(), so nothing ever blocks and Stop works in the middle of a song.
//
// Open the dashboard, then:  Devices > Buzzer   (Beep, Stop, and the melody field)
//                            Devices > Flows    (Beep / Play melody / Buzzer stop blocks)
//
// Wiring:   buzzer + -> BUZZER pin, buzzer - -> GND. A passive element wants a resistor (100 R) in
//           series; a loud active buzzer above ~25 mA wants a transistor rather than the pin.
// Status: compiled for ESP32-S3; not yet run on a board.
// Tools > Partition Scheme: "No FS 4MB (2MB APP x2)" or use the partitions.csv here.

#include <FlyghtEdge.h>

// License key (API_KEY). Put it in a secrets.h next to this sketch, kept out of
// version control:   #define FN_LICENSE_KEY "fnk_live_..."
// Without a key the app runs in evaluation mode: everything on, 30 min per boot.
#if __has_include("secrets.h")
#include "secrets.h"
#else
#define FN_LICENSE_KEY ""
#endif

constexpr int BUZZER = 12;      // any output pin; move it later from the card menu
constexpr int BUTTON = 0;       // the BOOT button, to try a tune without a phone

fn::Device dev("buzzer-lab");
fn::Buzzer buzzer(BUZZER);      // add .passive() for a piezo element

// A few tunes to start from. Thousands more are a search for "RTTTL" away.
const char* kHappyBirthday =
    "HappyBday:d=4,o=5,b=125:8c5,8c5,d5,c5,f5,2e5,8c5,8c5,d5,c5,g5,2f5,8c5,8c5,c6,a5,f5,e5,d5,8a#5,8a#5,a5,f5,g5,2f5";
const char* kAlarm = "Alarm:d=8,o=6,b=200:c,p,c,p,c,p,2p";

void setup() {
  Serial.begin(115200);

  buzzer.passive()              // comment this line out for an active buzzer
      .volume(60)
      .tone(2300)               // the beep tone of a passive buzzer
      .page("Buzzer");

  dev.license(FN_LICENSE_KEY);
  dev.page("Buzzer")
      .button("song", "Happy birthday", [] { buzzer.play(kHappyBirthday); }).icon("music")
      .button("alarm", "Alarm", [] { buzzer.play(kAlarm); }).icon("siren")
      .button("three", "Three beeps", [] { buzzer.beep(80, 120, 3); }).icon("bell");

  pinMode(BUTTON, INPUT_PULLUP);
  dev.use(buzzer);
  dev.begin();
}

void loop() {
  dev.loop();

  // The BOOT button plays the tune, so the board can be tried with no phone at hand.
  static bool was = true;
  const bool now = digitalRead(BUTTON);
  if (was && !now) buzzer.play(kHappyBirthday);
  was = now;
}
