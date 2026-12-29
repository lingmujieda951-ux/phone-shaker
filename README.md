# phone-shaker
スマホの歩数を稼ぐため(ポイ活やゲーム用)のesp32を使ったスマホを振り機

サーボでスマホを往復回転させ、歩数を稼ぐ
```mermaid
flowchart LR
  subgraph MCU["ESP32"]
    G18["GPIO 18 (PWM)"]
    G19["GPIO 19 (INPUT_PULLUP)"]
    G25["GPIO 25 (RELAY_ON=LOW)"]
    GND["GND"]
    VIN["5V / VIN"]
  end

  subgraph BTN["停止・再開ボタン"]
    SW["タクトスイッチ"]
  end

  subgraph RELAY["1chリレーモジュール (LOWトリガ)"]
    IN["IN"]
    VCC_R["VCC"]
    GND_R["GND"]
    COM["COM"]
    NO["NO"]
  end

  subgraph SERVO["サーボモーター"]
    SIG["信号線 (黄/白)"]
    VCC_S["電源線 (赤)"]
    GND_S["GND (茶/黒)"]
  end

  PWR["外部5V電源 (推奨)"]

  G18 --> SIG
  G19 --- SW
  SW --- GND
  G25 --> IN

  PWR --> COM
  NO --> VCC_S
  PWR --> VIN
  GND --- GND_R
  GND --- GND_S
  PWR --- GND_S
  VIN --- VCC_R
```

## todo
- [ ] 配線をし動かしてみる
- [ ] スマホとサーボの固定や基本的なパーツをモデリング・動作テスト
- [ ] リレーや、ボタンなどを追加
- [ ] 全体のモデルを作る
