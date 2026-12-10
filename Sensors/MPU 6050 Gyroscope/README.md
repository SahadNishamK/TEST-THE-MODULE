
# MPU6050 – 6-Axis Motion Sensor Module

![Test the Module](https://img.shields.io/badge/Series-Test%20the%20Module-03C4DD)
![Platform](https://img.shields.io/badge/Platform-Arduino%20UNO-blue)
![Interface](https://img.shields.io/badge/Interface-I2C-orange)
![Language](https://img.shields.io/badge/Language-C%2B%2B-lightgrey)

## Test the Module – MPU6050

**Test before you trust. Happy building 🚀**

The MPU6050 is a 6-axis Inertial Measurement Unit (IMU) that combines a 3-axis accelerometer and a 3-axis gyroscope in a single module.

It measures acceleration and angular velocity along the X, Y, and Z axes. This makes it useful for robotics, motion tracking, drone stabilization, self-balancing robots, and orientation detection.

In this project, we test the MPU6050 module using an Arduino UNO through the I2C communication interface.

---

## 1. Features Tested

This project tests the following functionalities:

- I2C communication with Arduino UNO.
- MPU6050 device detection.
- 3-axis accelerometer readings (X, Y, Z).
- 3-axis gyroscope readings (X, Y, Z).
- Continuous real-time sensor readings through the Serial Monitor.

**Note:** This basic test displays raw accelerometer and gyroscope values. Temperature measurement, calibration, filtering, and advanced motion-processing features are not included.

---

## 2. Required Components

| Sl. No. | Component | Quantity |
|---|---|---|
| 1 | Arduino UNO | 1 |
| 2 | MPU6050 Module | 1 |
| 3 | Jumper Wires | As required |
| 4 | USB Cable | 1 |

---

## 3. Pin Configuration

### MPU6050 to Arduino UNO

| MPU6050 Pin | Arduino UNO Pin | Description |
|---|---|---|
| VCC | Suitable supply | Module power |
| GND | GND | Ground |
| SCL | A5 | I2C Clock |
| SDA | A4 | I2C Data |
| AD0 | GND | Selects I2C address 0x68 |
| INT | Not connected | Interrupt output |
| XDA | Not connected | Auxiliary I2C Data |
| XCL | Not connected | Auxiliary I2C Clock |

**Important:**

- The MPU6050 chip operates at 3.3V. Check your breakout board's power circuitry before connecting VCC.
- Common GY-521 breakout boards include a voltage regulator and may accept 5V at VCC. Do not assume every breakout board has this feature.
- Do not apply 5V to 3.3V-only I2C pins.
- AD0 determines the I2C address:
  - LOW (GND): `0x68`
  - HIGH: `0x69`
- XDA and XCL are auxiliary I2C pins and are not required for this basic test.

---

## 4. Circuit Diagram

Connect the MPU6050 module to the Arduino UNO according to the pin configuration table above.

---

## 5. Software Requirements

- Arduino IDE
- Arduino UNO board package
- Built-in `Wire.h` library

**No external library is required.**

### Uploading the Code

1. Connect the Arduino UNO to your computer.
2. Open the `MPU6050.ino` sketch.
3. Select **Arduino UNO** under Tools → Board.
4. Select the appropriate COM port.
5. Upload the sketch.
6. Open the Serial Monitor.
7. Set the baud rate to **9600**.

---

## 6. Serial Monitor Output

After successful initialization, the Serial Monitor displays the device detection status followed by continuous accelerometer and gyroscope readings.

### Example Output

```text
========================================
       TEST THE MODULE - MPU6050
========================================
MPU6050 detected successfully!
Continuous sensor readings:
----------------------------------------

ACC X: 125  Y: -240  Z: 16320     GYRO X: 15  Y: -8  Z: 22
ACC X: 130  Y: -235  Z: 16310     GYRO X: 12  Y: -11 Z: 18
ACC X: 140  Y: -220  Z: 16290     GYRO X: 18  Y: -9  Z: 20
ACC X: 155  Y: -200  Z: 16270     GYRO X: 25  Y: -14 Z: 31
```

*Note: The values shown above are illustrative. Actual readings depend on sensor orientation, movement, and calibration.*

### Understanding the Output

| Parameter | Description | Unit |
|---|---|---|
| ACC X | Acceleration along X-axis | Raw ADC value |
| ACC Y | Acceleration along Y-axis | Raw ADC value |
| ACC Z | Acceleration along Z-axis | Raw ADC value |
| GYRO X | Angular velocity around X-axis | Raw ADC value |
| GYRO Y | Angular velocity around Y-axis | Raw ADC value |
| GYRO Z | Angular velocity around Z-axis | Raw ADC value |

The sketch displays raw sensor values directly. These values can be converted into physical units using the sensor's configured sensitivity.

---

## 7. Testing Procedure

Follow these steps to verify the sensor's functionality.

| Test | Procedure | Expected Result |
|---|---|---|
| Device Detection | Power on the module | MPU6050 detected successfully |
| Accelerometer X | Tilt the module along X-axis | ACC X changes |
| Accelerometer Y | Tilt the module along Y-axis | ACC Y changes |
| Accelerometer Z | Change the module's orientation | ACC Z changes |
| Gyroscope X | Rotate around X-axis | GYRO X changes |
| Gyroscope Y | Rotate around Y-axis | GYRO Y changes |
| Gyroscope Z | Rotate around Z-axis | GYRO Z changes |
| Continuous Reading | Move the module in different directions | Sensor values update continuously |

### Understanding Accelerometer Readings

The accelerometer measures linear acceleration, including the effect of Earth's gravity.

When the module is stationary, the combined acceleration magnitude should be approximately 1g. Depending on the orientation, gravity will be distributed across the X, Y, and Z axes.

### Understanding Gyroscope Readings

The gyroscope measures angular velocity.

When the module is stationary, the readings should remain relatively close to zero. Small offsets and fluctuations are normal.

---

## 8. Troubleshooting

| Problem | Possible Solution |
|---|---|
| MPU6050 not detected | Check VCC, GND, SDA and SCL connections |
| I2C communication error | Verify SDA → A4 and SCL → A5 |
| Wrong I2C address | Check AD0 connection |
| All readings are zero | Check sensor power and initialization |
| Readings are unstable | Check wiring and power supply |
| No Serial Monitor output | Verify COM port and baud rate (9600) |

---

## 9. Applications

The MPU6050 is commonly used in:

- Robotics and autonomous systems.
- Self-balancing robots.
- Drone flight controllers.
- Motion and gesture detection.
- Orientation tracking.
- Inertial measurement systems.
- Wearable motion-tracking devices.
- Gaming controllers.

---

## 10. Repository Contents

This repository contains the following files:

| File | Description |
|---|---|
| `MPU6050.ino` | Arduino sketch for testing the MPU6050 module |
| `MPU6050_Datasheet.pdf` | MPU6050 technical datasheet |
| `README.md` | Module introduction, connections, testing procedure and documentation |

---

## 11. Credits

**Created as part of the Test the Module series.**

**Sahad Nisham K**

- Instagram: [@sahadnisham.k](https://www.instagram.com/sahadnisham.k/)
- LinkedIn: [Sahad Nisham K](https://www.linkedin.com/in/sahad-nisham-k/)

**Axyz Edu – Rethink Learning.**

*Test before you trust. Happy building 🚀*
