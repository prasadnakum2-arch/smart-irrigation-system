
/*
  SMART IRRIGATION SYSTEM
  Arduino Uno + Potentiometer + LED

  Potentiometer simulates soil moisture sensor.
  LED represents water pump.
*/

const int moisturePin = A0;
const int pumpPin = 8;

int moistureValue = 0;
int moisturePercent = 0;

// Threshold values
const int pumpOnThreshold = 35;
const int pumpOffThreshold = 45;

bool pumpStatus = false;

void setup() {
  pinMode(moisturePin, INPUT);
  pinMode(pumpPin, OUTPUT);

  digitalWrite(pumpPin, LOW);

  Serial.begin(9600);

  Serial.println("SMART IRRIGATION SYSTEM");
  Serial.println("-----------------------");
}

void loop() {

  // Read soil moisture sensor
  moistureValue = analogRead(moisturePin);

  // Convert sensor value into moisture percentage
  // Higher analog value = drier soil
  moisturePercent = map(moistureValue, 1023, 0, 0, 100);

  moisturePercent = constrain(moisturePercent, 0, 100);

  // Automatic irrigation control with hysteresis
  if (moisturePercent < pumpOnThreshold) {
    pumpStatus = true;
  }
  else if (moisturePercent > pumpOffThreshold) {
    pumpStatus = false;
  }

  // Control water pump
  digitalWrite(pumpPin, pumpStatus ? HIGH : LOW);

  // Display results
  Serial.print("Sensor Value: ");
  Serial.print(moistureValue);

  Serial.print(" | Moisture: ");
  Serial.print(moisturePercent);
  Serial.print("%");

  Serial.print(" | Pump: ");

  if (pumpStatus) {
    Serial.println("ON");
  }
  else {
    Serial.println("OFF");
  }

  delay(1000);
}
