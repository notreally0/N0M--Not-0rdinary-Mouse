#include <HijelHID_BLEMouse.h>

HijelBLEMouse mouse("N0M");

// Joystick pins
#define JOY_X 34
#define JOY_Y 35
#define JOY_SW 27

// Movement settings
#define DEADZONE 250
#define SENSITIVITY 180
#define MAX_SPEED 20

// Button settings
#define RIGHT_HOLD_TIME 350

// Scroll settings
#define SCROLL_GAIN 0.05f   // scroll ticks per loop per unit of stick movement (raise = faster)

int centerX = 2048;
int centerY = 2048;

bool previousButtonState = false;
bool scrollUsed = false;

float scrollAccumulator = 0;

unsigned long buttonPressTime = 0;

// Read joystick
int readAxis(int pin) {
  long total = 0;

  for (int i = 0; i < 5; i++) {
    total += analogRead(pin);
  }

  return total / 5;
}

// Calibrate joystick centre
void calibrateJoystick() {
  delay(1000);

  long totalX = 0;
  long totalY = 0;

  for (int i = 0; i < 100; i++) {
    totalX += analogRead(JOY_X);
    totalY += analogRead(JOY_Y);
    delay(5);
  }

  centerX = totalX / 100;
  centerY = totalY / 100;
}

// Calculate movement
int getMovement(int value, int center) {
  int difference = value - center;

  if (abs(difference) < DEADZONE) {
    return 0;
  }

  difference -= (difference > 0) ? DEADZONE : -DEADZONE;

  return constrain(
    difference / SENSITIVITY,
    -MAX_SPEED,
    MAX_SPEED
  );
}

void setup() {
  Serial.begin(115200);

  pinMode(JOY_SW, INPUT_PULLUP);

  analogReadResolution(12);

  Serial.println("Keep joystick centred!");
  calibrateJoystick();

  Serial.println("Starting Bluetooth mouse...");
  mouse.begin();
}

void loop() {

  if (!mouse.isPaired()) {
    delay(20);
    return;
  }

  // Read joystick
  int xValue = readAxis(JOY_X);
  int yValue = readAxis(JOY_Y);

  int xMove = getMovement(xValue, centerX);
  int yMove = getMovement(yValue, centerY);

  bool buttonDown = digitalRead(JOY_SW) == LOW;

  // Button just pressed
  if (buttonDown && !previousButtonState) {
    buttonPressTime = millis();
    scrollUsed = false;
    scrollAccumulator = 0;
  }

  if (!buttonDown) {

    // Normal cursor movement
    // Swap these signs if your physical axes differ.
    int mouseX = -yMove;
    int mouseY = xMove;

    if (mouseX != 0 || mouseY != 0) {
      mouse.move(mouseX, mouseY);
    }

  } else {

    // Button held + stick = scroll
    // (push the same way that moves the cursor down to scroll down)
    if (xMove != 0) {
      scrollUsed = true;

      scrollAccumulator += -xMove * SCROLL_GAIN;

      int ticks = (int)scrollAccumulator;
      if (ticks != 0) {
        mouse.scroll(ticks);
        scrollAccumulator -= ticks;
      }
    }
  }

  // Button released
  if (!buttonDown && previousButtonState) {

    if (!scrollUsed) {
      if (millis() - buttonPressTime >= RIGHT_HOLD_TIME) {
        mouse.click(MouseButton::Right);   // long press
      } else {
        mouse.click(MouseButton::Left);    // short press
      }
    }

    scrollUsed = false;
    scrollAccumulator = 0;
  }

  previousButtonState = buttonDown;

  delay(10);
}
