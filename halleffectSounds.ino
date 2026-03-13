#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

SoftwareSerial DF1_Serial(2, 3);
SoftwareSerial DF2_Serial(2, 5);
SoftwareSerial DF3_Serial(2, 7);

DFRobotDFPlayerMini DF1, DF2, DF3;

const int HALL_1 = 4;
const int HALL_2 = 6;
const int HALL_3 = 8;

const int NUM_TRACKS = 3;

int lastTrack1 = 0, lastTrack2 = 0, lastTrack3 = 0;
bool triggered1 = false, triggered2 = false, triggered3 = false;

// ────────────────────────────────────────
int pickRandom(int last) {
  int track;
  do {
    track = random(1, NUM_TRACKS + 1);
  } while (track == last);
  return track;
}

// ────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(2, INPUT_PULLUP);
  delay(5000);
  randomSeed(analogRead(A0));

  pinMode(HALL_1, INPUT_PULLUP);
  pinMode(HALL_2, INPUT_PULLUP);
  pinMode(HALL_3, INPUT_PULLUP);

  DF1_Serial.begin(9600);
  delay(500);
  if (!DF1.begin(DF1_Serial, false)) {
    Serial.println(F("DF1 Failed!"));
  } else {
    DF1.volume(25);
    Serial.println(F("DF1 Ready!"));
  }
  delay(500);

  DF2_Serial.begin(9600);
  delay(500);
  if (!DF2.begin(DF2_Serial, false)) {
    Serial.println(F("DF2 Failed!"));
  } else {
    DF2.volume(25);
    Serial.println(F("DF2 Ready!"));
  }
  delay(500);

  DF3_Serial.begin(9600);
  delay(500);
  if (!DF3.begin(DF3_Serial, false)) {
    Serial.println(F("DF3 Failed!"));
  } else {
    DF3.volume(25);
    Serial.println(F("DF3 Ready!"));
  }

  Serial.println(F("Ready!"));
}

// ────────────────────────────────────────
void loop() {

  bool currentHall1 = digitalRead(HALL_1);
  bool currentHall2 = digitalRead(HALL_2);
  bool currentHall3 = digitalRead(HALL_3);

  // ── Debug ──
  Serial.print(F("H1:")); Serial.print(currentHall1);
  Serial.print(F(" H2:")); Serial.print(currentHall2);
  Serial.print(F(" H3:")); Serial.println(currentHall3);

  // ── Hall 1 ──
  if (currentHall1 == LOW && !triggered1) {
    triggered1 = true;
    lastTrack1 = pickRandom(lastTrack1);
    Serial.print(F("DF1 playing track "));
    Serial.println(lastTrack1);
    DF1.play(lastTrack1);
  }
  if (currentHall1 == HIGH) triggered1 = false;

  // ── Hall 2 ──
  if (currentHall2 == LOW && !triggered2) {
    triggered2 = true;
    lastTrack2 = pickRandom(lastTrack2);
    Serial.print(F("DF2 playing track "));
    Serial.println(lastTrack2);
    DF2.play(lastTrack2);
  }
  if (currentHall2 == HIGH) triggered2 = false;

  // ── Hall 3 ──
  if (currentHall3 == LOW && !triggered3) {
    triggered3 = true;
    lastTrack3 = pickRandom(lastTrack3);
    Serial.print(F("DF3 playing track "));
    Serial.println(lastTrack3);
    DF3.play(lastTrack3);
  }
  if (currentHall3 == HIGH) triggered3 = false;

  delay(50);
}