/************************************************************

░█████╗░██╗░░██╗██╗░░░██╗███████╗      ███████╗██████╗░██╗░░░██╗
██╔══██╗╚██╗██╔╝╚██╗░██╔╝╚════██║      ██╔════╝██╔══██╗██║░░░██║
███████║░╚███╔╝░░╚████╔╝░░░███╔═╝      █████╗░░██║░░██║██║░░░██║
██╔══██║░██╔██╗░░░╚██╔╝░░██╔══╝░░      ██╔══╝░░██║░░██║██║░░░██║
██║░░██║██╔╝╚██╗░░░██║░░░███████╗      ███████╗██████╔╝╚██████╔╝
╚═╝░░╚═╝╚═╝░░╚═╝░░░╚═╝░░░╚══════╝      ╚══════╝╚═════╝░░╚═════╝░

*************************************************************
============== TEST THE MODULE - MPU6500 6-AXIS IMU ==============

  PROJECT       : TEST THE MODULE
  MODULE        : MPU6500 6-AXIS IMU
  MICROCONTROLLER: ARDUINO UNO
  INTERFACE     : I2C
  LIBRARY       : Wire.h

  FEATURES:
  - I2C device detection
  - WHO_AM_I identification
  - Accelerometer X, Y, Z (g)
  - Gyroscope X, Y, Z (degrees/second)
  - Temperature (Celsius)
  - Data-ready status
  - Continuous tabular Serial Monitor output

  TEST BEFORE YOU TRUST. HAPPY BUILDING!

  Instagram : https://www.instagram.com/axyz_edu/
  YouTube   : https://www.youtube.com/@SahadNisham.K
  LinkedIn  : https://www.linkedin.com/in/sahad-nisham-k/

  ================================================================
*/

#include <Wire.h>

// MPU6500 I2C addresses
#define MPU6500_ADDR_1 0x68
#define MPU6500_ADDR_2 0x69

// MPU6500 registers
#define REG_SMPLRT_DIV   0x19
#define REG_CONFIG       0x1A
#define REG_GYRO_CONFIG  0x1B
#define REG_ACCEL_CONFIG 0x1C
#define REG_ACCEL_XOUT_H 0x3B
#define REG_INT_STATUS   0x3A
#define REG_PWR_MGMT_1   0x6B
#define REG_WHO_AM_I     0x75

// Sensor configuration
#define ACCEL_SCALE 16384.0
#define GYRO_SCALE  131.0

byte mpuAddress = 0;
byte whoAmI = 0;

unsigned long lastPrintTime = 0;
const unsigned long printInterval = 10;  // 100 readings/second

