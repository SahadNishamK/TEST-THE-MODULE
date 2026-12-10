
# MPU6500 – 6-Axis IMU Sensor Module

![Test the Module](https://img.shields.io/badge/Series-Test%20the%20Module-03C4DD)
![Platform](https://img.shields.io/badge/Platform-Arduino%20UNO-blue)
![Interface](https://img.shields.io/badge/Interface-I2C-orange)
![Language](https://img.shields.io/badge/Language-C%2B%2B-lightgrey)

## Test the Module – MPU6500

**Test before you trust. Happy building 🚀**

The MPU6500 is a 6-axis Inertial Measurement Unit (IMU) that combines a 3-axis accelerometer and a 3-axis gyroscope in a single compact module.

It can measure linear acceleration and angular velocity along the X, Y, and Z axes, making it useful for robotics, motion tracking, balancing systems, gesture recognition, and orientation-related applications.

In this project, we test the MPU6500 module using an Arduino UNO through the I2C communication interface.

---

## 1. Features Tested

This project tests the following functionalities:

- I2C device detection.
- WHO_AM_I register identification.
- 3-axis accelerometer readings (X, Y, Z).
- 3-axis gyroscope readings (X, Y, Z).
- Internal temperature sensor.
- Data-ready status monitoring.
- Continuous real-time sensor readings through the Serial Monitor.

### Sensor Configuration

| Parameter | Configuration |
|---|---|
| Accelerometer Range | ±2g |
| Gyroscope Range | ±250°/s |
| Sample Rate | 100 Hz nominal |
| Digital Low-Pass Filter | Enabled |
| Communication | I2C |
| I2C Address | 0x68 or 0x69 |
| Expected WHO_AM_I | 0x70 |
| Serial Baud Rate | 115200 |

---

## 2. Required Components

| Sl. No. | Component | Quantity |
|---|---|---|
| 1 | Arduino UNO | 1 |
| 2 | MPU6500 Module | 1 |
| 3 | Jumper Wires | As required |
| 4 | USB Cable | 1 |

---

## 3. Pin Configuration

### MPU6500 to Arduino UNO

| MPU6500 Pin | Arduino UNO Pin | Description |
|---|---|---|
| VCC | Suitable supply | Module power |
| GND | GND | Ground |
| SCL | A5 | I2C Clock |
| SDA | A4 | I2C Data |
| AD0 | GND | Selects I2C address 0x68 |
| INT | Not connected | Interrupt output |
| EDA | Not connected | Auxiliary I2C Data |
| ECL | Not connected | Auxiliary I2C Clock |
| NCS | HIGH (3.3V logic) | Selects I2C mode |
| FSYNC | GND | Frame synchronization input |

**Important:**

- The bare MPU6500 chip operates at 1.71–3.45V. Check your breakout board's power circuitry before connecting VCC.
- Do not assume that a breakout board accepting 5V at VCC also has 5V-tolerant I2C pins.
- NCS must be HIGH for I2C operation. Check whether your board already has an onboard pull-up.
- AD0 selects the I2C address:
  - LOW: `0x68`
  - HIGH: `0x69`
- FSYNC should be tied to GND when not used.
- EDA and ECL are auxiliary I2C pins and are not required for this basic test.

---

## 4. Circuit Diagram

Connect the MPU6500 to the Arduino UNO according to the pin configuration table above.

---

## 5. Software Requirements

- Arduino IDE
- Arduino UNO board package
- Built-in `Wire.h` library

**No external library is required.**

### Uploading the Code

1. Connect the Arduino UNO to your computer.
2. Open the MPU6500 test sketch in Arduino IDE.
3. Select **Arduino UNO** under Tools → Board.
4. Select the appropriate COM port.
5. Upload the sketch.
6. Open the Serial Monitor.
7. Set the baud rate to **115200**.

---

## 6. Serial Monitor Output

After successful initialization, the Serial Monitor displays the detected device information and continuously updates the sensor readings in a tabular format.

### Example Output

```text
================================================
          AXYZ EDU - TEST THE MODULE
               MPU6500 TEST
================================================

Searching for MPU6500...

MPU6500 DETECTED!

I2C Address : 0x68
WHO_AM_I    : 0x70
Device ID   : MPU6500

Initializing sensor...

Accelerometer : +/- 2g
Gyroscope     : +/- 250 dps
Sample Rate   : 100 Hz nominal
Low Pass Filter: Enabled

Starting continuous sensor readings...

                         MPU6500 LIVE SENSOR DATA
-----------------------------------------------------------------------------------------------
ACC_X(g) ACC_Y(g) ACC_Z(g) GYR_X(dps) GYR_Y(dps) GYR_Z(dps) TEMP(C) DATA
-----------------------------------------------------------------------------------------------
0.012    0.004    0.998    0.15      -0.08      0.22       29.45   READY
0.013    0.003    0.999    0.12      -0.11      0.18       29.45   READY
0.014    0.004    1.001    0.18      -0.09      0.20       29.46   READY
```

*Note: The values shown above are illustrative. Actual readings depend on the sensor's orientation, movement, calibration, and environment.*

### Understanding the Output

| Column | Description | Unit |
|---|---|---|
| ACC_X | Acceleration along X-axis | g |
| ACC_Y | Acceleration along Y-axis | g |
| ACC_Z | Acceleration along Z-axis | g |
| GYR_X | Angular velocity around X-axis | °/s |
| GYR_Y | Angular velocity around Y-axis | °/s |
| GYR_Z | Angular velocity around Z-axis | °/s |
| TEMP | Internal sensor temperature | °C |
| DATA | Data-ready status | READY |

---

## 7. Testing Procedure

Follow these steps to verify the sensor's functionality.

| Test | Procedure | Expected Result |
|---|---|---|
| Device Detection | Power on the module | MPU6500 detected |
| Device Identification | Read WHO_AM_I | 0x70 |
| Accelerometer X | Tilt the module along X-axis | ACC_X changes |
| Accelerometer Y | Tilt the module along Y-axis | ACC_Y changes |
| Accelerometer Z | Change the module's orientation | ACC_Z changes |
| Gyroscope X | Rotate around X-axis | GYR_X changes |
| Gyroscope Y | Rotate around Y-axis | GYR_Y changes |
| Gyroscope Z | Rotate around Z-axis | GYR_Z changes |
| Temperature | Monitor the TEMP column | Internal temperature reading |
| Data Ready | Continuously monitor output | Fresh readings displayed |

### Understanding Accelerometer Readings

When the module is stationary, the accelerometer measures Earth's gravitational acceleration.

Depending on its orientation, one or more axes will show approximately 1g in magnitude.

### Understanding Gyroscope Readings

The gyroscope measures angular velocity.

When the module is stationary, readings should remain relatively close to zero, although small offsets and noise are normal.

---

## 8. Troubleshooting

| Problem | Possible Solution |
|---|---|
| MPU6500 not detected | Check VCC, GND, SDA and SCL |
| Wrong I2C address | Check AD0 connection |
| WHO_AM_I is not 0x70 | Verify the sensor identification and module |
| All readings are zero | Check sensor initialization and wiring |
| Accelerometer values are unstable | Check connections and sensor mounting |
| Gyroscope readings fluctuate | Small noise and bias are normal |
| No Serial Monitor output | Check COM port and baud rate (115200) |

---

## 9. Applications

The MPU6500 can be used in:

- Robotics and autonomous systems.
- Self-balancing robots.
- Drone flight controllers.
- Motion and gesture detection.
- Orientation tracking.
- Inertial navigation systems.
- Wearable motion-tracking devices.
- Gaming controllers and interactive devices.

---

## 10. Further Testing

This project covers the basic sensor readings and I2C communication.

Additional MPU6500 functionalities that can be explored separately include:

- SPI communication.
- Auxiliary I2C interface.
- FIFO data buffer.
- Motion detection interrupts.
- Data-ready interrupts.
- Sleep and wake-up modes.
- Sensor self-test.

---

## 11. Repository Structure

```text
MPU6500/
│
├── MPU6500.ino
├── README.md
└── Circuit_Diagram/
    └── MPU6500_Circuit.png
```

---

## 12. Credits

**Created as part of the Test the Module series by Axyz Edu.**

- Instagram: [@axyz_edu](https://www.instagram.com/axyz_edu/)
- YouTube: [Sahad Nisham K](https://www.youtube.com/@SahadNisham.K)
- LinkedIn: [Sahad Nisham K](https://www.linkedin.com/in/sahad-nisham-k/)

**Axyz Edu – Rethink Learning.**

*Test before you trust. Happy building 🚀*
