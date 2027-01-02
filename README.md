# phone-shaker
スマホの歩数を稼ぐため(ポイ活やゲーム用)のesp32を使ったスマホ振り機

サーボでスマホを往復回転させ、歩数を稼ぐ
## 機能
- サーボモーターの制御
- 停止、開始ボタン
- リレーによる電源制御(トグルスイッチへ変換可能)
## 動作動画
![動作動画](./image/image.gif)
## 使い方
### 使用パーツ
* マイコンボード：ESP32
* サーボモーター：[DS3218(もっと弱い4kgぐらいでできると思う)]
* リレーモジュール：1chリレーモジュール（LOWトリガ）
* スイッチ：タクトスイッチ（押しボタン）
* 電源：外部電力 5V〜6.8V 2~3A
* 筐体：3Dプリンタ出力品

### 配線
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
### ソフトウェア
- 使用ライブラリ
  - ESP32Servo
 
### パラメーター
コード内の定数を機種に合わせて変更してください。

```cpp
// 往復する位置（パルス幅 µs）
const int US_CENTER = 1222;
const int US_RIGHT  = 1594;

// 通常動作時の速度調整（1往復 約990ms）
const int STEP_US = 5;
const int STEP_DELAY_MS = 6;
const int END_WAIT_MS = 50;

// 再開時のソフトスタート
const int RESUME_STEP_US = 2;
const int RESUME_STEP_DELAY_MS = 12;
const int RESUME_SOFT_STEPS = 40;
```
## 工夫した点
- **耐久性**：ソフトスタートや、速度の制御など耐久性を意識した。

## todo
- [x] 配線をし動かしてみる
- [x] スマホとサーボの固定や基本的なパーツをモデリング・動作テスト
- [x] リレーや、ボタンなどを追加
- [x] 全体のモデルを作る
- [ ] 耐久性の検証
