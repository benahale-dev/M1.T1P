// TaskM1.cpp – 2/4 QP: Interrupt-based Motion Detection + Slide Switch Control

// Pin assignments
const int switchPin = 2;      // Slide switch input
const int pirPin = 3;         // PIR motion sensor (interrupt)
const int motionLed = 12;     // Always on with motion
const int systemLed = 13;     // On only if motion + switch

// State flag set by interrupt
volatile bool motionDetected = false;

void setup() {
  Serial.begin(9600);
  Serial.println("System Starting...");

  pinMode(switchPin, INPUT);   // Slide switch (connected between 5V/GND)
  pinMode(pirPin, INPUT);      // PIR sensor
  pinMode(motionLed, OUTPUT);
  pinMode(systemLed, OUTPUT);

  // Attach interrupt on PIR rising edge (motion starts)
  attachInterrupt(digitalPinToInterrupt(pirPin), handleMotion, RISING);

  Serial.println("System Ready.");
}

void loop() {
  // Read slide switch state
  bool switchOn = digitalRead(switchPin) == HIGH;

  // Reset motionDetected flag when PIR output goes LOW (motion has ended)
  if (motionDetected && digitalRead(pirPin) == LOW) {
    motionDetected = false;
  }

  // LED on pin 12: ON if motion is detected
  digitalWrite(motionLed, motionDetected ? HIGH : LOW);

  // LED on pin 13: ON only if motion + system armed
  if (motionDetected && switchOn) {
    digitalWrite(systemLed, HIGH);
    Serial.println("Motion + Switch ON = System Armed");
  } else {
    digitalWrite(systemLed, LOW);
  }

  // Serial debug
  Serial.print("Switch: ");
  Serial.print(switchOn ? "ON" : "OFF");
  Serial.print(" | Motion: ");
  Serial.println(motionDetected ? "YES" : "NO");

  delay(1000); // Avoid spamming Serial Monitor
}

// ISR: Triggered when motion starts
void handleMotion() {
  motionDetected = true;
}