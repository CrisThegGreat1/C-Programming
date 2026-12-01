


// Arduino pin 2 sends binary data to the 74HC595.
const int DATA_PIN = 2;

// Arduino pin 3 controls the storage/latch register.
const int LATCH_PIN = 3;

// Arduino pin 4 generates shift-register clock pulses.
const int CLOCK_PIN = 4;


// Arduino pin 5 sends the ultrasonic trigger signal.
const int TRIG_PIN = 5;

// Arduino pin 6 receives the returning echo signal.
const int ECHO_PIN = 6;


// Array containing the four digit-selection pins.
// Digit 1 connects to Arduino pin 9.
// Digit 2 connects to Arduino pin 10.
// Digit 3 connects to Arduino pin 11.
// Digit 4 connects to Arduino pin 12.
const int DIGIT_PINS[4] = {12, 11, 10, 9};

// LOW activates a digit on our common-cathode display.
const int DIGIT_ON = LOW;

// HIGH deactivates a digit on our display.
const int DIGIT_OFF = HIGH;


// Array stores binary patterns for numbers 0-9.
// Each bit controls one LED segment.
// Bit order: DP G F E D C B A
// 1 = Segment ON.
// 0 = Segment OFF.

const byte numbers[10] = {

  B00111111, // 0: Segments A,B,C,D,E,F ON

  B00000110, // 1: Segments B,C ON

  B01011011, // 2: Segments A,B,D,E,G ON

  B01001111, // 3: Segments A,B,C,D,G ON

  B01100110, // 4: Segments B,C,F,G ON

  B01101101, // 5: Segments A,C,D,F,G ON

  B01111101, // 6: Segments A,C,D,E,F,G ON

  B00000111, // 7: Segments A,B,C ON

  B01111111, // 8: All seven segments ON

  B01101111  // 9: Segments A,B,C,D,F,G ON

};


// Stores the distance currently shown on the display.
int displayValue = 0;

// Stores the time of the previous sensor measurement.
unsigned long lastMeasurement = 0;

// Time interval between measurements in milliseconds.
const unsigned long MEASURE_INTERVAL = 100;


// Prevents multiple digits from being active together.
void disableDigits() {

  // Repeat for each of the four digit positions.
  for (int i = 0; i < 4; i++) {

    // Turn the currently selected digit OFF.
    digitalWrite(DIGIT_PINS[i], DIGIT_OFF);

  }
}

// Sends an 8-bit pattern to the 74HC595.
void sendSegments(byte pattern) {

  // Set latch LOW before transmitting new data.
  digitalWrite(LATCH_PIN, LOW);

  // Send 8 bits through DATA_PIN.
  // CLOCK_PIN synchronizes each transmitted bit.
  // MSBFIRST sends the most significant bit first.
  shiftOut(DATA_PIN, CLOCK_PIN,
           MSBFIRST, pattern);

  // Set latch HIGH to update the output pins.
  digitalWrite(LATCH_PIN, HIGH);

}

/*
  FUNCTION: REFRESH FOUR-DIGIT DISPLAY

  Displays a number with one decimal place.

  Example:
  value = 147
  Display = 014.7

  The decimal point is activated
  on the third digit.
*/

void refreshDisplay(int value) {

  // Extract the thousands position.
  int thousands = (value / 1000) % 10;

  // Extract the hundreds position.
  int hundreds = (value / 100) % 10;

  // Extract the tens position.
  int tens = (value / 10) % 10;

  // Extract the ones position.
  int ones = value % 10;

  // Store the four numerical digits.
  int digitValues[4] = {
    thousands,
    hundreds,
    tens,
    ones
  };

  // Cycle through the four display positions.
  for (int i = 0; i < 4; i++) {

    // Disable all digits to prevent ghosting.
    disableDigits();

    // Get the segment pattern for this digit.
    byte pattern = numbers[digitValues[i]];

    // Check if we are displaying digit 3.
    // Array index 2 represents the third digit.
    if (i == 2) {

      // Activate the decimal point (bit 7).
      // 0x80 = B10000000.
      // OR combines the decimal point with
      // the existing numerical segment pattern.
      pattern = pattern | B10000000;

    }

    // Send the pattern to the shift register.
    sendSegments(pattern);

    // Turn on the selected digit.
    digitalWrite(DIGIT_PINS[i], DIGIT_ON);

    // Keep the digit illuminated for 2 ms.
    delayMicroseconds(2000);

    // Turn the digit off before moving on.
    digitalWrite(DIGIT_PINS[i], DIGIT_OFF);

  }



  // Cycle through all four digit positions.
  for (int i = 0; i < 4; i++) {

    // Turn all digits OFF before changing segments.
    // This helps prevent unwanted segment illumination.
    disableDigits();

    // Look up the binary pattern for the selected digit.
    // Send that pattern to the shift register.
    sendSegments(numbers[digitValues[i]]);

    // Activate the current digit position.
    digitalWrite(DIGIT_PINS[i], DIGIT_ON);

    // Keep this digit illuminated for 2000 microseconds.
    // 2000 microseconds = 2 milliseconds.
    delayMicroseconds(2000);

    // Turn the current digit OFF.
    digitalWrite(DIGIT_PINS[i], DIGIT_OFF);

  }

  // The rapid switching between digits is called
  // multiplexing. It makes all four digits appear
  // illuminated simultaneously.
}



