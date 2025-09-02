// Pin definitions
const int tempPin = A0;   // Temperature sensor output connected to A0
const int ledPin = 8;     // LED connected to digital pin 8
const int buzzerPin = 9;  // Buzzer connected to digital pin 9

// Temperature thresholds (in Celsius)
const float thresholdTemp = 37.6;
const float criticalTemp  = 40.6;

// Sensor calibration (adjust according to your sensor type)
float voltageToTemp(float voltage) {
  // For LM35: 10mV per °C → Temp = voltage (in V) * 100
  return (voltage - 0.5) * 100.0;           
}

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  // Read temperature from sensor
  int sensorValue = analogRead(tempPin);
  float voltage = sensorValue * (5.0 / 1024.0);
  float temperature = voltageToTemp(voltage);

  Serial.print("Temperature: ");
  Serial.println(temperature);

  if (temperature >= criticalTemp) {
    // Blink/buzz thrice
    alertPattern(3);
  } else if (temperature >= thresholdTemp) {
    // Blink/buzz twice
    alertPattern(2);
  } else {
    // Safe → turn off LED and buzzer
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
  }

  delay(500); // Small delay before next reading
}

// Function to blink LED and buzz buzzer n times
void alertPattern(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(ledPin, HIGH);
    digitalWrite(buzzerPin, HIGH);
    delay(300);
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
    delay(300);
  }
}
