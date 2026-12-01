
#include <DHT.h>

// ENGR 214 - Lab 10 Advanced Sensors
// Temperature-Humidity Compensated Distance

// ---------- PIN DEFINITIONS ----------
const int DHT_PIN = A5;
const int TRIG_PIN = 5;
const int ECHO_PIN = 6;

// ---------- SENSOR TYPE ----------
#define DHT_TYPE DHT11
DHT dht(DHT_PIN, DHT_TYPE);

// ---------- CONSTANTS ----------
const float BASE_SPEED = 331.4; //  Float is very similar to the Int fucntion only Flaot can use decimals
const float TEMP_COEFF = 0.606;
const float HUMIDITY_COEFF = 0.0124;
const float STANDARD_SPEED = 343.0;

const unsigned long ECHO_TIMEOUT = 30000; // a fancy version of int as well, it means no negative numbers and long integers
const int DELAY_TIME = 2000;

// ---------- SETUP ----------
void setup() {
  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  dht.begin(); // Prepares the communication between the DHT11 sensor and the computer 

  Serial.println("ENGR 214 - Lab 10");
  Serial.println("Temperature-Humidity Compensation");
}

// ---------- MAIN LOOP ----------
void loop() {

  // Read temperature in Celsius
  float temperature = dht.readTemperature();

  // Read relative humidity percentage
  float humidity = dht.readHumidity();

  // Check whether DHT11 readings are valid
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT11 reading failed!");
    delay(DELAY_TIME);
    return;
  }

  // Calculate adjusted speed of sound (m/s)
  float soundSpeed = BASE_SPEED +
                     TEMP_COEFF * temperature +
                     HUMIDITY_COEFF * humidity;

  // Send ultrasonic trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Measure echo duration in microseconds
  unsigned long duration =
      pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT);

  // Display environmental measurements
  Serial.println("-------------------------");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  Serial.print("Speed of Sound: ");
  Serial.print(soundSpeed, 2);
  Serial.println(" m/s");

  // Check whether an echo was received
  if (duration == 0) {
    Serial.println("No ultrasonic echo detected.");
  }
  else {

    // Calculate standard distance (cm)
    float standardDistance =
        duration * STANDARD_SPEED / 20000.0;

    // Calculate compensated distance (cm)
    float correctedDistance =
        duration * soundSpeed / 20000.0;

    // Display calculated distances
    Serial.print("Standard Distance: ");
    Serial.print(standardDistance, 2);
    Serial.println(" cm");

    Serial.print("Corrected Distance: ");
    Serial.print(correctedDistance, 2);
    Serial.println(" cm");

    Serial.print("Distance Difference: ");
    Serial.print(correctedDistance - standardDistance, 2);
    Serial.println(" cm");
  }

  // Wait before next measurement
  delay(DELAY_TIME);
}
