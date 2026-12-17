/*
 * Digital Ultrasonic Distance Meter with 7-Segment Output
 * HC-SR04 ultrasonic sensor + TM1637 4-digit 7-segment display on Arduino UNO
 * Computer Organization & Architecture (BTS30101), Brainware University
 */
#include <Arduino.h>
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

  display.setBrightness(7);   // max brightness
  display.clear();
}

void loop() {
  // 10 us trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Echo pulse width in microseconds (30 ms timeout, about 5 m)
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);

  if (duration == 0) {
    display.showNumberDec(0, true);
    Serial.println("No echo detected");
  } else {
    // distance (cm) = duration / 58, rounded to nearest
    int distance = (duration + 29) / 58;
    display.showNumberDec(distance, true);
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }
  delay(300);
}
