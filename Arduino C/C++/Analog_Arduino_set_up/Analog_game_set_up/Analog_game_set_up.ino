const int potPin = A5; // creats a integer around the name potPin and assigns its value to digtial pin A5
const int ledPin = 10; // creates a integer around the nake LEDpin and assigns it to the digtal pin 10 

int potValue = 0; // creates a integer for the word potvalue and assigns its value to 0 these following 0's represent the start point
int targetValue = 0; // this creates a integer for the word target value and assigns its value to 0 
int difference = 0; // creates a integer for the word difference and assign its value to 0 
int blinkDelay = 0; // creates a integer for the word blinkdealy and assigns its value to 0 as well 

void setup() { // sets up a function 
  pinMode(ledPin, OUTPUT); // assigns the ledpin 10 as an output pin

  // Generates a random value from 0 to 1023 and assign that number to the integer target value 
  targetValue = random(0, 1024);
}

void loop() { // creates a never ending cycle

  // Read potentiometer, Analogread means read and (potpin) means read the value of this integer which in this case is A5
  potValue = analogRead(potPin);

  // Find how far we are from the target, abs says find the difference between these two values, both integers in question have a value
  difference = abs(targetValue - potValue);

  // If we're very close to the target, keep LED on
  if (difference <= 5) {
    digitalWrite(ledPin, HIGH);
  }

  // Otherwise, blink the LED
  else {

    // Far away = long delay
    // Close = short delay
    blinkDelay = map(difference, 0, 1023, 50, 1000); // map the difference from our input min and max and convert it to a waiting time 
      // between 50ms and 1000ms, differnece is a integer, 0 is in corrsipondence with 50 and 1023 is in corispondence with 1000.
    digitalWrite(ledPin, HIGH); // if the difference is closer to 0 then blink faster with 50ms being the fastest
    delay(blinkDelay);

    digitalWrite(ledPin, LOW);// if the difference is closer to 1023 blink slower with the slowest being every 1000ms or 1s
    delay(blinkDelay);
  }
}
