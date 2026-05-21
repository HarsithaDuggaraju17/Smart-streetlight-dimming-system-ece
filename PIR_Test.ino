
const int pirPin = 19;
const int ledPin = 2;

void setup() {
  Serial.begin(9600);
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  int motion = digitalRead(pirPin);

  if (motion == HIGH) {
    digitalWrite(ledPin, HIGH); // FULL ON
    Serial.println("Motion Detected");
  } else {
    digitalWrite(ledPin, LOW);  // OFF
    Serial.println("No Motion");
  }

  delay(500);
}

