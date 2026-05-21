
// Pin Definitions
const int ldrPin = 32;   // LDR DO connected to GPIO 32
const int ledPin = 2;    // LED connected to GPIO 2

void setup() {
  Serial.begin(9600);
  delay(1000);

  pinMode(ldrPin, INPUT);
  pinMode(2, OUTPUT);

  Serial.println("=== LDR Smart Lighting System ===");
}

void loop() {
  int ldrState = digitalRead(ldrPin);

  if (ldrState == HIGH) {
    // DARK CONDITION
    digitalWrite(ledPin, HIGH);

    Serial.println(" DARK detected → Street Light ON");
    Serial.println("Importance: Saves energy by lighting only at night");
  } 
  else {
    // BRIGHT CONDITION
    digitalWrite(ledPin, LOW);

    Serial.println("BRIGHT detected → Street Light OFF");
    Serial.println("Importance: Prevents unnecessary power usage in daytime");
  }

  Serial.println("-----------------------------------");
  delay(1000);
}
