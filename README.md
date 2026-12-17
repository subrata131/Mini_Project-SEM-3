# Digital Ultrasonic Distance Meter with 7-Segment Output

A non-contact distance meter built with an **HC-SR04 ultrasonic sensor**, an **Arduino UNO** and a **TM1637 4-digit 7-segment display**. The sensor measures the round-trip time of an ultrasonic pulse, the Arduino converts it to centimetres, and the result is shown on the display and the Serial Monitor.

> Course project: **Computer Organization & Architecture (BTS30101)**, Brainware University, 2025–26

---

## Table of Contents

- [How It Works](#how-it-works)
- [Block Diagram](#block-diagram)
- [Components](#components)
- [Circuit Connections](#circuit-connections)
- [Arduino Code](#arduino-code)
- [Output](#output)
- [Advantages and Limitations](#advantages-and-limitations)
- [Real-Life Applications](#real-life-applications)
- [Getting Started](#getting-started)
- [Team](#team)

---

## How It Works

1. **Trigger:** the Arduino sends a 10 µs HIGH pulse to the sensor's `TRIG` pin.
2. **Transmit:** the sensor sends out a burst of ultrasonic waves.
3. **Reflect:** the waves bounce off the object and return.
4. **Echo:** the sensor holds the `ECHO` pin HIGH for the round-trip time, which the Arduino measures.

```
Distance = (Time × Speed of Sound) / 2
```

With the speed of sound at about 343 m/s, this simplifies to:

```
Distance (cm) = Echo pulse width (µs) / 58
```

## Block Diagram

```
Ultrasonic Sensor → Echo Signal → Controller → Counter & Calc → 7-Seg Decoder → 7-Seg Display
```

## Components

| Component | Purpose |
|---|---|
| HC-SR04 Ultrasonic Sensor | Sends and receives ultrasonic waves |
| Arduino UNO | Triggers the sensor, times the echo and calculates distance |
| TM1637 4-digit 7-segment display | Decodes and shows the measured distance |
| 5 V supply (USB) | Powers the whole circuit |
| Jumper wires and breadboard | Connections |

## Circuit Connections

**HC-SR04 to Arduino**

| HC-SR04 | Arduino |
|---|---|
| VCC | 5V |
| TRIG | D3 |
| ECHO | D2 |
| GND | GND |

**TM1637 display to Arduino**

| TM1637 | Arduino |
|---|---|
| VCC | 5V |
| CLK | D10 |
| DIO | D11 |
| GND | GND |

## Arduino Code

Requires the **TM1637Display** library (`Sketch → Include Library → Manage Libraries → "TM1637"` by Avishay Orpaz).

```cpp
#include <TM1637Display.h>

#define TRIG_PIN 3
#define ECHO_PIN 2

#define CLK_PIN 10
#define DIO_PIN 11

TM1637Display display(CLK_PIN, DIO_PIN);

void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  display.setBrightness(7);
  display.clear();
}

void loop() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
    pulseIn(ECHO_PIN, HIGH, 30000UL);

  if (duration == 0) {
    display.showNumberDec(0, true);
    Serial.println("No echo detected");
  } else {
    int distance = (duration + 29) / 58;
    display.showNumberDec(distance, true);
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }
  delay(300);
}
```

## Output

- **7-segment display:** shows the distance in centimetres, for example `0025`.
- **Serial Monitor (9600 baud):** prints `Distance: 25 cm`, or `No echo detected` if nothing is in range.
- Readings update every 300 ms.

## Advantages and Limitations

**Advantages**
- Cost-effective: simple, low-cost system
- High speed: fast distance measurement
- Clear readout: direct digital output
- Versatile: useful for real-time applications

**Limitations**
- Limited measurement range
- Affected by temperature and air conditions
- Soft or irregular surfaces reduce accuracy

## Real-Life Applications

- Robotics: obstacle detection and navigation
- Parking assistance: vehicle proximity alerts
- Automatic doors: touchless entry detection
- Water-level monitoring: non-contact tank level sensing
- Industrial automation: object positioning
- Smart blind stick: obstacle alerts for visually impaired users

## Getting Started

1. Wire the circuit as shown in [Circuit Connections](#circuit-connections).
2. Install the **TM1637Display** library in the Arduino IDE.
3. Open the sketch, select **Arduino UNO** and the correct port, then click **Upload**.
4. Open the Serial Monitor at **9600 baud** and move an object in front of the sensor.

## Team

| Name | Student Code |
|---|---|
| Akash Ojha | BWU/BTS/25/212 |
| Subrata Das | BWU/BTS/25/131 |
| Anjan Hatai | BWU/BTS/25/211 |
| Nilanjan Nath | BWU/BTS/25/182 |
| Satyabrato Dutta | BWU/BTS/25/198 |

Brainware University, Year 2025–26
