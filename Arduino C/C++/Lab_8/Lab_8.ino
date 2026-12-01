
#include <Servo.h>  // Imports the library used to control servo motors.

// Creates a Servo object named myServo.
Servo myServo;

// Assigns Arduino pins to their components.
int joystickPin = A5;  // Joystick X-axis analog input.
int buttonPin = 2;     // Joystick push-button digital input.
int servoPin = 8;      // Servo motor control signal.

// Variables used to store input readings and servo angle.
int joystickValue;  // Stores joystick readings from 0 to 1023.
int buttonState;    // Stores button status (HIGH or LOW).
int servoAngle;     // Stores servo position from 0 to 180 degrees.

// Runs once when the Arduino starts.
void setup() {

  // Starts serial communication at 9600 baud.
  Serial.begin(9600);

  // Configures pin 2 as an input with an internal pull-up resistor.
  // HIGH = button released, LOW = button pressed.
  pinMode(buttonPin, INPUT_PULLUP);

  // Connects the servo object to digital pin 8.
  myServo.attach(servoPin);

  // Sets the servo's initial position to 90 degrees.
  myServo.write(90);
}

// Repeats continuously while the Arduino is powered.
void loop() {

  // Reads the joystick's horizontal position (0 to 1023).
  joystickValue = analogRead(joystickPin);

  // Reads whether the joystick button is pressed.
  buttonState = digitalRead(buttonPin);

  // Only execute the following instructions if the button is pressed.
  if (buttonState == LOW) {

    // Converts joystick readings (0-1023) to angles (0-180).
    servoAngle = map(joystickValue, 0, 1023, 0, 180);

    // Commands the servo to move to the calculated angle.
    myServo.write(servoAngle);
  }

  // Displays the joystick's analog reading.
  Serial.print("Joystick X: ");
  Serial.print(joystickValue);

  // Displays the button's digital state.
  Serial.print(" | Button: ");
  Serial.print(buttonState);

  // Displays the servo's last commanded angle.
  Serial.print(" | Servo Angle: ");
  Serial.println(myServo.read());

  // Waits 20 milliseconds before repeating the loop.
  delay(20);
}

