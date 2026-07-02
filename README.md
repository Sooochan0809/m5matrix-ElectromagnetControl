# m5matrix-ElectromagnetControl
## 概要
このプロジェクトは、M5Stack Atom Matrix を使って簡易的な電磁石コントローラーを作るものです。Atom MatrixのGrove出力端子を経由してPWM信号で電磁石を制御できます。内蔵5x5 LEDマトリクスはPWM値に応じて青から赤にグラデーション表示され、Wi-Fiアクセスポイント機能とWeb UIから簡単に制御できます。

---

## 使い方

1. **必要なハードウェア**
    - M5Stack Atom Matrix
    - Groveコネクタ付き MOSFETボード等（電磁石を安全に駆動できるもの）
    - 電磁石
    - 必要に応じて電源

2. **書き込み**
    1. 本リポジトリの `m5matrix-ElectromagnetControl.ino` をM5Stack Atom Matrixに書き込みます。

3. **利用方法**
    1. Atom Matrix の電源を入れると、自動的にWi-Fiアクセスポイント `AtomMatrix-Magnet`（パスワード: `00000000`）が起動します。
    2. スマホやPCでこのネットワークに接続します。
    3. ブラウザを開き `192.168.4.1` にアクセスします。
    4. スライダーUIが表示され、値（0〜255）を動かすことで電磁石の出力を調整できます。値が0に近いと青、255に近いと赤になります。

4. **ピン配列**
    - PWM出力: G33（Grove端子の白線）

---

## 仕様補足

- Atom Matrix 本体のLEDが出力値によって即時反映されるため、離れた状態でも現在の出力状態が視覚的に分かります。
- Webインターフェイスは1ページ完結型で、デバイス側でホストされます。
- セキュリティの都合上、運用時は必ず物理的な安全対策を施してください。

---

## 必要なライブラリ

- [M5Unified](https://github.com/m5stack/M5Unified)
- [FastLED](https://github.com/FastLED/FastLED)
- [WebServer (ESP32用)](https://github.com/espressif/arduino-esp32)

Arduino IDE等でインストールしてください。

---

## 注意

- 電磁石を駆動する場合は必ず外部電源やMOSFET等を使い、M5Stack本体を過負荷にしないよう充分注意してください。
- パスワード等は必要に応じて適宜書き換えてください。

---

## ライセンス

MIT