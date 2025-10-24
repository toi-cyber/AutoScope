#include <Arduino.h>

// 28BYJ-48 ステッピングモーター制御
// ULN2003ドライバー使用

// GPIOピン定義
#define IN1 33
#define IN2 25
#define IN3 26
#define IN4 27

// ステップシーケンス（ハーフステップモード - より滑らかな動作）
const int stepSequence[8][4] = {
  {1, 0, 0, 0},
  {1, 1, 0, 0},
  {0, 1, 0, 0},
  {0, 1, 1, 0},
  {0, 0, 1, 0},
  {0, 0, 1, 1},
  {0, 0, 0, 1},
  {1, 0, 0, 1}
};

// フルステップモード（パワフルだが粗い動作）
// const int stepSequence[4][4] = {
//   {1, 0, 0, 1},
//   {1, 1, 0, 0},
//   {0, 1, 1, 0},
//   {0, 0, 1, 1}
// };

int currentStep = 0;
int delayTime = 2; // ステップ間の遅延時間（ミリ秒）調整可能

// 1ステップ実行
void step(int direction) {
  // direction: 1 = 時計回り, -1 = 反時計回り
  currentStep += direction;

  // ハーフステップモードの場合
  if (currentStep >= 8) currentStep = 0;
  if (currentStep < 0) currentStep = 7;

  // フルステップモードの場合はこちらを使用
  // if (currentStep >= 4) currentStep = 0;
  // if (currentStep < 0) currentStep = 3;

  // ピンに出力
  digitalWrite(IN1, stepSequence[currentStep][0]);
  digitalWrite(IN2, stepSequence[currentStep][1]);
  digitalWrite(IN3, stepSequence[currentStep][2]);
  digitalWrite(IN4, stepSequence[currentStep][3]);

  delayMicroseconds(delayTime * 1000);
}

// 指定ステップ数回転
void rotate(int steps, int direction) {
  for (int i = 0; i < steps; i++) {
    step(direction);
  }
}

// 角度指定で回転（度数法）
void rotateAngle(float angle, int direction) {
  // 28BYJ-48: ハーフステップモードで4096ステップ = 360度
  int steps = (angle / 360.0) * 4096;
  rotate(steps, direction);
}

// モーターを停止（全ピンをLOWに）
void stopMotor() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void setup() {
  // シリアル通信初期化
  Serial.begin(115200);
  Serial.println("28BYJ-48 Stepper Motor Control");
  Serial.println("GPIO: IN1=33, IN2=25, IN3=26, IN4=27");

  // ピンを出力モードに設定
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // 初期化：全ピンをLOWに
  stopMotor();

  Serial.println("Setup complete!");
  delay(1000);
}

void loop() {
  // デモプログラム：時計回りと反時計回りを繰り返す

  Serial.println("時計回りに1回転");
  rotateAngle(360, 1);  // 360度時計回り
  stopMotor();
  delay(1000);

  Serial.println("反時計回りに1回転");
  rotateAngle(360, -1); // 360度反時計回り
  stopMotor();
  delay(1000);

  Serial.println("時計回りに90度");
  rotateAngle(90, 1);   // 90度時計回り
  stopMotor();
  delay(1000);

  Serial.println("反時計回りに90度");
  rotateAngle(90, -1);  // 90度反時計回り
  stopMotor();
  delay(1000);
}
