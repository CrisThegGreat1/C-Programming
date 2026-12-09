const byte buttonPin = 2;
const byte modeLed = 4;
const byte displayLed = 5;
const byte buzzer = 8;
const int pitches[] = {392, 330, 294, 392};
const int durations[] = {240, 90, 90, 360};
const unsigned long noteStarts[] = {0, 275, 400, 525};

bool manualMode = true;
bool rawButton = HIGH;
bool stableButton = HIGH;
unsigned long changedAt = 0;
unsigned long pressedAt = 0;
bool playing = false;
unsigned long startedAt = 0;
byte nextNote = 0;
String message;

void readCamera() {
  while (Serial.available()) {
    char letter = Serial.read();
    if (letter == '\n') {
      if (message == "CAMERA_ON") digitalWrite(LED_BUILTIN, HIGH);
      if (message == "CAMERA_OFF") digitalWrite(LED_BUILTIN, LOW);
      message = "";
    } else if (letter != '\r' && message.length() < 20) {
      message += letter;
    }
  }
}

void readButton(unsigned long now) {
  bool reading = digitalRead(buttonPin);
  if (reading != rawButton) {
    rawButton = reading;
    changedAt = now;
  }
  if (now - changedAt < 25 || reading == stableButton) return;
  stableButton = reading;
  if (reading == LOW) {
    pressedAt = now;
  } else if (now - pressedAt < 700) {
    manualMode = !manualMode;
    digitalWrite(modeLed, manualMode ? LOW : HIGH);
    playing = false;
    noTone(buzzer);
    digitalWrite(displayLed, LOW);
  } else if (manualMode) {
    startedAt = now;
    nextNote = 0;
    playing = true;
    digitalWrite(displayLed, LOW);
  }
}

void updateDisplay(unsigned long now) {
  if (!playing) return;
  unsigned long elapsed = now - startedAt;
  if (nextNote < 4 && elapsed >= noteStarts[nextNote]) {
    tone(buzzer, pitches[nextNote], durations[nextNote]);
    nextNote++;
  }
  digitalWrite(displayLed, elapsed >= 3000 && elapsed < 8000 ? HIGH : LOW);
  if (elapsed >= 8000) playing = false;
}

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(modeLed, OUTPUT);
  pinMode(displayLed, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  readCamera();
  unsigned long now = millis();
  readButton(now);
  updateDisplay(now);
}
