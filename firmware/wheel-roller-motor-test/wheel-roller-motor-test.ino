// 아두이노 Uno + BTS7960 1개 + 24V 모터 1개
// 시리얼 모니터로 모터 ON/OFF
//
// 명령어 (대소문자 무관):
//   ON  또는 1 : 정방향 회전 시작
//   OFF 또는 0 : 정지
//
// 배선:
//   BTS7960: RPWM->D5, LPWM->D6, R_EN->D7, L_EN->D8
//   VCC(로직) : Uno 5V 핀 -> BTS7960 VCC
//   GND       : Uno GND -> 배터리/BTS7960/캐패시터 GND와 공통 연결
//   B+/B-     : 배터리(퓨즈 통과) + 2200uF 캐패시터 병렬
//   M+/M-     : 24V 모터

const int RPWM1 = 5;
const int LPWM1 = 6;
const int R_EN1 = 7;
const int L_EN1 = 8;

const int RUN_SPEED = 230;   // ON일 때 속도 (0~255)

void setup() {
  pinMode(RPWM1, OUTPUT);
  pinMode(LPWM1, OUTPUT);
  pinMode(R_EN1, OUTPUT);
  pinMode(L_EN1, OUTPUT);

  digitalWrite(R_EN1, HIGH);
  digitalWrite(L_EN1, HIGH);

  setMotor1(0);   // 시작은 정지 상태

  Serial.begin(9600);
  Serial.println("BTS7960 serial ON/OFF (Uno)");
  Serial.println("Type ON/1 to run, OFF/0 to stop");
}

// 양수: 정방향, 음수: 역방향, -255~255
void setMotor1(int speed) {
  speed = constrain(speed, -255, 255);
  if (speed >= 0) {
    analogWrite(LPWM1, 0);
    analogWrite(RPWM1, speed);
  } else {
    analogWrite(RPWM1, 0);
    analogWrite(LPWM1, -speed);
  }
}

void loop() {
  if (Serial.available() > 0) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();          // 공백, \r 제거
    cmd.toUpperCase();   // 대소문자 무시

    if (cmd.length() == 0) return;   // 빈 입력 무시

    if (cmd == "ON" || cmd == "1") {
      setMotor1(RUN_SPEED);
      Serial.println("Motor ON");
    } else if (cmd == "OFF" || cmd == "0") {
      setMotor1(0);
      Serial.println("Motor OFF");
    } else {
      Serial.print("Unknown command: ");
      Serial.println(cmd);
    }
  }
}