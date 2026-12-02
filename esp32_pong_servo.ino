// Single-axis ESP32 servo receiver for Hand Pong.
// This controls one servo only (pitch). No roll or yaw outputs are used.
//
// Protocol from index.html, at 115200 baud:
//   ANGLE:090\n
// Install the "ESP32Servo" library from Arduino Library Manager.

#include <ESP32Servo.h>

namespace {
constexpr int SERVO_PIN = 18;       // Change to the GPIO used by your servo signal wire.
constexpr int SERVO_MIN_DEG = 20;   // Keep in sync with the game's servo minimum setting.
constexpr int SERVO_MAX_DEG = 160;  // Keep in sync with the game's servo maximum setting.
constexpr int START_ANGLE_DEG = 90;
constexpr unsigned long BAUD_RATE = 115200;
constexpr size_t LINE_BUFFER_SIZE = 32;

Servo pitchServo;
char lineBuffer[LINE_BUFFER_SIZE];
size_t lineLength = 0;

void handleLine(const char *line) {
  // Accept only the explicit ANGLE:<integer> command from the game.
  if (strncmp(line, "ANGLE:", 6) != 0) return;

  char *end = nullptr;
  const long requested = strtol(line + 6, &end, 10);
  if (end == line + 6 || *end != '\0') return;

  const int angle = constrain((int)requested, SERVO_MIN_DEG, SERVO_MAX_DEG);
  pitchServo.write(angle); // The only actuator/output: pitch servo.
}

void readSerialLines() {
  while (Serial.available() > 0) {
    const char ch = (char)Serial.read();
    if (ch == '\r') continue;

    if (ch == '\n') {
      lineBuffer[lineLength] = '\0';
      handleLine(lineBuffer);
      lineLength = 0;
    } else if (lineLength < LINE_BUFFER_SIZE - 1) {
      lineBuffer[lineLength++] = ch;
    } else {
      // Drop an overlong/malformed command and start clean on the next line.
      lineLength = 0;
    }
  }
}
} // namespace

void setup() {
  Serial.begin(BAUD_RATE);

  // Limit servo pulse range to typical hobby servo travel. If your servo's
  // datasheet specifies a different range, adjust these pulse limits carefully.
  pitchServo.setPeriod工(50); // 50 Hz hobby-servo signal.
  pitchServo.attach(SERVO_PIN, 500, 2500);
  pitchServo.write(START_ANGLE_DEG);
}

void loop() {
  readSerialLines();
}
