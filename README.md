# KY-038 Sound-Controlled LED

A sound detection project built using an Arduino Uno and a KY-038 microphone sound sensor module.

The project uses sound detections to control a red LED through a simple counting system. Rather than distinguishing between different sounds, the Arduino counts detection events within a fixed time window.

## Project Overview

The original objective was to turn an LED ON using a clap and OFF using a snap.

During development, we encountered sensor sensitivity issues and hardware connection problems. The original approach was eventually modified into a sound-counting system.

## Components Used

- Arduino Uno
- KY-038 sound sensor module
- Red LED
- Current-limiting resistor
- Jumper wires
- Breadboard

## Circuit Connections

| Component | Arduino Pin |
|---|---|
| KY-038 VCC | 5V |
| KY-038 GND | GND |
| KY-038 Digital Output (DO) | D2 |
| KY-038 Analog Output (AO) | Not connected |
| LED Anode | D8 |
| LED Cathode | GND (through resistor) |

## How It Works

The KY-038 detects sound through its microphone and provides a digital output based on the sensitivity threshold configured using its onboard potentiometer.

The Arduino monitors the digital output on pin D2.

When the output transitions from HIGH to LOW, a sound detection is registered.

The system then counts detections within a two-second window.

### LED Control Logic

| Number of detections | LED behaviour |
|---|---|
| 0 | Previous state maintained |
| 1 | LED turns ON |
| 2 or more | LED turns OFF |

## Programming Logic

The project uses several programming concepts:

- **Edge detection:** Identifies a new sound event when the digital signal transitions from HIGH to LOW.
- **Cooldown period:** A 250 ms cooldown prevents immediate repeated detections.
- **Time window:** A two-second interval determines how many detections have occurred.
- **State management:** A Boolean variable maintains the LED's current state between detection windows.

The Serial Monitor displays individual detection counts, the final count for each window, and the current LED state.

## Debugging and Development

Several issues were encountered during development:

1. The original sensor module's sensitivity adjustment was not functioning properly, so the module was replaced.
2. The replacement sensor required further sensitivity adjustment.
3. The LED initially failed to respond, leading to code troubleshooting.
4. The LED was switched from red to green during testing, under the assumption that the original LED was faulty.
5. The actual issue was an incorrect ground connection.

After these problems were resolved, we changed the original project idea to the  final sound-counting system.

## What I Learned

- Working with the KY-038 sound sensor.
- Adjusting digital sound detection sensitivity.
- Reading digital input signals using Arduino.
- Implementing edge detection and cooldown logic.
- Using `millis()` for non-blocking time intervals.
- Controlling an LED using conditional logic and state management.
- Troubleshooting hardware connections and sensor behaviour.

## Problems

- The system detects sound events, not specific sounds or spoken commands.
- Detection depends on the sensor's sensitivity threshold and surrounding noise.
- The KY-038's digital output is used for the control logic; its analogue output is not currently utilised.

## What I could've done better

- Implement more reliable sound detection.
- Explore analogue sound readings.
- Experiment with different detection thresholds.
- Develop more complex sound-controlled interactions.

---

**Built and documented by MTM Builds.**
