
#include <Servo.h>                   // Include the library needed to control the servo motor.

Servo myServo;                       // Create a Servo object named myServo.

const int VRX = A5;                  // Joystick X-axis is connected to analog pin A5.
const int VRY = A2;                  // Joystick Y-axis is connected to analog pin A2.
const int SW = 2;                    // Joystick pushbutton is connected to digital pin 2.

const int servoPin = 11;              // Servo signal wire is connected to digital pin 8.

const int ENA = 5;                   // L293D Enable 1,2 (pin 1) is connected to PWM pin 5.
const int IN1 = 4;                   // L293D Input 1 (pin 2) is connected to digital pin 4.
const int IN2 = 3;                   // L293D Input 2 (pin 7) is connected to digital pin 3.

const int center = 512;              // Define the approximate center value of the joystick.
const int deadzone = 10;             // Define a dead zone of 10 units around the center.

void setup() {                       // Run this function once when the Arduino starts.

  Serial.begin(9600);                // Start serial communication at 9600 baud.

  pinMode(SW, INPUT_PULLUP);         // Enable the internal pull-up resistor for the joystick button.

  pinMode(ENA, OUTPUT);              // Configure the motor enable pin as an output.
  pinMode(IN1, OUTPUT);              // Configure the first motor direction pin as an output.
  pinMode(IN2, OUTPUT);              // Configure the second motor direction pin as an output.

  analogWrite(ENA, 0);               // Initially disable the DC motor.
  digitalWrite(IN1, LOW);            // Initially set the first direction input LOW.
  digitalWrite(IN2, LOW);            // Initially set the second direction input LOW.

  myServo.attach(servoPin);          // Attach the servo to digital pin 8.
  myServo.write(90);                 // Move the servo to its center position (90 degrees).
  delay(300);                        // Allow the servo time to reach its starting position.
  myServo.detach();                  // Disable servo control until the button is pressed.

}                                    // End the setup function.

void loop() {                        // Continuously repeat the main program.

  int xValue = analogRead(VRX);      // Read the joystick X-axis value between 0 and 1023.
  int yValue = analogRead(VRY);      // Read the joystick Y-axis value between 0 and 1023.
  int buttonState = digitalRead(SW); // Read the joystick button state (0 pressed, 1 released).

  Serial.print("VRX: ");             // Print the label for the X-axis value.
  Serial.print(xValue);              // Display the joystick X-axis reading.

  Serial.print(" | VRY: ");          // Print the label for the Y-axis value.
  Serial.print(yValue);              // Display the joystick Y-axis reading.

  Serial.print(" | SW: ");           // Print the label for the button state.
  Serial.println(buttonState);       // Display the button state and move to the next line.

  if (buttonState == LOW) {          // Check whether the joystick button is pressed.

    analogWrite(ENA, 0);             // Disable the DC motor while controlling the servo.
    digitalWrite(IN1, LOW);          // Set motor direction input 1 LOW.
    digitalWrite(IN2, LOW);          // Set motor direction input 2 LOW.

    if (!myServo.attached()) {       // Check whether the servo is currently detached.
      myServo.attach(servoPin);      // Enable servo control when the button is pressed.
    }                                // End the servo attachment check.

    int servoAngle = map(xValue, 0, 1023, 0, 180); // Convert X-axis input into servo angle.
    servoAngle = constrain(servoAngle, 0, 180);    // Restrict the servo angle to 0–180 degrees.

    myServo.write(servoAngle);       // Move the servo according to the joystick X-axis.

  } else {                           // Run this section when the joystick button is released.

    if (myServo.attached()) {        // Check whether the servo is currently attached.
      myServo.detach();              // Disable servo control when the button is released.
    }                                // End the servo detachment check.

    if (yValue >= center - deadzone && yValue <= center + deadzone) { // Check for center position.

      analogWrite(ENA, 0);           // Stop the DC motor inside the dead zone.
      digitalWrite(IN1, LOW);        // Set the first direction input LOW.
      digitalWrite(IN2, LOW);        // Set the second direction input LOW.

    } else if (yValue < center - deadzone) { // Check whether Y-axis is below center.

      digitalWrite(IN1, HIGH);       // Set the first direction input HIGH.
      digitalWrite(IN2, LOW);        // Set the second direction input LOW.

      int motorSpeed = map(yValue, center - deadzone, 0, 0, 255); // Calculate forward PWM speed.
      motorSpeed = constrain(motorSpeed, 0, 255); // Restrict PWM speed between 0 and 255.

      analogWrite(ENA, motorSpeed);   // Rotate the DC motor in the first direction.

    } else {                         // Run when the joystick Y-axis is above center.

      digitalWrite(IN1, LOW);        // Set the first direction input LOW.
      digitalWrite(IN2, HIGH);       // Set the second direction input HIGH.

      int motorSpeed = map(yValue, center + deadzone, 1023, 0, 255); // Calculate reverse PWM speed.
      motorSpeed = constrain(motorSpeed, 0, 255); // Restrict PWM speed between 0 and 255.

      analogWrite(ENA, motorSpeed);   // Rotate the DC motor in the opposite direction.

    }                                // End the DC motor speed and direction conditions.

  }                                  // End the joystick button condition.

  delay(50);                         // Wait 50 milliseconds before repeating the loop.

}                                    // End the main loop function.
