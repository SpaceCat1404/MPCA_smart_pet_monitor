# Smart Pet Feeder with Missed Meal Alert

> MPCA Mini Project — 4th Semester, Section A  
> Akshata Amara, Annanya Babu

---

## Team Members

| Sl. No | Name | SRN |
|---|---|---|
| 1 | Akshata Amara | PES1UG24AM025 |
| 2 | Annanya Babu | PES1UG24AM045 |

---

## Overview

An Arduino-based pet monitoring system that detects when a pet eats and alerts the owner if a meal is missed. The HC-SR04 ultrasonic sensor monitors the food bowl — a feeding is only confirmed after the pet stays within range for 5 continuous seconds, preventing false triggers. If no feeding is detected within the configured threshold, the buzzer and LED fire repeatedly until the owner acknowledges with a button press.

---

## Components

| # | Component | Role |
|---|---|---|
| 1 | Arduino Uno (QuadUno R4-Lite) | Microcontroller |
| 2 | HC-SR04 Ultrasonic Sensor | Detects pet presence at bowl |
| 3 | DS3231 RTC Module | Tracks real time for missed meal detection |
| 4 | Active Buzzer | Sounds alert when meal is missed |
| 5 | LED (red, 5mm) | Visual alert indicator |
| 6 | Push Button | Acknowledges and silences the alert |
| 7 | 220Ω resistor | LED current limiting |
| 8 | 10kΩ resistor | Button pull-down |
| 9 | Breadboard + jumper wires | Connections |

---

## Pin Assignments

| Component | Pin |
|---|---|
| Ultrasonic TRIG | 2 |
| Ultrasonic ECHO | 4 |
| Push Button | 7 |
| Active Buzzer | 8 |
| LED | 9 |
| RTC SDA | A4 |
| RTC SCL | A5 |

---

## Libraries Required

Install via Arduino IDE → Sketch → Include Library → Manage Libraries:

- `RTClib` by Adafruit

No additional library needed — ultrasonic sensor uses built-in `pulseIn()`.

---

## How It Works

1. **Idle** — sensor reads distance every 100ms and prints to Serial Monitor every 2 seconds
2. **Detection** — when an object comes within 20 cm, a 5-second timer starts
3. **Confirmed feeding** — if the object stays for the full 5 seconds, the feeding is logged with a timestamp from the RTC
4. **Cooldown** — 15-second cooldown prevents the same meal being logged twice
5. **Alert** — if no feeding is confirmed within `ALERT_HOURS`, buzzer and LED beep/blink every 500ms
6. **Acknowledge** — button press silences the alert

---

## Configuration

At the top of `pet_feeder_demo.ino`:

```cpp
const int   DETECT_CM   = 20;    // detection range in cm - change based on your pet bowl's distance to setup
const float ALERT_HOURS = 0.05;  // change this value basesd on how often you need to feed your pet
```

---

## Pseudocode

```
INITIALISE pins: TRIG(out), ECHO(in), BUTTON(in), BUZZER(out), LED(out)
INITIALISE RTC; SET lastFeedingTime = current time
SET state = IDLE

LOOP forever:
    distance = READ ultrasonic sensor
    petNearby = (distance <= 20 cm)

    IF state == COOLDOWN AND cooldown expired THEN SET state = IDLE

    IF state == IDLE AND petNearby THEN
        SET state = TIMING; RECORD motionStartTime

    IF state == TIMING THEN
        IF NOT petNearby THEN SET state = IDLE (pet left too soon)
        ELSE IF elapsed >= 5 seconds THEN
            CONFIRM feeding; SET lastFeedingTime = now; CLEAR alert
            SET state = COOLDOWN for 15 seconds

    IF (current time - lastFeedingTime) >= ALERT_HOURS THEN SET alertActive = TRUE
    IF alertActive THEN BEEP buzzer and BLINK LED every 500ms
    IF BUTTON pressed AND alertActive THEN SILENCE alert

END LOOP
```

---

## Serial Monitor Output

Expected output at 9600 baud:

```
Pet monitor started.
Pet must be within 20cm for 5 seconds to register feeding.
Alert will fire after 3.00 minutes of no feeding.
Distance: 83 cm
Distance: 81 cm
Distance: 12 cm        ← pet approaches
Pet near bowl... waiting 5 seconds
Feeding confirmed at: 14:32:07
Ready to detect again.
...
ALERT: Pet hasn't eaten in time!
Alert acknowledged by user.
```

---

## Calibration

1. Upload the code and open Serial Monitor at 9600 baud
2. Note the idle `Distance:` reading with nothing near the sensor
3. Hold your hand at bowl height and note the reading
4. Set `DETECT_CM` to a value between the two readings
5. Default of `20` works well for most setups

---

## File Structure

```
pet_feeder_demo.ino — main Arduino sketch
pet_feeder_demo_video.mp4 - video capturing working circuit, with loaded sketch 
README.md - this file
```
