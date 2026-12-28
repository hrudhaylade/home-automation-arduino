#include <EEPROM.h>

// --- RPM Variables ---
volatile int pulseCounter = 0;
// --- IMPORTANT: CHANGE '20' TO MATCH THE SLOTS ON YOUR MOTOR'S DISC ---
const int pulsesPerRevolution = 20; 
unsigned long previousRpmTime = 0;
int motorRPM = 0;

// --- Structures ---
struct Device {
  int pin;
  bool isActive;
};

struct Sensor {
  int trigPin;
  int echoPin;
};

struct PasswordSystem {
  int correctPassword[4];
  int enteredPassword[4];
  int attempts;
  bool passwordEntered;
  bool systemActive;
};

// --- Function Prototypes ---
void activateDevice(Device *device);
bool enterPassword(int attempt);
void controlLightBasedOnDistance();
void controlMotorBasedOnTemperature();
void changePasswordMode();
// void calculateAndPrintRPM(); // <-- This function is now removed
void countPulse();

// --- Admin password to trigger change mode ---
const int adminPassword[4] = {1, 1, 1, 1};

// --- Component Initialization ---
PasswordSystem passwordSystem = { {0}, {0}, 0, false, true };
Device led = {9, false};
Device buzzer = {10, false};
Device distanceLED = {8, false};
Device motor = {6, false};
Sensor ultrasonic = {11, 12};
int tempPin = A0;
const int switchPins[] = {2, 3, 4, 5};
const int overrideSwitch = 7;


void setup() {
  Serial.begin(9600);

  // Initialize inputs
  for (int i = 0; i < 4; i++) {
    pinMode(switchPins[i], INPUT);
  }
  pinMode(overrideSwitch, INPUT_PULLUP);

  // Initialize outputs
  pinMode(led.pin, OUTPUT);
  pinMode(buzzer.pin, OUTPUT);
  pinMode(ultrasonic.trigPin, OUTPUT);
  pinMode(ultrasonic.echoPin, INPUT);
  pinMode(distanceLED.pin, OUTPUT);
  pinMode(motor.pin, OUTPUT);
  
  // --- Setup for RPM Sensor on Pin 2 ---
  pinMode(2, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(2), countPulse, RISING);

  // --- Load password from EEPROM ---
  if (EEPROM.read(0) != 123) {
    Serial.println("First Run: Saving default password (1011)...");
    EEPROM.write(1, 1); EEPROM.write(2, 0); EEPROM.write(3, 1); EEPROM.write(4, 1);
    EEPROM.write(0, 123);
  }
  Serial.println("Loading password from EEPROM...");
  for (int i = 0; i < 4; i++) {
    passwordSystem.correctPassword[i] = EEPROM.read(i + 1);
  }
}

// --- Interrupt Service Routine (ISR) for RPM ---
void countPulse() {
  pulseCounter++;
}

void loop() {
  // Check for the admin password trigger
  bool isAdminTrigger = true;
  for(int i = 0; i < 4; i++) {
    if(digitalRead(switchPins[i]) != adminPassword[i]) {
      isAdminTrigger = false;
      break;
    }
  }
  if (isAdminTrigger) {
    delay(1000);
    changePasswordMode();
  }

  // Normal program flow
  if (passwordSystem.systemActive && !passwordSystem.passwordEntered) {
    if (enterPassword(0)) {
      passwordSystem.passwordEntered = true;
      activateDevice(&led);
    } else if (passwordSystem.systemActive) {
      delay(5000);
    }
  }
  
  if (passwordSystem.passwordEntered) {
    controlLightBasedOnDistance();
    // calculateAndPrintRPM(); // <-- MODIFIED: This call is now removed from the loop
  }
}

void changePasswordMode() {
  Serial.println("\n--- ADMIN MODE: CHANGE PASSWORD ---");
  Serial.println("Set the new password with the switches now.");
  tone(buzzer.pin, 800, 200);

  while (true) {
    int newPassword[4];
    bool hasChanged = false;
    for (int i = 0; i < 4; i++) {
      newPassword[i] = digitalRead(switchPins[i]);
      if (newPassword[i] != adminPassword[i]) {
        hasChanged = true;
      }
    }

    if (hasChanged) {
      Serial.print("New password saved as: ");
      for (int i = 0; i < 4; i++) {
        EEPROM.write(i + 1, newPassword[i]);
        passwordSystem.correctPassword[i] = newPassword[i];
        Serial.print(newPassword[i]);
      }
      Serial.println();
      tone(buzzer.pin, 1500, 500);
      Serial.println("Password saved! System is re-locking.");
      delay(2000);
      return;
    }
    delay(100);
  }
}

bool enterPassword(int attempt) {
  if (attempt >= 3) {
    Serial.println("Maximum attempts reached. System locked.");
    passwordSystem.systemActive = false;
    return false;
  }
  for (int i = 0; i < 4; i++) {
    passwordSystem.enteredPassword[i] = digitalRead(switchPins[i]);
  }
  bool isCorrect = true;
  for (int i = 0; i < 4; i++) {
    if (passwordSystem.enteredPassword[i] != passwordSystem.correctPassword[i]) {
      isCorrect = false;
      break;
    }
  }
  if (isCorrect) {
    Serial.println("Correct Password");
    tone(buzzer.pin, 1000, 500);
    return true;
  } else {
    Serial.println("Incorrect Password. Try Again.");
    tone(buzzer.pin, 500, 500);
    delay(5000);
    return enterPassword(attempt + 1);
  }
}

void activateDevice(Device *device) {
  Serial.println("Home Devices Activated!");
  digitalWrite(device->pin, HIGH);
}

void controlLightBasedOnDistance() {
  if (digitalRead(overrideSwitch) == LOW) {
    digitalWrite(distanceLED.pin, LOW);
    analogWrite(motor.pin, 0);
    return;
  }

  digitalWrite(ultrasonic.trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(ultrasonic.trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(ultrasonic.trigPin, LOW);

  long duration = pulseIn(ultrasonic.echoPin, HIGH);
  int distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.println(distance);

  if (distance > 0 && distance <= 314) {
    digitalWrite(distanceLED.pin, HIGH);
    controlMotorBasedOnTemperature();
  } else {
    digitalWrite(distanceLED.pin, LOW);
    analogWrite(motor.pin, 0);
  }
  delay(1000);
}

void controlMotorBasedOnTemperature() {
  int tempValue = analogRead(tempPin);
  float voltage = tempValue * (5.0 / 1024.0);
  // Corrected formula for a TMP36 sensor
  float temperature = (voltage - 0.5) * 100.0;

  Serial.print("Temperature: ");
  Serial.println(temperature, 1);

  int motorSpeed = map(temperature, 20, 40, 80, 255);
  motorSpeed = constrain(motorSpeed, 0, 255);
  analogWrite(motor.pin, motorSpeed);
  
  // --- MODIFIED: RPM calculation logic is now inside this function ---
  if (millis() - previousRpmTime >= 1000) {
    noInterrupts();
    motorRPM = (pulseCounter * 60) / pulsesPerRevolution;
    pulseCounter = 0;
    interrupts();
    previousRpmTime = millis();

    if (motorRPM > 0) {
        Serial.print("Motor RPM: ~");
        Serial.println(motorRPM);
    }
  }
}