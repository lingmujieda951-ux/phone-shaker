#include <ESP32Servo.h>

Servo myServo;
const int SERVO_PIN = 18;   // サーボ信号ピン
const int BUTTON_PIN = 19;  // 停止・再開ボタンピン
const int RELAY_PIN = 25;   // リレー制御ピン

const int RELAY_ON  = LOW;
const int RELAY_OFF = HIGH;

const int MIN_US = 500;
const int MAX_US = 2500;

// 往復する位置
const int US_CENTER = 1222;
const int US_RIGHT  = 1594;

// 通常動作時の速度調整用パラメータ
const int STEP_US = 5;
const int STEP_DELAY_MS = 6;
const int END_WAIT_MS = 50;    // 両端合計 100ms → 合計 約990ms

// 再開時のソフトスタート用パラメータ
const int RESUME_STEP_US = 2;
const int RESUME_STEP_DELAY_MS = 12;
const int RESUME_SOFT_STEPS = 40;

// 動作状態とボタン判定用変数
bool isRunning = true;
bool isResuming = false;
int resumeStepCount = 0;
int currentUs = US_CENTER;
int direction = 1;  // 最初は増加方向（＋）へ移動
int lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long DEBOUNCE_DELAY_MS = 60;

void setServoActive(bool active) {
  if (active) {
    // 1. 先にリレーをONにしてサーボへ電源供給
    digitalWrite(RELAY_PIN, RELAY_ON);
    delay(80); // 電源とサーボ内部回路が安定するまで少し待つ

    // 2. パルス信号を再開
    if (!myServo.attached()) {
      myServo.setPeriodHertz(50);
      myServo.attach(SERVO_PIN, MIN_US, MAX_US);
      isResuming = true;
      resumeStepCount = 0;
      myServo.writeMicroseconds(currentUs);
    }
  } else {
    isResuming = false;
    resumeStepCount = 0;

    // 1. 先にパルス信号を止める
    if (myServo.attached()) {
      myServo.detach();
    }
    pinMode(SERVO_PIN, OUTPUT);
    digitalWrite(SERVO_PIN, LOW);

    // 2. リレーをOFFにしてVCC供給を完全に遮断
    digitalWrite(RELAY_PIN, RELAY_OFF);
  }
}

void updateButton() {
  int reading = digitalRead(BUTTON_PIN);

  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY_MS) {
    static int stableState = HIGH;
    if (reading != stableState) {
      stableState = reading;
      if (stableState == LOW) {
        isRunning = !isRunning;
        setServoActive(isRunning);
      }
    }
  }

  lastButtonState = reading;
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // リレーピン初期化（起動時はまず電源ONにして初期位置へ）
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_ON);
  delay(80);

  myServo.setPeriodHertz(50);
  myServo.attach(SERVO_PIN, MIN_US, MAX_US);
  myServo.writeMicroseconds(currentUs);
  delay(1000);
}

void loop() {
  updateButton();

  if (!isRunning) {
    delay(10);
    return;
  }

  int activeStepUs = STEP_US;
  int activeStepDelayMs = STEP_DELAY_MS;

  if (isResuming) {
    activeStepUs = RESUME_STEP_US;
    activeStepDelayMs = RESUME_STEP_DELAY_MS;
    resumeStepCount++;
    if (resumeStepCount >= RESUME_SOFT_STEPS) {
      isResuming = false;
    }
  }

  myServo.writeMicroseconds(currentUs);
  delay(activeStepDelayMs);

  currentUs += direction * activeStepUs;

  if (direction > 0 && currentUs >= US_RIGHT) {
    currentUs = US_RIGHT;
    myServo.writeMicroseconds(currentUs);
    direction = -1;
    isResuming = false;
    delay(END_WAIT_MS);
  } else if (direction < 0 && currentUs <= US_CENTER) {
    currentUs = US_CENTER;
    myServo.writeMicroseconds(currentUs);
    direction = 1;
    isResuming = false;
    delay(END_WAIT_MS);
  }
}
