#include <Servo.h>

Servo servoTop;
Servo servoBottom;

const int bottom_closed = 170;
const int top_closed = 115;
const int bottom_open = 20;
const int top_open = 40;

const int buttonPin = 2;

bool isOpen = false;

bool lastButtonState = HIGH;
bool buttonPressed = false;

void setup() {
  Serial.begin(9600);

  servoTop.attach(9);
  servoBottom.attach(8);

  pinMode(buttonPin, INPUT_PULLUP);

  // Start closed
  servoTop.write(top_closed);
  servoBottom.write(bottom_closed);

  Serial.println("Helmet initialized - FACE CLOSED");
}

void moveServosSmooth(int targetTop, int targetBottom) {
  int currentTop = servoTop.read();
  int currentBottom = servoBottom.read();

  int stepsTop = abs(targetTop - currentTop);
  int stepsBottom = abs(targetBottom - currentBottom);
  int maxSteps = max(stepsTop, stepsBottom);

  if (maxSteps == 0) return;

  for (int i = 0; i <= maxSteps; i += 4) {
    int newTop = map(i, 0, maxSteps, currentTop, targetTop);
    int newBottom = map(i, 0, maxSteps, currentBottom, targetBottom);
    if (abs(newTop - targetTop) < 4) newTop = targetTop;
    if (abs(newBottom - targetBottom) < 4) newBottom = targetBottom;
    servoTop.write(newTop);
    servoBottom.write(newBottom);
    delay(25);
  }

  servoTop.write(targetTop);
  servoBottom.write(targetBottom);
}

void toggleHelmet() {
  if (isOpen) {
    Serial.println("Closing helmet face...");
    moveServosSmooth(top_closed, bottom_closed);
    isOpen = false;
    Serial.println("Helmet face CLOSED");
  } else {
    Serial.println("Opening helmet face...");
    moveServosSmooth(top_open, bottom_open);
    isOpen = true;
    Serial.println("Helmet face OPEN");
  }
}

void loop() {
  bool currentButtonState = digitalRead(buttonPin);

  // Detect button press (LOW) transition from previous HIGH (not pressed)
  if (lastButtonState == HIGH && currentButtonState == LOW) {
    buttonPressed = true;
  }

  // On button release toggle
  if (lastButtonState == LOW && currentButtonState == HIGH && buttonPressed) {
    toggleHelmet();
    buttonPressed = false;
  }

  lastButtonState = currentButtonState;

  // Serial command handling
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();
    command.toLowerCase();
    if (command == "open" && !isOpen) {
      toggleHelmet();
    } else if (command == "close" && isOpen) {
      toggleHelmet();
    } else if (command == "status") {
      Serial.print("Helmet face is ");
      Serial.println(isOpen ? "OPEN" : "CLOSED");
    } else if (command == "help") {
      Serial.println("Commands:\nopen\nclose\nstatus\nhelp");
    } else {
      Serial.println("Unknown command");
    }
  }
}
