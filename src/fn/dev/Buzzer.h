// FlyghtEdge — Buzzer: beeps, alarms and tunes, on an active or a passive buzzer.
//
//   fn::Buzzer horn(12);                                  // active module (it makes its own tone)
//   fn::Buzzer horn(12, "horn", "Horn").passive();        // passive element (it needs a frequency)
//   void setup() { ...; dev.use(horn); dev.begin(); }
//
//   horn.beep();                        // one short beep
//   horn.beep(80, 120, 3);              // three beeps: 80 ms on, 120 ms off
//   horn.play("HappyBday:d=4,o=5,b=125:8c5,8c5,d5,c5,f5,2e5,8c5,8c5,d5,c5,g5,2f5");
//   horn.stop();
//
// A melody is written in RTTTL, the Nokia ringtone format, so a tune can be pasted from anywhere,
// typed into the dashboard, sent over MQTT or set from a flow. Notes are stepped from loop(), so a
// song of any length never blocks and can be stopped at any time. An active buzzer ignores the
// tones and plays the rhythm.
//
// The dashboard gets a Beep button, a Stop button and a text field for the melody; the pin is moved
// from the card like every other device.
#pragma once

#include "../ui/Ui.h"
#include "Pins.h"

namespace fn {

class Buzzer : public Module, public PinDevice {
public:
  // `id` and `title` must outlive the object (string literals). `id` is at most 15 characters.
  explicit Buzzer(int pin, const char* id = "buzzer", const char* title = "Buzzer")
      : pin_(pin), def_(pin), id_(id), title_(title) {}

  Buzzer& passive(bool on = true) { passive_ = on; return *this; }   // needs a tone, can play notes
  Buzzer& activeLow(bool on = true) { low_ = on; return *this; }     // sounds when the pin is low
  Buzzer& tone(uint16_t hz) { hz_ = hz; return *this; }              // default tone of a passive buzzer
  Buzzer& volume(uint8_t percent);                                   // passive only, default 50
  Buzzer& page(const char* name) { pageName_ = name; return *this; }
  Buzzer& maxPlayMs(uint32_t ms) { maxMs_ = ms; return *this; }      // a stuck tune stops by itself

  // `times` 0 = until stop(). `hz` 0 = the default tone (passive) or just on (active).
  void beep(uint16_t onMs = 120, uint16_t offMs = 0, uint16_t times = 1, uint16_t hz = 0);
  bool play(const String& rtttl);        // false when the melody cannot be read; nothing sounds
  void stop();
  bool playing() const { return mode_ != Mode::Idle; }
  const String& melody() const { return song_; }

  const char* id() const override { return id_; }
  const char* title() const override { return title_; }
  const char* deps() const override { return "ui"; }
  bool begin(App& app) override;
  void loop(uint32_t now) override;
  Health health() const override;
  void describe(JsonRef out) const override;

  const char* pinDeviceId() const override { return id_; }
  const char* pinDeviceTitle() const override { return title_; }
  bool pinsDriveLoad() const override { return true; }
  void pinSlots(std::vector<PinSlot>& out) const override;
  void pinApply(const std::vector<int>& pins) override;

private:
  enum class Mode : uint8_t { Idle, Beeping, Singing };

  bool attach();
  void sound(uint16_t hz);               // hz 0 = silence
  void startNote(uint32_t begin, uint32_t due, const pure::RtttlNote& n);
  void flowBlocks();
  void widgets();

  int pin_, def_;
  const char* id_;
  const char* title_;
  String pageName_ = "Buzzer";
  Ui* ui_ = nullptr;
  bool passive_ = false, low_ = false, ok_ = false;
  uint8_t vol_ = 50;
  uint16_t hz_ = 2000;
  uint32_t maxMs_ = 5UL * 60000;

  Mode mode_ = Mode::Idle;
  uint32_t startedAt_ = 0, noteAt_ = 0, restAt_ = 0;   // noteAt_: next note is due; restAt_: this one goes quiet
  uint16_t onMs_ = 0, offMs_ = 0, times_ = 0, cycleHz_ = 0;
  bool wasOn_ = false, resting_ = false;
  String song_;
  pure::RtttlSong cursor_;
};

}  // namespace fn
