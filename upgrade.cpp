#include <TM1637Display.h>

// HC-SR04 ultrasonic sensor
#define TRIG_PIN 3
#define ECHO_PIN 2

// MH-FMD buzzer
#define BUZZER_PIN 7

// TM1637 display
#define CLK_PIN 10
#define DIO_PIN 11

// Buzzer configuration:
// 0 = Active buzzer
// 1 = Passive buzzer
#define BUZZER_MODE 0

TM1637Display display(CLK_PIN, DIO_PIN);

// Display four dashes when no valid reading is available
const uint8_t DASHES[] = {
  0x40, 0x40, 0x40, 0x40
};

// --------------------------------
// Measure distance using HC-SR04
// --------------------------------
long getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
      pulseIn(ECHO_PIN, HIGH, 30000UL);

  if (duration == 0) {
    return -1;
  }

  long distance = (duration + 29) / 58;

  return distance;
}

// --------------------------------
// Buzzer ON/OFF control
// --------------------------------
void setBuzzer(bool state) {

#if BUZZER_MODE == 1

  // Passive buzzer
  if (state) {
    tone(BUZZER_PIN, 2000);
  } else {
    noTone(BUZZER_PIN);
    digitalWrite(BUZZER_PIN, HIGH);
  }

#else

  // Active, low-level-trigger buzzer
  digitalWrite(BUZZER_PIN, state ? LOW : HIGH);

#endif
}

// --------------------------------
// Control buzzer according to distance
// --------------------------------
void controlBuzzer(long distance) {

  static int currentZone = -1;
  static bool buzzerIsOn = false;
  static unsigned long lastChange = 0;

  unsigned long currentTime = millis();

  int zone;

  if (distance < 0 || distance > 100) {
    zone = 0;
  }
  else if (distance <= 20) {
    zone = 3;
  }
  else if (distance <= 50) {
    zone = 2;
  }
  else {
    zone = 1;
  }

  // No warning
  if (zone == 0) {

    if (currentZone != 0) {
      setBuzzer(false);
    }

    currentZone = 0;
    buzzerIsOn = false;
    return;
  }

  // Continuous sound below 20 cm
  if (zone == 3) {

    if (currentZone != 3) {
      setBuzzer(true);
    }

    currentZone = 3;
    buzzerIsOn = true;
    return;
  }

  // Start a new warning pattern immediately
  if (zone != currentZone) {

    currentZone = zone;
    buzzerIsOn = true;

    setBuzzer(true);

    lastChange = currentTime;
    return;
  }

  unsigned long onTime;
  unsigned long offTime;

  // 21 to 50 cm: fast beeping
  if (zone == 2) {
    onTime = 180;
    offTime = 180;
  }

  // 51 to 100 cm: slow beeping
  else {
    onTime = 120;
    offTime = 880;
  }

  unsigned long interval =
      buzzerIsOn ? onTime : offTime;

  // Change buzzer state when the interval ends
  if (currentTime - lastChange >= interval) {

    buzzerIsOn = !buzzerIsOn;

    setBuzzer(buzzerIsOn);

    lastChange = currentTime;
  }
}

// --------------------------------
// Setup
// --------------------------------
void setup() {

  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // LOW-level trigger buzzer: HIGH is OFF
  digitalWrite(BUZZER_PIN, HIGH);
  pinMode(BUZZER_PIN, OUTPUT);

  display.setBrightness(7);
  display.setSegments(DASHES);

  Serial.println("Smart Blind Stick Started");
}

// --------------------------------
// Main program
// --------------------------------
void loop() {

  long distance = getDistance();

  if (distance >= 0 && distance <= 400) {

    display.showNumberDec(distance, true);

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

  } else {

    display.setSegments(DASHES);

    Serial.println("No valid distance reading");
  }

  // Control buzzer
  controlBuzzer(distance);

  delay(60);
}


explain this line by line
