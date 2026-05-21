
/*
  SMART STREET LIGHT - ESP32 FINAL VERSION
  LDR • PIR • HC-SR04 • Relay • MOSFET PWM
*/

#include <Arduino.h>

// ---------------- PIN CONFIG ----------------
#define LDR_PIN       32
#define PIR_PIN       19
#define TRIG_PIN      5
#define ECHO_PIN      18
#define RELAY_PIN     26
#define MOSFET_PIN    14

// ---------------- PWM CONFIG ----------------
#define PWM_FREQ      5000
#define PWM_RES       8   // 0–255

// ---------------- DISTANCE LEVELS ----------------
#define DIST_CLOSE_CM   80
#define DIST_MEDIUM_CM  200
#define DIST_FAR_CM     400

// ---------------- BRIGHTNESS LEVELS ----------------
#define BR_FULL   255
#define BR_HIGH   200
#define BR_MED    130
#define BR_DIM    50
#define BR_OFF    0

// ---------------- TIMING ----------------
#define MOTION_HOLD_MS  10000
#define FADE_STEP       8
#define FADE_DELAY_MS   5
#define LOOP_DELAY_MS   150

// ---------------- VARIABLES ----------------
int curBright = 0;
int tgtBright = 0;
bool isNight = false;
unsigned long lastMotion = 0;
unsigned long lastFade = 0;

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println("\n=== SMART STREET LIGHT STARTED ===");

  pinMode(LDR_PIN, INPUT);
  pinMode(PIR_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);

  // PWM attach (ESP32 v3.x)
  ledcAttach(MOSFET_PIN, PWM_FREQ, PWM_RES);

  // Relay OFF initially (ACTIVE LOW)
  digitalWrite(RELAY_PIN, HIGH);

  // Start with DIM brightness
  curBright = BR_DIM;
  tgtBright = BR_DIM;
  ledcWrite(MOSFET_PIN, curBright);
}

// ---------------- MAIN LOOP ----------------
void loop() {

  //  Day/Night Detection (debounced)
  static bool lastState = false;
  bool current = digitalRead(LDR_PIN);

  if (current != lastState) {
    delay(50);
    current = digitalRead(LDR_PIN);
  }

  isNight = (current == HIGH);
  lastState = current;

  // DAY MODE
  if (!isNight) {
    setTarget(BR_OFF);
    digitalWrite(RELAY_PIN, HIGH); // OFF
    smoothFade();

    Serial.println("DAY MODE");
    delay(LOOP_DELAY_MS);
    return;
  }

  // NIGHT MODE
  digitalWrite(RELAY_PIN, LOW); // ON

  // Ensure DIM at start of night
  if (curBright == BR_OFF) {
    curBright = BR_DIM;
    tgtBright = BR_DIM;
  }

  bool motion = digitalRead(PIR_PIN);

  if (motion) {
    lastMotion = millis();

    long dist = readDistance();
    int bright = distanceToBrightness(dist);

    setTarget(bright);

    Serial.print("Motion | Dist: ");
    Serial.print(dist);
    Serial.print(" cm | Bright: ");
    Serial.println(bright);
  } 
  else {
    if (millis() - lastMotion > MOTION_HOLD_MS) {
      setTarget(BR_DIM);
      Serial.println("No motion → DIM");
    }
  }

  smoothFade();

  // Debug brightness
  Serial.print("Brightness: ");
  Serial.println(curBright);

  delay(LOOP_DELAY_MS);
}

// ---------------- FUNCTIONS ----------------

void setTarget(int val) {
  tgtBright = constrain(val, 0, 255);
}

void smoothFade() {
  if (millis() - lastFade < FADE_DELAY_MS) return;
  lastFade = millis();

  if (curBright == tgtBright) return;

  if (curBright < tgtBright) curBright += FADE_STEP;
  else curBright -= FADE_STEP;

  curBright = constrain(curBright, 0, 255);

  // Ensure LED is visible at low brightness
  int output = (curBright < 20 && curBright > 0) ? 20 : curBright;

  ledcWrite(MOSFET_PIN, output);
}

long readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(4);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) return 0;

  return duration * 0.034 / 2;
}

int distanceToBrightness(long cm) {
  if (cm == 0 || cm > DIST_FAR_CM) return BR_DIM;
  if (cm <= DIST_CLOSE_CM) return BR_FULL;
  if (cm <= DIST_MEDIUM_CM) return BR_HIGH;
  return BR_MED;
}
