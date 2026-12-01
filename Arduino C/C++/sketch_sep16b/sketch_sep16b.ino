const int button1 = 2;
const int button2 = 3;

const int LED1 = 4;
const int LED2 = 5;

void setup ()
{
  pinMode(button1, INPUT);
  pinMode(button2, INPUT);
  
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
}

void loop()
{
  if ((digitalRead(button1) == HIGH) && (digitalRead(button2) == HIGH))
  {
    digitalWrite(LED1, HIGH);
    digitalWrite(LED2, HIGH);
  }
  else
  {
    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
  }
}
