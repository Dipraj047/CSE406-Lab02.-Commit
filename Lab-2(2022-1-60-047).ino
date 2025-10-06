// Define the analog pin where the sensor is connected
const int sensorPin = A0;
// Define buzzer pin
const int buzzerPin = 9;

// Calibrated min and max raw sensor values
const int minDryValue = 200;
const int maxSubmergedValue = 800;

// Water level thresholds
const int LOW_LEVEL = 25;
const int MEDIUM_LEVEL = 75;
const int HIGH_LEVEL = 95;

int previousLevel = -1;
int lastAlarm = 0;  // 0 = none, 1 = low, 2 = medium, 3 = high

void setup() {
  Serial.begin(9600);
  pinMode(buzzerPin, OUTPUT);
  noTone(buzzerPin);  // Make sure buzzer is off initially
}

void loop() {
  int rawSensorValue = analogRead(sensorPin);
  int percentage = map(rawSensorValue, minDryValue, maxSubmergedValue, 0, 100);
  percentage = constrain(percentage, 0, 100);

  int rateOfChange = 0;
  if (previousLevel != -1) {
    rateOfChange = percentage - previousLevel;
  }
  previousLevel = percentage;

  // Print for Serial Plotter
  Serial.print(percentage);
  Serial.print(",");
  Serial.println(rateOfChange);

  // Check thresholds and trigger alarms & buzzer
  if (percentage >= HIGH_LEVEL && lastAlarm != 3) {
    Serial.println("ALARM: HIGH WATER LEVEL reached!");
    tone(buzzerPin, 1000);  // Play tone at 1000 Hz
    lastAlarm = 3;
  }
  else if (percentage >= MEDIUM_LEVEL && percentage < HIGH_LEVEL && lastAlarm != 2) {
    Serial.println("ALERT: MEDIUM WATER LEVEL reached.");
    tone(buzzerPin, 700);   // Play tone at 700 Hz
    lastAlarm = 2;
  }
  else if (percentage >= LOW_LEVEL && percentage < MEDIUM_LEVEL && lastAlarm != 1) {
    Serial.println("Warning: LOW WATER LEVEL reached.");
    tone(buzzerPin, 400);   // Play tone at 400 Hz
    lastAlarm = 1;
  }
  else if (percentage < LOW_LEVEL && lastAlarm != 0) {
    Serial.println("Water level is below LOW LEVEL threshold.");
    noTone(buzzerPin);      // Stop the buzzer
    lastAlarm = 0;
  }

  delay(100);
}
