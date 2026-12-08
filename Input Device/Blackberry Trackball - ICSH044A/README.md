<div align="center">

# AXYZ EDU
### TEST THE MODULE SERIES

# ICSH044A – Blackberry Trackball Module

**Arduino UNO | Trackball | Hall Effect Sensors | RGBW LEDs**

[![Arduino](https://img.shields.io/badge/Arduino-UNO-00979D?style=for-the-badge&logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![Platform](https://img.shields.io/badge/Platform-Arduino-blue?style=for-the-badge)](https://www.arduino.cc/)
[![Series](https://img.shields.io/badge/Series-Test%20the%20Module-orange?style=for-the-badge)]()

*Test before you trust. Happy building 🚀*

</div>

---

## 📌 1. Overview

The **ICSH044A Blackberry Trackball Module** from ICStation is a compact trackball module that can detect movement in four directions using Hall-effect sensors.

It also includes a pushbutton integrated into the trackball and four onboard LEDs.

In this experiment, we use an Arduino UNO to test all the available functionalities of the module.

### Features Tested

- **Trackball Movement:** Detects Left, Right, Up and Down movements.
- **Diagonal Movement:** Detects simultaneous movement along two axes.
- **Pushbutton:** Detects button press and release.
- **Individual LEDs:** Tests all four onboard LED channels.
- **All LEDs:** Turns on all four LED channels simultaneously.
- **Serial Monitor:** Displays movement direction, pulse count and button status.

---

## 🛠️ 2. Components Required

| Component | Quantity |
|---|---:|
| Arduino UNO | 1 |
| ICSH044A Blackberry Trackball Module | 1 |
| Jumper Wires | As required |
| USB Cable | 1 |
| Regulated 5V Power Supply | 1 |

---

## 🔌 3. Circuit Connections

Connect the ICSH044A module to the Arduino UNO according to the following table.

### Trackball and Button Connections

| ICSH044A Pin | Arduino UNO Pin | Function |
|---|---|---|
| BTN | D2 | Pushbutton |
| LFT | D3 | Left movement |
| RHT | D4 | Right movement |
| UP | D5 | Up movement |
| DWN | D6 | Down movement |

### LED Connections

| ICSH044A Pin | Arduino UNO Pin | Function |
|---|---|---|
| WHT | D7 | White LED channel |
| GRN | D8 | Green LED channel |
| RED | D9 | Red LED channel |
| BLU | D10 | Blue LED channel |

### Power Connections

| ICSH044A Pin | Arduino UNO Pin / Supply | Function |
|---|---|---|
| VCC | Regulated 5V | Power Supply |
| GND | GND | Ground |

**Important:** Connect the module GND and Arduino GND together to establish a common ground.

Use a regulated 5V supply with sufficient current capacity. Do not connect the external supply's positive output to the Arduino 5V pin.

---

## 🖼️ 4. Circuit Diagram

The following diagram illustrates the connections between the Arduino UNO and the ICSH044A Blackberry Trackball Module.

![ICSH044A Blackberry Trackball Module Arduino UNO Circuit Diagram](ICSH044A_Arduino_UNO_Wiring.png)

---

## 💻 5. Arduino Code

No external library is required for this experiment.

The code tests the four LED channels first and then continuously monitors the trackball movement and pushbutton.

### Complete Code

```cpp
/*
  =====================================================
                 AXYZ EDU
             TEST THE MODULE SERIES
  =====================================================

  Module  : ICSH044A Blackberry Trackball
  Board   : Arduino UNO

  Features:
    1. Up / Down / Left / Right movement detection
    2. Button press and release detection
    3. Individual LED testing
    4. All LEDs ON testing
    5. Continuous movement pulse counting

  Instagram : https://www.instagram.com/axyz_edu/
  YouTube   : https://www.youtube.com/@SahadNisham.K
  LinkedIn  : https://www.linkedin.com/in/sahad-nisham-k/

  Test before you trust. Happy building 🚀
  =====================================================
*/

// ---------------- TRACKBALL PINS ----------------

const int BTN_PIN = 2;

const int LEFT_PIN  = 3;
const int RIGHT_PIN = 4;
const int UP_PIN    = 5;
const int DOWN_PIN  = 6;

// ---------------- LED PINS ----------------

const int WHITE_LED = 7;
const int GREEN_LED = 8;
const int RED_LED   = 9;
const int BLUE_LED  = 10;

// ---------------- MOVEMENT COUNTERS ----------------

unsigned long leftCount  = 0;
unsigned long rightCount = 0;
unsigned long upCount    = 0;
unsigned long downCount  = 0;

// Previous sensor states
int lastLeftState  = LOW;
int lastRightState = LOW;
int lastUpState    = LOW;
int lastDownState = LOW;

// Button variables
int lastButtonState = HIGH;
int buttonState = HIGH;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 40;

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(9600);

  // Trackball sensor inputs
  pinMode(BTN_PIN, INPUT);

  pinMode(LEFT_PIN, INPUT);
  pinMode(RIGHT_PIN, INPUT);
  pinMode(UP_PIN, INPUT);
  pinMode(DOWN_PIN, INPUT);

  // LED outputs
  pinMode(WHITE_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);

  // All LEDs OFF initially
  allLEDsOff();

  Serial.println();
  Serial.println("========================================");
  Serial.println("       AXYZ EDU - TEST THE MODULE");
  Serial.println("       ICSH044A TRACKBALL MODULE");
  Serial.println("========================================");
  Serial.println();

  // Run LED test
  testLEDs();

  Serial.println();
  Serial.println("========================================");
  Serial.println("       TRACKBALL TEST STARTED");
  Serial.println("========================================");
  Serial.println("Roll the ball in any direction.");
  Serial.println("Press the ball to test the button.");
  Serial.println();

  Serial.println("Movement counters:");
  Serial.println("LEFT | RIGHT | UP | DOWN");
  Serial.println("----------------------------------------");
}

// ---------------- MAIN LOOP ----------------

void loop() {

  readTrackball();
  readButton();

}

// ---------------- LED TEST ----------------

void testLEDs() {

  Serial.println("Starting LED test...");
  Serial.println();

  Serial.println("Testing WHITE LED");
  digitalWrite(WHITE_LED, HIGH);
  delay(1000);
  digitalWrite(WHITE_LED, LOW);

  Serial.println("Testing GREEN LED");
  digitalWrite(GREEN_LED, HIGH);
  delay(1000);
  digitalWrite(GREEN_LED, LOW);

  Serial.println("Testing RED LED");
  digitalWrite(RED_LED, HIGH);
  delay(1000);
  digitalWrite(RED_LED, LOW);

  Serial.println("Testing BLUE LED");
  digitalWrite(BLUE_LED, HIGH);
  delay(1000);
  digitalWrite(BLUE_LED, LOW);

  Serial.println("Testing ALL LEDs");
  digitalWrite(WHITE_LED, HIGH);
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, HIGH);
  digitalWrite(BLUE_LED, HIGH);

  delay(2000);

  allLEDsOff();

  Serial.println("LED test completed.");
}

// ---------------- TURN OFF ALL LEDs ----------------

void allLEDsOff() {

  digitalWrite(WHITE_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BLUE_LED, LOW);

}

// ---------------- TRACKBALL MOVEMENT ----------------

void readTrackball() {

  int leftState  = digitalRead(LEFT_PIN);
  int rightState = digitalRead(RIGHT_PIN);
  int upState    = digitalRead(UP_PIN);
  int downState  = digitalRead(DOWN_PIN);

  // LEFT movement
  if (leftState == HIGH && lastLeftState == LOW) {
    leftCount++;
    printMovement("LEFT", leftCount);
  }

  // RIGHT movement
  if (rightState == HIGH && lastRightState == LOW) {
    rightCount++;
    printMovement("RIGHT", rightCount);
  }

  // UP movement
  if (upState == HIGH && lastUpState == LOW) {
    upCount++;
    printMovement("UP", upCount);
  }

  // DOWN movement
  if (downState == HIGH && lastDownState == LOW) {
    downCount++;
    printMovement("DOWN", downCount);
  }

  // Update previous states
  lastLeftState = leftState;
  lastRightState = rightState;
  lastUpState = upState;
  lastDownState = downState;

}

// ---------------- MOVEMENT SERIAL OUTPUT ----------------

void printMovement(const char* direction, unsigned long count) {

  Serial.print("Movement: ");
  Serial.print(direction);

  Serial.print(" | Pulse Count: ");
  Serial.println(count);

}

// ---------------- BUTTON TEST ----------------

void readButton() {

  int reading = digitalRead(BTN_PIN);

  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {

    if (reading != buttonState) {

      buttonState = reading;

      if (buttonState == LOW) {
        Serial.println("BUTTON: PRESSED");
      }
      else {
        Serial.println("BUTTON: RELEASED");
      }

    }
  }

  lastButtonState = reading;

}
```

---

## ⚙️ 6. Working Principle

### A. Trackball Movement Detection

The module uses four Hall-effect sensors to detect trackball movement.

When the ball rotates, the sensors generate digital pulses corresponding to the direction of movement.

| Movement | Sensor Output |
|---|---|
| Left | LFT |
| Right | RHT |
| Up | UP |
| Down | DWN |

The Arduino detects the rising edges of these signals and increments the corresponding movement counter.

Diagonal movement can activate two directional sensors simultaneously.

**Note:** The pulse count represents detected transitions, not an exact distance or absolute position.

### B. Pushbutton Detection

The trackball can also be pressed like a button.

- Button pressed → LOW
- Button released → HIGH

A debounce delay is used to reduce unwanted repeated button readings.

### C. LED Testing

The module includes four independently controlled LED channels.

The Arduino tests them in the following sequence:

1. White LED
2. Green LED
3. Red LED
4. Blue LED
5. All LED channels together

Each individual channel remains ON for one second. All channels remain ON together for two seconds.

### ⚠️ Important: LED Colour Labelling Issue

**The LED labels printed on the breakout board may not match the actual LED colours.**

On some ICSH044A modules, the LED channel labels appear to be incorrectly printed.

For example:

| PCB Label / Connected Pin | Actual LED Colour Observed |
|---|---|
| BLU | Red |

This means that activating the `BLU` pin may illuminate the red LED instead of the blue LED.

The actual LED mapping may vary between module batches or individual boards.

**Recommendation:** Test each LED channel individually and identify its actual colour instead of relying entirely on the PCB markings.

The Arduino code uses the pin labels as printed on the breakout board. The LED names in the code represent the corresponding control pins, not a guaranteed physical LED colour.

---

## 🖥️ 7. Serial Monitor Output

Open the Arduino IDE Serial Monitor and set the baud rate to **9600**.

### Initial LED Test

```text
========================================
       AXYZ EDU - TEST THE MODULE
       ICSH044A TRACKBALL MODULE
========================================

Starting LED test...

Testing WHITE LED
Testing GREEN LED
Testing RED LED
Testing BLUE LED
Testing ALL LEDs
LED test completed.
```

### Trackball Movement and Button Test

```text
========================================
       TRACKBALL TEST STARTED
========================================
Roll the ball in any direction.
Press the ball to test the button.

Movement counters:
LEFT | RIGHT | UP | DOWN
----------------------------------------

Movement: RIGHT | Pulse Count: 1
Movement: RIGHT | Pulse Count: 2
Movement: UP | Pulse Count: 1
Movement: LEFT | Pulse Count: 1
BUTTON: PRESSED
BUTTON: RELEASED
```

*The output above is illustrative. Actual pulse counts depend on how far and how quickly the trackball is rotated.*

---

## 🚀 8. Upload Instructions

1. Connect the Arduino UNO to your computer using a USB cable.
2. Open Arduino IDE.
3. Copy the complete sketch into a new Arduino sketch.
4. Select **Arduino UNO** under Tools → Board.
5. Select the correct COM port under Tools → Port.
6. Click Verify to compile the code.
7. Click Upload to upload the sketch.
8. Open Serial Monitor.
9. Set the baud rate to **9600**.
10. Observe the automatic LED test and then test the trackball movement and button manually.

---

## 🔍 9. Troubleshooting

| Problem | Possible Solution |
|---|---|
| No LED illumination | Check VCC, GND and LED connections. |
| Wrong LED colour illuminates | Check the actual LED mapping; PCB labels may be incorrect. |
| Trackball movement not detected | Check the four directional signal connections. |
| Only some directions work | Check the corresponding sensor output pins and jumper wires. |
| Button always shows PRESSED | Check BTN wiring and the module's signal output. |
| Unstable readings | Check the power supply and common ground. |
| Arduino resets unexpectedly | Check for an unstable 5V supply or wiring short. |

---

## 📊 10. Test Summary

| Functionality | Test Status |
|---|---|
| Left Movement | Tested |
| Right Movement | Tested |
| Up Movement | Tested |
| Down Movement | Tested |
| Diagonal Movement | Tested |
| Button Press | Tested |
| Button Release | Tested |
| White LED Channel | Tested |
| Green LED Channel | Tested |
| Red LED Channel | Tested |
| Blue LED Channel | Tested |
| All LEDs Together | Tested |

---

## 📚 11. References

- [ICStation – ICSH044A Blackberry Trackball Module](https://www.icstation.com/)
- [SparkFun – Blackberry Trackballer Hookup Guide](https://learn.sparkfun.com/tutorials/blackberry-trackballer-hookup-guide)
- [Arduino Official Website](https://www.arduino.cc/)

---

<div align="center">

## AXYZ EDU

**Rethink Learning.**

Follow for more electronics, robotics and hands-on engineering projects.

[Instagram](https://www.instagram.com/axyz_edu/) •
[YouTube](https://www.youtube.com/@SahadNisham.K) •
[LinkedIn](https://www.linkedin.com/in/sahad-nisham-k/)

### Test before you trust. Happy building 🚀

</div>
