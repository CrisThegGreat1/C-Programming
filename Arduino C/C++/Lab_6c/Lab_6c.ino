// RGB LED pins
int RedPin = 9; // creates a nickname for pin 9 which is our Red color 
int GreenPin = 6; // creates a nickname for pin 6 which is our green color
int BluePin = 5; // creates a nickname for pin 5 which is our blue color


int PhotoPin = A0; // creates a nickname for our photoresistor which is connected to our anaolog pin A0

// Light level thresholds
int lowThreshold = 1011; // Light level in my room when all lights are on, lower the number brighter the light
int mediumThreshold = 1017; // light level in my room when One light is off

// Duty cycle for soft blue
float BlueDutyCycle = 0.50; // Float lets you store decimals inside a nickname
// decimal represents the amount of time that spesfic color will be on
// Duty cycles for warm white
float WarmRedDutyCycle = 0.60;
float WarmGreenDutyCycle = 0.40;
float WarmBlueDutyCycle = 0.20;

void setup() // sets up everythig Its like our start function
{
  pinMode(RedPin, OUTPUT); // pinmode tells our pins what there gonna be
  pinMode(GreenPin, OUTPUT);// were setting all of these pins to output 
  pinMode(BluePin, OUTPUT);

  Serial.begin(9600); // this will be the comunication speed between the arduino and my comuter, 9600 bits per secound
}

void loop() // creates a never ending cycle 
{

  int lightLevel = analogRead(PhotoPin); // creates a nickname for a function which is reading our lightsensor 

  
  Serial.print("Photoresistor value: "); // says "photoresitor value: " in the serial monitor which is where the arduino sends the photo value
  Serial.println(lightLevel); // prints the value of the photoresistor

  // Low light -> soft blue
  if (lightLevel > mediumThreshold) // if the reading for our light level is greater then the value of the photoresitor when only 1 light is
  { //on in my room then do this 
    analogWrite(RedPin, 0); // turn off the power to the red led
    analogWrite(GreenPin, 0); // turn off the power to the green led
    analogWrite(BluePin, BlueDutyCycle * 255); // set the blue led to half of its full brightness (change its duty cycle to 50%)
  }

  // Medium light -> warm white
  else if (lightLevel > lowThreshold) // if the reading from our photoresistor is higher then the set point when all of the lights in my room
  { // are on then do this 
    analogWrite(RedPin, WarmRedDutyCycle * 255); // set the red led to 60% brightness (change its duty cycle to 60% of full power)
    analogWrite(GreenPin, WarmGreenDutyCycle * 255); // set the green led to 40% brightness ( change its duty cycle to 40% of full power)
    analogWrite(BluePin, WarmBlueDutyCycle * 255);// set the blue led to 20% of full power (change its duty cycle to 20% of full power)
  } // when all lights are on it will create the color white

  // High light -> LED off
  else // if the value is anything other then those two values then turn all the Leds off
  {
    analogWrite(RedPin, 0);
    analogWrite(GreenPin, 0);
    analogWrite(BluePin, 0);
  }

  delay(100); // run this cycle every 100ms
}