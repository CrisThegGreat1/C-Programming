#include <Servo.h>

const byte joystickX = A0;
const byte joystickY = A1;
const byte stepPin = 2;
const byte directionPin = 3;
const byte tiltPin = 9;
const int panLimit = 200;
const int xDeadZone = 55;
Servo tilt;
int panPosition = 0;
bool returningHome = false;
unsigned long lastStepAt = 0;
bool cameraActive = false;
bool centered = false;
unsigned long lastPositionAt = 0;

void movePan(int direction, unsigned long interval) {
  unsigned long now = micros();
  if (now - lastStepAt < interval) return;
  int nextPosition = panPosition + direction;
  if (abs(nextPosition) > panLimit) return;
  digitalWrite(directionPin, direction > 0 ? HIGH : LOW);
  delayMicroseconds(10);
  digitalWrite(stepPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(stepPin, LOW);
  panPosition = nextPosition;
  lastStepAt = now;
}

void runManualMode() {
  if (returningHome) {
    tilt.write(90);
    if (panPosition == 0) returningHome = false;
    else movePan(panPosition > 0 ? -1 : 1, 12500);
    return;
  }
  int y = analogRead(joystickY);
  tilt.write(map(y, 0, 1023, 0, 180));
  int offset = analogRead(joystickX) - 512;
  int distance = abs(offset);
  if (distance <= xDeadZone) return;
  int stepsPerSecond = 10 + (distance - xDeadZone) * 140L / (512 - xDeadZone);
  movePan(offset > 0 ? 1 : -1, 1000000UL / stepsPerSecond);
}

bool isCentered(const char *line) {
  if (strncmp(line, "P,", 2) != 0) return false;
  const char *start = line + 2;
  char *end;
  long dx = strtol(start, &end, 10);
  if (end == start || *end != ',') return false;
  start = end + 1;
  long dy = strtol(start, &end, 10);
  return end != start && *end == '\0' && dx >= -15 && dx <= 15 && dy >= -15 && dy <= 15;
}

const byte buttonPin = 2;
const byte modeLed = 4;
const byte displayLed = 5;
const byte buzzer = 8;
const int pitches[] = {392, 330, 294, 392};
const int durations[] = {240, 90, 90, 360};
const unsigned long noteStarts[] = {0, 275, 400, 525};

bool manualMode = false;
bool rawButton = HIGH;
bool stableButton = HIGH;
unsigned long changedAt = 0;
unsigned long pressedAt = 0;
bool playing = false;
unsigned long startedAt = 0;
byte nextNote = 0;
String message;
bool scanStepPending = false;
int scanDirection = 1;

void runCameraSearch() {
  if (!scanStepPending) return;
  scanStepPending = false;
  if (panPosition >= panLimit) scanDirection = -1;
  if (panPosition <= -panLimit) scanDirection = 1;
  movePan(scanDirection, 12500);
}

void readCamera() {
  while (Serial.available()) {
    char letter = Serial.read();
    if (letter == '\n') {
      if (message == "CAMERA_ON" || message == "CAMERA_OFF") {
        cameraActive = message == "CAMERA_ON";
        digitalWrite(LED_BUILTIN, cameraActive ? HIGH : LOW);
      }
      scanStepPending = !manualMode && cameraActive && (message == "R" || message == "N");
      centered = cameraActive && isCentered(message.c_str());
      if (centered) lastPositionAt = millis();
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
  } else if (manualMode && analogRead(joystickY) <= 20) {
    returningHome = true;
  } else if (now - pressedAt < 700) {
    returningHome = false;
    manualMode = !manualMode;
    scanStepPending = false;
    Serial.println(manualMode ? F("MODE_MANUAL") : F("MODE_AI"));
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
  if (!manualMode) {
    if (now - lastPositionAt >= 1000) centered = false;
    digitalWrite(displayLed, centered ? HIGH : LOW);
    return;
  }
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
  pinMode(stepPin, OUTPUT);
  pinMode(directionPin, OUTPUT);
  tilt.attach(tiltPin);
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
  if (manualMode) runManualMode();
  else runCameraSearch();
  updateDisplay(now);
}

