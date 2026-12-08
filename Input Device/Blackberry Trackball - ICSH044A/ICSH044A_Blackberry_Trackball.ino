/************************************************************

░█████╗░██╗░░██╗██╗░░░██╗███████╗      ███████╗██████╗░██╗░░░██╗
██╔══██╗╚██╗██╔╝╚██╗░██╔╝╚════██║      ██╔════╝██╔══██╗██║░░░██║
███████║░╚███╔╝░░╚████╔╝░░░███╔═╝      █████╗░░██║░░██║██║░░░██║
██╔══██║░██╔██╗░░░╚██╔╝░░██╔══╝░░      ██╔══╝░░██║░░██║██║░░░██║
██║░░██║██╔╝╚██╗░░░██║░░░███████╗      ███████╗██████╔╝╚██████╔╝
╚═╝░░╚═╝╚═╝░░╚═╝░░░╚═╝░░░╚══════╝      ╚══════╝╚═════╝░░╚═════╝░

*************************************************************
============== TEST THE MODULE - ICSH044A Blackberry Trackball MODULE TEST ==============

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
int lastDownState  = LOW;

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
