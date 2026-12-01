const int trigPin = 9;
const int echoPin = 10;
const int ledPin = 3;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  float distance = duration * 0.0343 / 2.0;

  Serial.print("Distance: ");
  if (duration == 0) {
    Serial.println("No echo");
    digitalWrite(ledPin, LOW);
  } else {
    Serial.print(distance);
    Serial.println(" cm");

    if (distance <= 10.0) {
      digitalWrite(ledPin, HIGH);
    } else {
      digitalWrite(ledPin, LOW);
    }
  }

  delay(200); // Read sensor about every 200 ms
}
