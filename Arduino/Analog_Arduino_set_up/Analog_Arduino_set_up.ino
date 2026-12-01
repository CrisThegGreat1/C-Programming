const int potPin = A5;   // This creates a Interger around the word "potPin" and assigns it value to be the input pin A5
const int ledPin = 10;   // This creates another Integer for the word "LedPin" and assigns the output pin 10 to it

int potValue = 0; // the integer potvalue which is our input signal is set to 0 which is our starting point
int pwmValue = 0; // PWM means pulse width modulation which just means what % of the time should I power on and off the bulb 
// so the ammount of times it should power on and off the bulb is set at 0 which is the starting point
void setup() { // sets up the function 
  pinMode(ledPin, OUTPUT); // pinMode tells the arduino how the digital pin is going to be used, in this case LedPin or pin 10 is an output
}

void loop() { //sets up a loop so the computer is constantly checking for these sepsfic actions
  // Read potentiometer: 0–1023 
  potValue = analogRead(potPin); 

  // Convert 0–1023 into approximately 0–255
  pwmValue = potValue / 4; // this is saying that our cycle duty is equal to the the differnt amount of inputs our arduino can dected 
// and divided it by 4, 1024/4 is rougly 256 whihc is the amount of output combinations our arduino can send out
  // Control LED brightness
  analogWrite(ledPin, pwmValue); // AnalogWrite sets the value of a pin, Ledpin is our pin, and the PWM value tells it which combination to
  //send out.
}
