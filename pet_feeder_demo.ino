#include <Wire.h>
#include <RTClib.h>

RTC_DS3231 rtc;

// ── Pin definitions ──────────────────────────────────────────
const int TRIG_PIN   = 2;
const int ECHO_PIN   = 4;
const int BUTTON_PIN = 7;
const int BUZZER_PIN = 8;
const int LED_PIN    = 9;

// ── Detection settings ───────────────────────────────────────
const int   DETECT_CM   = 20;   // trigger if pet is within 20cm of bowl
const float ALERT_HOURS = 6; // trigger if pet hasn't eaten for 6 hours 

// ── State ────────────────────────────────────────────────────
DateTime lastFeedingTime;
bool alertActive = false;

enum MotionState { IDLE, TIMING, COOLDOWN };
static MotionState   motionState    = IDLE;
static unsigned long motionStartTime = 0;
static unsigned long cooldownStart   = 0;
const  unsigned long COOLDOWN_MS     = 15000;

// ── Ultrasonic helper ────────────────────────────────────────
int readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duration == 0) return 999;
  return duration / 58;
}

void setup() {
  pinMode(TRIG_PIN,   OUTPUT);
  pinMode(ECHO_PIN,   INPUT);
  pinMode(BUTTON_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN,    OUTPUT);

  Serial.begin(9600);

  if (!rtc.begin()) {
    Serial.println("RTC not found! Check wiring.");
    while (1);
  }

  lastFeedingTime = rtc.now();
  Serial.println("Pet monitor started.");
  Serial.println("Pet must be within 20cm for 5 seconds to register feeding.");
  Serial.print("Alert will fire after ");
  Serial.print(ALERT_HOURS * 60.0);
  Serial.println(" minutes of no feeding.");
}

void loop() {
  DateTime now = rtc.now();

  // prints distance every 2 seconds, initally as debug
  static unsigned long lastDebugPrint = 0;
  if (millis() - lastDebugPrint >= 2000) {
    lastDebugPrint = millis();
    Serial.print("Distance: ");
    Serial.print(readDistanceCM());
    Serial.println(" cm");
  }

  bool petNearby = (readDistanceCM() <= DETECT_CM);

  if (motionState == COOLDOWN) {
    if (millis() - cooldownStart >= COOLDOWN_MS) {
      motionState = IDLE;
      Serial.println("Ready to detect again.");
    }
  } else if (motionState == IDLE) {
    if (petNearby) {
      motionState     = TIMING;
      motionStartTime = millis();
      Serial.println("Pet near bowl... waiting 5 seconds");
    }
  } else if (motionState == TIMING) {
    if (!petNearby) {
      motionState = IDLE;
      Serial.println("Pet left before 5 seconds - feeding NOT registered");
    } else if (millis() - motionStartTime >= 5000) {
      lastFeedingTime = now;
      alertActive     = false;
      digitalWrite(BUZZER_PIN, LOW);
      digitalWrite(LED_PIN,    LOW);
      Serial.print("Feeding confirmed at: ");
      Serial.print(now.hour());
      Serial.print(":");
      Serial.print(now.minute());
      Serial.print(":");
      Serial.println(now.second());
      motionState   = COOLDOWN;
      cooldownStart = millis();
    }
  }

  // Check how long since last feeding — float division for sub-hour accuracy
  long  secondsSince = now.unixtime() - lastFeedingTime.unixtime();
  float hoursSince   = secondsSince / 3600.0;

  if (hoursSince >= ALERT_HOURS && !alertActive) {
    alertActive = true;
    Serial.println("ALERT: Pet hasn't eaten in time!");
  }

  // Sound alert (beep and blink)
  if (alertActive) {
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN,    HIGH);
    delay(500);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN,    LOW);
    delay(500);
  }

  // Button press silences alert
  if (digitalRead(BUTTON_PIN) == HIGH && alertActive) {
    alertActive = false;
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN,    LOW);
    Serial.println("Alert acknowledged by user.");
    delay(10000);
  }

  delay(100);
}
