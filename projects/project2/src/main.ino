void setup() {
  // Initialize serial communication at 9600 bits per second
  Serial.begin(9600);
}

void loop() {
  // Print a message to the serial monitor
  Serial.println("Hello from Project 2!");
  
  // Wait for a second
  delay(1000);
}