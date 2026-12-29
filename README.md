# phone-shaker
スマホの歩数を稼ぐため(ポイ活やゲーム用)のesp32を使ったスマホを振り機

サーボでスマホを往復回転させ、歩数を稼ぐ
```mermaid
flowchart LR
  PWR["外部5V電源 (推奨)"]

  subgraph MCU["ESP32"]
    direction TB
    VIN["5V / VIN"]
    G25["GPIO 25 (RELAY_ON=LOW)"]
    G18["GPIO 18 (PWM)"]
    G19["GPIO 19 (INPUT_PULLUP)"]
    GND["GND"]
  end

  subgraph BTN["停止・再開ボタン"]
    SW["タクトスイッチ"]
  end

  subgraph RELAY["1chリレーモジュール (LOWトリガ)"]
    direction TB
    COM["COM"]
    NO["NO"]
    IN["IN"]
    VCC_R["VCC"]
    GND_R["GND"]
  end

  subgraph SERVO["サーボモーター"]
    direction TB
    VCC_S["電源線 (赤)"]
    SIG["信号線 (黄/白)"]
    GND_S["GND (茶/黒)"]
  end

  GND_BUS(("共通GND"))

  PWR --> VIN
  PWR --> COM
  VIN --> VCC_R
  G25 --> IN
  NO --> VCC_S
  G18 --> SIG
  G19 --- SW

  SW --- GND_BUS
  GND --- GND_BUS
  GND_R --- GND_BUS
  GND_S --- GND_BUS
  PWR --- GND_BUS
```
## todo
- [ ] 配線をし動かしてみる
- [ ] スマホとサーボの固定や基本的なパーツをモデリング・動作テスト
- [ ] リレーや、ボタンなどを追加
- [ ] 全体のモデルを作る
