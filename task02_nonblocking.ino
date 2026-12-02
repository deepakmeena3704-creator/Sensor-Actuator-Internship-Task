// Task 02 - Timers and Non-Blocking Code
// Arduino Uno + HC-SR04 + LED
// Echo is connected to interrupt pin D2.

const int trigPin = 9;
const int echoPin = 2;
const int ledPin = 3;

volatile unsigned long echoStartMicros = 0;
volatile unsigned long capturedEchoDuration = 0;
volatile bool echoResultReady = false;

unsigned long lastTriggerMillis = 0;
unsigned long lastLedMillis = 0;
unsigned long lastSerialMillis = 0;

float distanceCm = -1.0;

const unsigned long sensorIntervalMs = 200;
const unsigned long ledIntervalMs = 50;
const unsigned long serialIntervalMs = 500;

void echoISR() {
  if (digitalRead(echoPin) == HIGH) {
    echoStartMicros = micros();
  } else {
    capturedEchoDuration = micros() - echoStartMicros;
    echoResultReady = true;
  }
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  digitalWrite(trigPin, LOW);

  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(echoPin), echoISR, CHANGE);
}

void loop() {
  unsigned long now = millis();

  // Trigger a distance measurement every 200 ms.
  if (now - lastTriggerMillis >= sensorIntervalMs) {
    lastTriggerMillis = now;

    digitalWrite(trigPin, LOW);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);  // Short pulse required by HC-SR04
    digitalWrite(trigPin, LOW);
  }

  // Safely copy the echo result captured by the interrupt.
  if (echoResultReady) {
    noInterrupts();
    unsigned long duration = capturedEchoDuration;
    echoResultReady = false;
    interrupts();

    if (duration > 0) {
      distanceCm = duration * 0.0343 / 2.0;
    }
  }

  // Update the LED every 50 ms.
  if (now - lastLedMillis >= ledIntervalMs) {
    lastLedMillis = now;

    if (distanceCm >= 0 && distanceCm <= 10.0) {
      digitalWrite(ledPin, HIGH);
    } else {
      digitalWrite(ledPin, LOW);
    }
  }

  // Print distance every 500 ms.
  if (now - lastSerialMillis >= serialIntervalMs) {
    lastSerialMillis = now;

    Serial.print("Distance: ");
    if (distanceCm < 0) {
      Serial.println("Waiting for echo");
    } else {
      Serial.print(distanceCm);
      Serial.println(" cm");
    }
  }
}
