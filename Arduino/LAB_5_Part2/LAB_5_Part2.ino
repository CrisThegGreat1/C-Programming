
int led1 = 12;  // Leftmost LED, represents binary value 8
int led2 = 11;  // Second LED, represents binary value 4
int led3 = 10;  // Third LED, represents binary value 2
int led4 = 9;   // Rightmost LED, represents binary value 1

void setup() {  // Runs once when the Arduino starts

  pinMode(led1, OUTPUT);  // Sets pin 12 as an output
  pinMode(led2, OUTPUT);  // Sets pin 11 as an output
  pinMode(led3, OUTPUT);  // Sets pin 10 as an output
  pinMode(led4, OUTPUT);  // Sets pin 9 as an output

  Serial.begin(9600);  // Starts serial communication at 9600 bits/sec

  Serial.println("Enter a number between 0 and 15:");  // Prints instructions to the Serial Monitor

}  // Ends the setup function

void loop() {  // Repeats continuously while Arduino is running

  if (Serial.available() > 0) {  // Checks whether data has arrived from the computer

    int number = Serial.parseInt();  // Reads the integer entered in the Serial Monitor

    if (number >= 0 && number <= 15) {  // Accepts numbers from 0 through 15

      for (int i = 0; i <= number; i++) {  // Counts from 0 up to the entered number

        int bit0 = (i >> 0) & 1;  // Extracts the rightmost binary bit (value 1)
        int bit1 = (i >> 1) & 1;  // Extracts the second binary bit (value 2)
        int bit2 = (i >> 2) & 1;  // Extracts the third binary bit (value 4)
        int bit3 = (i >> 3) & 1;  // Extracts the leftmost binary bit (value 8)

        digitalWrite(led1, bit3);  // Turns LED 1 ON if bit3 is 1, otherwise OFF
        digitalWrite(led2, bit2);  // Turns LED 2 ON if bit2 is 1, otherwise OFF
        digitalWrite(led3, bit1);  // Turns LED 3 ON if bit1 is 1, otherwise OFF
        digitalWrite(led4, bit0);  // Turns LED 4 ON if bit0 is 1, otherwise OFF

        Serial.print("Decimal: ");  // Prints the decimal label
        Serial.print(i);  // Prints the current decimal number
        Serial.print(" Binary: ");  // Prints the binary label
        Serial.print(bit3);  // Prints the leftmost binary digit
        Serial.print(bit2);  // Prints the second binary digit
        Serial.print(bit1);  // Prints the third binary digit
        Serial.println(bit0);  // Prints the rightmost bit and starts a new line

        delay(2000);  // Holds the current LED combination for 2 seconds

      }  // Ends the counting loop

      Serial.println("Sequence complete!");  // Indicates the count is finished
      Serial.println("Enter another number (0-15):");  // Requests another number

    } else {  // Runs when the entered number is outside the valid range

      Serial.println("Invalid number. Enter 0-15.");  // Displays an error message

    }  // Ends the number validation condition

    while (Serial.available() > 0) {  // Checks for leftover serial characters
      Serial.read();  // Removes one leftover character from the serial buffer
    }  // Ends the buffer-clearing loop

  }  // Ends the serial availability condition

}  // Ends the main loop
