const int STEP_PIN = 25;
const int DIR_PIN  = 26;

const long MICROSTEPS = 16;                  // ドライバ設定に合わせる（フルステップなら1）
const long STEPS_45   = (200L * MICROSTEPS) / 8; // 45度分のステップ数
const unsigned long PERIOD_US = 1000000UL;   // 1往復 = 1秒

long currentPos = 0;
unsigned long startUs = 0;

void stepOnce(bool forward) {
  digitalWrite(DIR_PIN, forward ? HIGH : LOW);
  delayMicroseconds(5);
  digitalWrite(STEP_PIN, HIGH);
  delayMicroseconds(5);
  digitalWrite(STEP_PIN, LOW);
  currentPos += forward ? 1 : -1;
}

void setup() {
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);

  // 初期位置
  while (currentPos != 0) {
    stepOnce(currentPos < 0);
    delay(2);
  }
  startUs = micros();
}

void loop() {
  unsigned long now = micros();
  while (now - startUs >= PERIOD_US) {
    startUs += PERIOD_US;
  }

  // 0°〜45°を滑らかに加減速しながら1秒で往復
  float phase = 2.0 * PI * (now - startUs) / PERIOD_US;
  long target = lround(STEPS_45 * 0.5 * (1.0 - cos(phase)));

  if (target != currentPos) {
    stepOnce(target > currentPos);
  }
}