// Returns the measured distance in centimeters.
float measureDistance() {

  // Set trigger pin LOW to initialize the sensor.
  digitalWrite(TRIG_PIN, LOW);

  // Wait 2 microseconds before triggering.
  delayMicroseconds(2);

  // Set trigger pin HIGH to initiate measurement.
  digitalWrite(TRIG_PIN, HIGH);

  // Maintain HIGH for 10 microseconds.
  delayMicroseconds(10);

  // Return trigger pin LOW to finish the pulse.
  digitalWrite(TRIG_PIN, LOW);

  // Measure how long ECHO_PIN remains HIGH.
  // pulseIn() returns the duration in microseconds.
  // 30000UL sets a maximum wait of 30 milliseconds.
  unsigned long duration =
    pulseIn(ECHO_PIN, HIGH, 30000UL);

  // Check whether the sensor received an echo.
  if (duration == 0) {

    // Return -1 to indicate an invalid measurement.
    return -1;

  }

  // Convert the echo duration into distance.
  // 0.0343 represents sound speed in cm/microsecond.
  // Divide by 2 because sound travels to the
  // object and then returns to the sensor.
  float distance = duration * 0.0343 / 2.0;

  // Return the calculated distance in centimeters.
  return distance;

}

// setup() executes once when the Arduino starts.
void setup() {

  // Initialize serial communication at 9600 baud.
  Serial.begin(9600);

  // Configure shift-register control pins as outputs.
  pinMode(DATA_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);

  // Configure the ultrasonic trigger as an output.
  pinMode(TRIG_PIN, OUTPUT);

  // Configure the ultrasonic echo as an input.
  pinMode(ECHO_PIN, INPUT);

  // Keep the trigger LOW until a measurement begins.
  digitalWrite(TRIG_PIN, LOW);

  // Configure all four digit-selection pins as outputs.
  for (int i = 0; i < 4; i++) {

    pinMode(DIGIT_PINS[i], OUTPUT);

  }

  // Turn off all digit positions initially.
  disableDigits();

  // Clear the shift-register outputs.
  sendSegments(0);

}


// loop() executes repeatedly while Arduino is powered.

/*
  MAIN LOOP FUNCTION

  Purpose:
  1. Measure distance using the HC-SR04.
  2. Convert the measurement into centimeters.
  3. Update the four-digit 7-segment display.
  4. Print the measurement to Serial Monitor.
*/

// loop() repeats continuously while Arduino is powered.

/*
  MAIN LOOP FUNCTION

  Measures distance using the HC-SR04
  and displays the result with
  one decimal place.
*/

void loop() {

  // Get the current Arduino runtime.
  unsigned long currentTime = millis();

  // Check whether 100 milliseconds have passed
  // since the previous measurement.
  if (currentTime - lastMeasurement >=
      MEASURE_INTERVAL) {

    // Save the current measurement time.
    lastMeasurement = currentTime;

    // Measure distance in centimeters.
    float distance = measureDistance();

    // Check for a valid sensor reading.
    if (distance >= 0) {

      // Multiply by 10 to preserve one decimal.
      // Example: 14.7 cm becomes 147.
      // Adding 0.5 rounds to the nearest tenth.
      int distanceTenths =
        (int)(distance * 10.0 + 0.5);

      // Restrict the number to four digits.
      // Maximum displayable distance: 999.9 cm.
      displayValue =
        constrain(distanceTenths, 0, 9999);

      // Print the measured distance.
      Serial.print("Distance: ");

      // Print one decimal place.
      Serial.print(distance, 1);

      // Print the measurement unit.
      Serial.println(" cm");

    } else {

      // Notify the user if no echo is detected.
      Serial.println("No echo detected");

      // Preserve the previous valid reading.
    }
  }

  // Continuously refresh the four-digit display.
  refreshDisplay(displayValue);

}



