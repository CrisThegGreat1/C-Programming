
int ledPin = 3;  // Digital pin controlling the LED
int potPin = A2; // Analog pin reading the potentiometer

int targetNumber; // Stores the randomly generated number
int potValue;     // Stores the potentiometer reading
int difference;   // Stores the difference between the two numbers
int blinkSpeed;   // Stores the LED blinking delay in milliseconds

void setup() {  // Runs once when the Arduino starts

  pinMode(ledPin, OUTPUT); // Sets pin 6 as an output
  pinMode(potPin, INPUT);  // Sets A1 as an input

  Serial.begin(9600); // Starts serial communication at 9600 baud

  randomSeed(analogRead(A2)); // Uses an unused analog pin to help initialize randomness

  targetNumber = random(0, 1024); // Generates a random number from 0 to 1023

  Serial.print("Target Number: "); // Prints the target label
  Serial.println(targetNumber); // Displays the randomly generated number

} // Ends the setup function

void loop() { // Repeats continuously while the Arduino is powered

  potValue = analogRead(potPin); // Reads the potentiometer value from 0 to 1023

  Serial.print("Potentiometer Value: "); // Prints the potentiometer label
  Serial.println(potValue); // Displays the current potentiometer reading

  difference = abs(targetNumber - potValue); // Calculates the absolute difference

  if (difference <= 20) { // Checks whether the potentiometer matches the target with a difference of +- 20

    digitalWrite(ledPin, HIGH); // Keeps the LED turned ON

    Serial.println("Correct! LED stays ON."); // Prints a success message

    delay(100); // Waits 100 milliseconds before checking again

  } else { // Runs when the potentiometer does not match the target

    blinkSpeed = map(difference, 0, 1023, 50, 1000); // Converts the difference into a blinking delay

    digitalWrite(ledPin, HIGH); // Turns the LED ON

    delay(blinkSpeed); // Keeps the LED ON for the calculated delay

    digitalWrite(ledPin, LOW); // Turns the LED OFF

    delay(blinkSpeed); // Keeps the LED OFF for the calculated delay

  } // Ends the conditional statement

} // Ends the main loop