// ------------------------------------------------
// WRITE TO MPU6500 REGISTER
// ------------------------------------------------
void writeRegister(byte reg, byte value) {
  Wire.beginTransmission(mpuAddress);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

// ------------------------------------------------
// READ MPU6500 REGISTER
// ------------------------------------------------
byte readRegister(byte reg) {
  Wire.beginTransmission(mpuAddress);
  Wire.write(reg);

  if (Wire.endTransmission(false) != 0) {
    return 0xFF;
  }

  Wire.requestFrom(mpuAddress, (byte)1);

  if (Wire.available()) {
    return Wire.read();
  }

  return 0xFF;
}

// ------------------------------------------------
// READ MULTIPLE REGISTERS
// ------------------------------------------------
bool readRegisters(byte startReg, byte count, byte *buffer) {
  Wire.beginTransmission(mpuAddress);
  Wire.write(startReg);

  if (Wire.endTransmission(false) != 0) {
    return false;
  }

  byte received = Wire.requestFrom(mpuAddress, count);

  if (received != count) {
    while (Wire.available()) {
      Wire.read();
    }
    return false;
  }

  for (byte i = 0; i < count; i++) {
    buffer[i] = Wire.read();
  }

  return true;
}

// ------------------------------------------------
// DETECT MPU6500
// ------------------------------------------------
bool detectMPU6500() {

  byte addresses[] = {
    MPU6500_ADDR_1,
    MPU6500_ADDR_2
  };

  for (byte i = 0; i < 2; i++) {

    Wire.beginTransmission(addresses[i]);

    if (Wire.endTransmission() == 0) {

      mpuAddress = addresses[i];

      whoAmI = readRegister(REG_WHO_AM_I);

      if (whoAmI == 0x70) {
        return true;
      }
    }
  }

  return false;
}

// ------------------------------------------------
// INITIALIZE MPU6500
// ------------------------------------------------
void initializeMPU6500() {

  // Wake up sensor and select internal clock
  writeRegister(REG_PWR_MGMT_1, 0x01);
  delay(100);

  // Sample rate divider = 9
  // With DLPF enabled, nominal output rate = 100 Hz
  writeRegister(REG_SMPLRT_DIV, 0x09);

  // Digital low-pass filter configuration
  writeRegister(REG_CONFIG, 0x03);

  // Gyroscope range: +/- 250 degrees/second
  writeRegister(REG_GYRO_CONFIG, 0x00);

  // Accelerometer range: +/- 2g
  writeRegister(REG_ACCEL_CONFIG, 0x00);

  delay(100);
}

// ------------------------------------------------
// PRINT TABLE HEADER
// ------------------------------------------------
void printHeader() {

  Serial.println();
  Serial.println(F("                         MPU6500 LIVE SENSOR DATA"));
  Serial.println(F("-----------------------------------------------------------------------------------------------"));

  Serial.println(
    F("ACC_X(g)\tACC_Y(g)\tACC_Z(g)\tGYR_X(dps)\tGYR_Y(dps)\tGYR_Z(dps)\tTEMP(C)\tDATA")
  );

  Serial.println(F("-----------------------------------------------------------------------------------------------"));
}

// ------------------------------------------------
// READ AND DISPLAY SENSOR DATA
// ------------------------------------------------
void readSensorData() {

  byte data[14];

  // Check data-ready flag
  byte status = readRegister(REG_INT_STATUS);

  // Wait until fresh sensor data is available
  if (status == 0xFF || !(status & 0x01)) {
    return;
  }

  // Read accelerometer, temperature and gyroscope
  if (!readRegisters(REG_ACCEL_XOUT_H, 14, data)) {
    return;
  }

  // Convert bytes into signed 16-bit values
  int16_t accelX = (int16_t)((data[0] << 8) | data[1]);
  int16_t accelY = (int16_t)((data[2] << 8) | data[3]);
  int16_t accelZ = (int16_t)((data[4] << 8) | data[5]);

  int16_t tempRaw = (int16_t)((data[6] << 8) | data[7]);

  int16_t gyroX = (int16_t)((data[8] << 8) | data[9]);
  int16_t gyroY = (int16_t)((data[10] << 8) | data[11]);
  int16_t gyroZ = (int16_t)((data[12] << 8) | data[13]);

  // Convert raw values into physical units
  float ax = accelX / ACCEL_SCALE;
  float ay = accelY / ACCEL_SCALE;
  float az = accelZ / ACCEL_SCALE;

  float gx = gyroX / GYRO_SCALE;
  float gy = gyroY / GYRO_SCALE;
  float gz = gyroZ / GYRO_SCALE;

  float temperature = (tempRaw / 333.87) + 21.0;

  // Display all values in separate columns
  Serial.print(ax, 3);
  Serial.print('\t');

  Serial.print(ay, 3);
  Serial.print('\t');

  Serial.print(az, 3);
  Serial.print('\t');

  Serial.print(gx, 2);
  Serial.print('\t');

  Serial.print(gy, 2);
  Serial.print('\t');

  Serial.print(gz, 2);
  Serial.print('\t');

  Serial.print(temperature, 2);
  Serial.print('\t');

  Serial.println(F("READY"));
}

// ================================================================
// SETUP
// ================================================================
void setup() {

  Serial.begin(115200);
  Wire.begin();

  delay(500);

  Serial.println();
  Serial.println(F("================================================"));
  Serial.println(F("          AXYZ EDU - TEST THE MODULE"));
  Serial.println(F("               MPU6500 TEST"));
  Serial.println(F("================================================"));

  Serial.println(F("\nSearching for MPU6500..."));

  if (!detectMPU6500()) {

    Serial.println(F("\nERROR: MPU6500 NOT DETECTED!"));
    Serial.println(F("Check the following:"));
    Serial.println(F("1. VCC and GND connections"));
    Serial.println(F("2. SDA -> A4"));
    Serial.println(F("3. SCL -> A5"));
    Serial.println(F("4. AD0 address selection"));
    Serial.println(F("5. NCS must be HIGH for I2C mode"));

    while (1) {
      delay(1000);
    }
  }

  Serial.println(F("\nMPU6500 DETECTED!"));

  Serial.print(F("I2C Address : 0x"));
  Serial.println(mpuAddress, HEX);

  Serial.print(F("WHO_AM_I    : 0x"));
  Serial.println(whoAmI, HEX);

  Serial.println(F("Device ID   : MPU6500"));

  Serial.println(F("\nInitializing sensor..."));

  initializeMPU6500();

  Serial.println(F("Accelerometer : +/- 2g"));
  Serial.println(F("Gyroscope     : +/- 250 dps"));
  Serial.println(F("Sample Rate   : 100 Hz nominal"));
  Serial.println(F("Low Pass Filter: Enabled"));

  Serial.println(F("\nStarting continuous sensor readings..."));

  printHeader();
}

// ================================================================
// LOOP
// ================================================================
void loop() {

  unsigned long currentTime = millis();

  if (currentTime - lastPrintTime >= printInterval) {

    lastPrintTime = currentTime;

    readSensorData();
  }
}
