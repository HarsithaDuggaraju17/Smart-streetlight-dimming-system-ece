
const int relayPin = 26; 

void setup() {
  Serial.begin(9600);
  delay(1000);

  pinMode(relayPin, OUTPUT);

  // Start with relay OFF
  digitalWrite(relayPin, HIGH);

  Serial.println("Relay Test Started...");
}

void loop() {
  // Turn relay ON
  digitalWrite(relayPin, LOW);   // Active LOW
  Serial.println("Relay ON (Device ON)");
  delay(3000);

  // Turn relay OFF
  digitalWrite(relayPin, HIGH);
  Serial.println("Relay OFF (Device OFF)");
  delay(3000);
}
