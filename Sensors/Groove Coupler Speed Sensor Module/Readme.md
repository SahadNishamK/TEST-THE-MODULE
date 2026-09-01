# Test the Module – Groove Coupler Speed Sensor (FC-03)

The **FC-03 Groove Coupler Speed Sensor** is an optical sensor module
commonly used for **speed measurement, RPM measurement, pulse counting,
position detection, and robotics applications**.

It uses an **infrared emitter and phototransistor** to detect whether an
object is blocking the optical path inside the sensor groove.

When the optical path is interrupted, the module generates a digital pulse
through the **D0** pin. The module also provides an **A0 analog output**.

This test verifies that the sensor is:

- Properly powered
- Detecting objects through the optical slot
- Producing digital pulses
- Producing analog output
- Communicating correctly with Arduino UNO
- Suitable for basic speed/pulse measurement

---

## 📌 Why Test the Groove Coupler First?

Speed sensors and optical encoders can produce incorrect readings due to:

- Incorrect wiring
- Incorrect sensor alignment
- Optical interference
- Mechanical vibration
- Noisy or bouncing digital pulses
- Incorrect sensitivity adjustment
- Incorrect pulse counting

Testing the module separately helps you:

- Confirm that the optical sensor is working
- Verify the D0 digital output
- Observe the A0 analog output
- Understand pulse generation
- Check the sensor before using it in an RPM or motor-control project

---

## 📦 Module Overview – FC-03

The FC-03 is an **IR optical interrupter / speed sensor module**.

It generally consists of:

- Infrared emitter
- Phototransistor receiver
- LM393 comparator
- Digital output
- Analog output
- Power indicator LED
- Output indicator LED

The sensor has a narrow optical slot through which an object, encoder disc,
or slotted wheel can pass.

### Key Features

- Infrared optical detection
- Digital and analog outputs
- LM393 comparator
- Suitable for pulse counting
- Suitable for RPM measurement
- Non-contact detection
- Compact size
- Commonly used with Arduino and other microcontrollers

**Operating Voltage:**  
- Common FC-03 modules: **3.3V – 5V**
- Check your specific module before applying power.

**Output:**
- **D0:** Digital pulse output
- **A0:** Analog output

**Optical Slot:**  
- Approximately **5 mm** on common FC-03 modules

---

## 🧠 How the Sensor Works

The FC-03 uses an infrared emitter and receiver arranged across
an optical slot.

### Basic Working

1. The IR emitter continuously produces infrared light.
2. The phototransistor receives the IR light.
3. When the optical path is clear, the receiver detects the IR signal.
4. When an object passes through the slot, the IR beam is interrupted.
5. The sensor output changes accordingly.
6. The LM393 comparator converts the sensor signal into a digital output.
7. Arduino detects these changes as pulses.

For speed measurement, a slotted disc can be attached to a rotating shaft.

Each interruption of the IR beam produces a pulse.

```text
Rotating Disc
      ↓
 ┌─────────────┐
 │  █   █   █  │
 │  █   █   █  │
 └─────────────┘
       ↓
   IR Sensor
       ↓
     D0 Pulse
       ↓
     Arduino
       ↓
   RPM / Speed
