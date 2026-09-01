/************************************************************

░█████╗░██╗░░██╗██╗░░░██╗███████╗      ███████╗██████╗░██╗░░░██╗
██╔══██╗╚██╗██╔╝╚██╗░██╔╝╚════██║      ██╔════╝██╔══██╗██║░░░██║
███████║░╚███╔╝░░╚████╔╝░░░███╔═╝      █████╗░░██║░░██║██║░░░██║
██╔══██║░██╔██╗░░░╚██╔╝░░██╔══╝░░      ██╔══╝░░██║░░██║██║░░░██║
██║░░██║██╔╝╚██╗░░░██║░░░███████╗      ███████╗██████╔╝╚██████╔╝
╚═╝░░╚═╝╚═╝░░╚═╝░░░╚═╝░░░╚══════╝      ╚══════╝╚═════╝░░╚═════╝░

Instagram: https://www.instagram.com/sahadnisham.k/
LinkedIn : https://www.linkedin.com/in/sahad-nisham-k/

*************************************************************
==== TEST THE MODULE - GROOVE COUPLER SPEED SENSOR ========
 * Module : Groove Coupler Speed Measuring Sensor
 * Board  : Arduino UNO
 *
 * This code tests:
 *  1. Digital output (DO)
 *  2. Analog output (AO)
 *  3. Pulse detection
 *  4. Pulse frequency
 *  5. Serial Monitor output
 ************************************************************/

const int digitalPin = 2;   // DO
const int analogPin  = A0;  // AO

volatile unsigned long pulseCount = 0;

unsigned long previousMillis = 0;
const unsigned long measurementInterval = 1000;

void setup() {

  Serial.begin(9600);

  pinMode(digitalPin, INPUT);
  pinMode(analogPin, INPUT);

  // Detect changes on DO
  attachInterrupt(digitalPinToInterrupt(digitalPin), countPulse, CHANGE);

  Serial.println("============================================");
  Serial.println("TEST THE MODULE - GROOVE COUPLER");
  Serial.println("============================================");
  Serial.println("Speed Measuring / Optical Sensor");
  Serial.println();
  Serial.println("Place an object inside the sensor groove.");
  Serial.println("Rotate a slotted disc to test pulse detection.");
  Serial.println("--------------------------------------------");

  previousMillis = millis();
}

void loop() {

  // Read digital output
  int digitalState = digitalRead(digitalPin);

  // Read analog output
  int analogValue = analogRead(analogPin);

  Serial.print("DO: ");

  if (digitalState == HIGH) {
    Serial.print("HIGH");
  } else {
    Serial.print("LOW");
  }

  Serial.print(" | AO: ");
  Serial.print(analogValue);

  // Calculate pulses every 1 second
  if (millis() - previousMillis >= measurementInterval) {

    noInterrupts();
    unsigned long pulses = pulseCount;
    pulseCount = 0;
    interrupts();

    Serial.print(" | Pulses/sec: ");
    Serial.println(pulses);

    previousMillis = millis();

  } else {

    Serial.println();
  }

  delay(100);
}


// Interrupt function
void countPulse() {
  pulseCount++;
}