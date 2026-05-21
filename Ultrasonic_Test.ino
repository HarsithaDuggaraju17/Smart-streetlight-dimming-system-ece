
// Pin Definitions
const int trigPin = 5;   // Connect to TRIG
const int echoPin = 18;  // Connect to ECHO (via voltage divider)

// Variables
long duration;
float distance;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.println("Ultrasonic Sensor Test Started...");
}

void loop() {
  // Ensure trigger is LOW initially
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  // Send 10 microsecond HIGH pulse to TRIG
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the time duration from ECHO
  duration = pulseIn(echoPin, HIGH);

  // Calculate distance (in cm)
  distance = duration * 0.034 / 2;

  // Print distance
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  delay(500); // small delay
}

