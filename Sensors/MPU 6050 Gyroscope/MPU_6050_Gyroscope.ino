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
============== TEST THE MODULE - MPU6050 TEST ==============
 * Module : MPU6050
 * Board  : Arduino UNO
 *
 * This code tests:
 *  1. I2C communication
 *  2. Accelerometer readings
 *  3. Gyroscope readings
 *
 * Output:
 *  Continuous X, Y, Z accelerometer and gyroscope readings
 *  are displayed on the Serial Monitor.
 ************************************************************/

#include <Wire.h>

#define MPU6050_ADDR 0x68

// MPU6050 registers
#define ACCEL_XOUT_H 0x3B
#define PWR_MGMT_1   0x6B

void setup() {

  Serial.begin(9600);
  Wire.begin();

  // Give MPU6050 time to power up
  delay(1000);

  // Wake up MPU6050
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(PWR_MGMT_1);
  Wire.write(0);
  Wire.endTransmission();

  delay(100);

  // Check MPU6050 connection
  Wire.beginTransmission(MPU6050_ADDR);
  byte error = Wire.endTransmission();

  if (error == 0) {
    Serial.println("========================================");
    Serial.println("       TEST THE MODULE - MPU6050");
    Serial.println("========================================");
    Serial.println("MPU6050 detected successfully!");
    Serial.println("Continuous sensor readings:");
    Serial.println("----------------------------------------");
  }
  else {
    Serial.println("========================================");
    Serial.println("       TEST THE MODULE - MPU6050");
    Serial.println("========================================");
    Serial.println("ERROR: MPU6050 not detected!");
    Serial.println("Check wiring and I2C address.");
    Serial.println("----------------------------------------");
  }
}

void loop() {

  int16_t accelX, accelY, accelZ;
  int16_t gyroX, gyroY, gyroZ;

  // Request 14 bytes of sensor data
  Wire.beginTransmission(MPU6050_ADDR);
  Wire.write(ACCEL_XOUT_H);
  Wire.endTransmission(false);

  Wire.requestFrom(MPU6050_ADDR, 14, true);

  if (Wire.available() >= 14) {

    // Accelerometer
    accelX = Wire.read() << 8 | Wire.read();
    accelY = Wire.read() << 8 | Wire.read();
    accelZ = Wire.read() << 8 | Wire.read();

    // Skip temperature
    Wire.read();
    Wire.read();

    // Gyroscope
    gyroX = Wire.read() << 8 | Wire.read();
    gyroY = Wire.read() << 8 | Wire.read();
    gyroZ = Wire.read() << 8 | Wire.read();

    // Print continuous readings
    Serial.print("ACC X: ");
    Serial.print(accelX);

    Serial.print("  Y: ");
    Serial.print(accelY);

    Serial.print("  Z: ");
    Serial.print(accelZ);

    Serial.print("     GYRO X: ");
    Serial.print(gyroX);

    Serial.print("  Y: ");
    Serial.print(gyroY);

    Serial.print("  Z: ");
    Serial.println(gyroZ);
  }

  delay(200);
}