//HUSKYLENS
#include "HUSKYLENS.h"
HUSKYLENS huskylens;
const int HUSKY_WIDTH = 320;
const int HUSKY_HIGHT = 240;
const int HUSKY_CENTER_X_TH = 25;                //中心が160の時、140~180を中心とするなら20となる
const int HUSKY_CENTER_Y_TH = 30;                //中心が120の時、100~140を中心とするなら20となる
const int HUSKY_INRANGEVALUE = HUSKY_WIDTH / 7;  //本当の端にいる判定は、端に、中心があることになるので、それはありえない。だから本当の端は、画面内。その値
//HUSKYLENS green line >> SDA; blue line >> SCL
void printResult(HUSKYLENSResult result);

//LD3320
#include <ld3320.h>   // LD3320ライブラリをインクルード
VoiceRecognition Vc;  // 音声認識オブジェクトを宣言
bool isCalled = false;
unsigned long callTime;
const unsigned long VALID_CALL_TIME = 10000;  //以前名前が呼ばれたと判断してもいい時間

//LSI
const int LSI_PLAY_PIN = 28;
bool canSpeak = false;  //true:発声中


//IR
// #include <IRremote.hpp>  //send
// #include <IRremote.h>    //receive
// const int IR_LED_PIN = 7;
// const int IR_RECEIVE_PIN = 36;
// decode_results results;
// uint32_t tempAddress;
// uint32_t tempCommand;


//SERVO
#include <Servo.h>
const int NECK_SERVO_PIN = 27;        //M7
const int R_SHOULDER_SERVO_PIN = 24;  //M3
const int R_ARM_SERVO_PIN = 23;       //M2
const int L_SHOULDER_SERVO_PIN = 25;  //M5
const int L_ARM_SERVO_PIN = 33;       //M4
Servo neckServo;
Servo rShoulderServo;
Servo rArmServo;
Servo lShoulderServo;
Servo lArmServo;

const int NECK_SERVO_CENTER = 100;
const int NECK_SERVO_MAX = NECK_SERVO_CENTER + 40;
const int NECK_SERVO_MIN = NECK_SERVO_CENTER - 10;
int neckServoPos = NECK_SERVO_CENTER;


//MOTOR
const int MOTOR_PIN1 = 29;
const int MOTOR_PIN2 = 30;
const int MOTOR_PIN3 = 31;
const int MOTOR_PIN4 = 32;
const int ENA = 5;  //MAX:255 MIN:150
const int ENB = 6;
const int MAX_SPEED = 255;
const int MIN_SPEED = 190;
int betweenR = -15;           //ENAから引く
int startMillis;              //回転を始めた時間
int timeRemaining;            //指定された回転し続ける時間
bool isKeepRotating = false;  //永遠に回転し続けるか
enum Dirs {
  GO,
  BACK,
  RIGHT_GO,
  RIGHT_BACK,
  RIGHT_TURN,
  LEFT_GO,
  LEFT_BACK,
  LEFT_TURN,
  STOP
};


//他変数など


void setup() {
  Serial.begin(9600);
  Serial.println("Start");

  //LSI INIT
  pinMode(LSI_PLAY_PIN, INPUT);
  Serial1.begin(9600);  //LSIを起動
  speakLSI("kido-chu-.");

  //HUSKYLENS INIT
  Wire.begin();
  while (!huskylens.begin(Wire)) {
    Serial.println(F("Begin failed!"));
    Serial.println(F("1.Please recheck the \"Protocol Type\" in HUSKYLENS (General Settings>>Protocol Type>>I2C)"));
    Serial.println(F("2.Please recheck the connection."));
    delay(100);
  }
  huskylens.writeAlgorithm(ALGORITHM_FACE_RECOGNITION);  //Switch the
  // huskylens.writeAlgorithm(ALGORITHM_OBJECT_RECOGNITION);  //Switch the


  //LD3320 INIT
  Vc.init();                     // VcRecognitionモジュールを初期化
  Vc.addCommand("na ma e", 0);   //beak yi ke
  Vc.addCommand("yi ke", 0);     //beak yi ke
  // Vc.addCommand("o waxisi", 0);  //オアシス
  // Vc.addCommand("o axisi", 0);  //オアシス
  // Vc.addCommand("oyi", 0);
  Vc.addCommand("oh a you", 1);
  // Vc.addCommand("kai deng", 1);
  // Vc.addCommand("guan deng", 2);
  // Vc.addCommand("tank yu", 3);
  Vc.addCommand("a li ga tou", 3);
  // Vc.addCommand("na i su", 3);
  Vc.addCommand("mi ji", 4);         //右
  Vc.addCommand("yi da li", 5);      //左
  Vc.addCommand("han da", 6);        //はんだ
  Vc.addCommand("ggoo fu", 7);       //GO   /   NO
  Vc.addCommand("ka mu", 8);         //来い
  Vc.addCommand("pa wa da uun", 9);  //パワーダウン
  Vc.addCommand("ca un se ru", 10);  //キャンセル
  Vc.addCommand("yi esu", 11);       //yes
  // Vc.addCommand("so wu sin", 12);    //IR送信
  Vc.addCommand("sha si un", 13);  //写真
  // Vc.addCommand("", 14);             //
  // Vc.addCommand("sha shi un", 15);  //test
  Vc.start();  // 認識を開始します
  delay(100);
  Vc.read();  //誤認識を防ぐ



  // //IR INIT
  // IrSender.begin(IR_LED_PIN);
  // IrReceiver.begin(IR_RECEIVE_PIN, true);


  //SERVO INIT
  neckServo.attach(NECK_SERVO_PIN, 500, 2400);
  delay(200);
  rShoulderServo.attach(R_SHOULDER_SERVO_PIN, 500, 2400);
  delay(150);
  rArmServo.attach(R_ARM_SERVO_PIN, 500, 2400);
  delay(150);
  lShoulderServo.attach(L_SHOULDER_SERVO_PIN, 500, 2400);
  delay(150);
  lArmServo.attach(L_ARM_SERVO_PIN, 500, 2400);

  //Motor INIT
  pinMode(MOTOR_PIN1, OUTPUT);
  pinMode(MOTOR_PIN2, OUTPUT);
  pinMode(MOTOR_PIN3, OUTPUT);
  pinMode(MOTOR_PIN4, OUTPUT);

  //start INIT
  neckServo.write(NECK_SERVO_CENTER);
  delay(150);
  rShoulderServo.write(90);
  delay(150);
  rArmServo.write(90);
  delay(150);
  lShoulderServo.write(90);
  delay(150);
  lArmServo.write(90);
  delay(150);


  speakLSI("haro-");
  // motorControl(RIGHT_GO, 200, 1000);
}


void loop() {
  neckServo.write(neckServoPos);


  //フェイストラッキング
  if (!huskylens.request()) Serial.println(F("Fail to request data from HUSKYLENS, recheck the connection!"));
  else if (!huskylens.available()) {
  } else {
    // Serial.println(F("###########"));
    HUSKYLENSResult result;
    while (huskylens.available()) {
      result = huskylens.read();
      // Y ブロックに合わして首を上下
      if (result.yCenter >= (HUSKY_HIGHT / 2) + HUSKY_CENTER_Y_TH) {  //下
        if (neckServoPos > NECK_SERVO_MIN) {
          // Serial.println("DDDDDDDDDDDDDDDOWNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNNN");
          // Serial1.println("sita");

          // int th = (HUSKY_HIGHT / 2) / (NECK_SERVO_MAX - NECK_SERVO_CENTER);
          // neckServoPos -= ((result.yCenter - (HUSKY_HIGHT / 2)) / th);

          // int th = (HUSKY_HIGHT / 2 - HUSKY_INRANGEVALUE) / (NECK_SERVO_MAX - NECK_SERVO_CENTER);
          // neckServoPos -= ((result.yCenter - (HUSKY_HIGHT / 2)) / th);

          // int temp = map(result.yCenter, HUSKY_HIGHT / 2, HUSKY_HIGHT - HUSKY_INRANGEVALUE, neckServoPos, th + HUSKY_HIGHT / 2);
          // Serial.println(temp);
          // neckServoPos = temp;

          neckServoPos -= 10;
        }
      } else if (result.yCenter <= (HUSKY_HIGHT / 2) - HUSKY_CENTER_Y_TH) {  //上
        if (neckServoPos < NECK_SERVO_MAX) {
          // Serial.println("UUUUUUUUUUUUUUUUUUUUUUUUUUUUUUUUPPPPPPPPPPPPPPPPPPP");
          // Serial1.println("ue");
          // int th = (HUSKY_HIGHT / 2) / (NECK_SERVO_CENTER - NECK_SERVO_MIN);
          // neckServoPos += (((HUSKY_HIGHT / 2) - result.yCenter) / th);

          // int th = (HUSKY_HIGHT / 2 - HUSKY_INRANGEVALUE) / (NECK_SERVO_CENTER - NECK_SERVO_MIN);
          // neckServoPos += (((HUSKY_HIGHT / 2) - result.yCenter) / th);

          // int temp = map(result.yCenter, HUSKY_INRANGEVALUE, HUSKY_HIGHT / 2, th + HUSKY_HIGHT / 2, neckServoPos);
          // Serial.println(temp);
          // neckServoPos = temp;

          // neckServoPos += (result.yCenter - (HUSKY_WIDTH / 2)) * 2.28;

          neckServoPos += 10;
        }
      }
      printResult(result);
      Serial.println(neckServoPos);
      // int temp = map(result.yCenter, HUSKY_INRANGEVALUE, HUSKY_HIGHT - HUSKY_INRANGEVALUE, NECK_SERVO_MAX, NECK_SERVO_MIN);
      // Serial.println(temp);
      // neckServoPos = temp;

      // X 左右移動
      if (result.xCenter >= (HUSKY_WIDTH / 2) + HUSKY_CENTER_X_TH) {
        //右に移動
        // Serial.println("RRRRRRRRRRRRRIIIIIIIIIGGGGGGGGGGGGGGGHHHHHHHHHHHT");
        // Serial1.println("migi");

        // motorControl(RIGHT_GO, map(result.xCenter, HUSKY_WIDTH / 2, HUSKY_WIDTH - HUSKY_INRANGEVALUE, MIN_SPEED, MAX_SPEED), 100);

        //int th = (HUSKY_WIDTH / 2) / (MAX_SPEED - MIN_SPEED);
        //int tempSpeed = map(result.xCenter, 0, HUSKY_WIDTH/2, MAX_SPEED, MIN_SPEED);

        // motorControl(RIGHT_TURN, MIN_SPEED, 80);
        if (random(0, 2) == 0) {
          motorControl(RIGHT_GO, MIN_SPEED, 80);
        } else {
          motorControl(LEFT_BACK, MIN_SPEED, 80);
        }

      } else if (result.xCenter <= (HUSKY_WIDTH / 2) - HUSKY_CENTER_X_TH) {
        //左に移動
        // Serial.println("LLLLLLLLLLLLLLLLLLLEEEEEEEEEEEEEEFFFFFFFFFFFFFFTT");
        // Serial1.println("hida'ri");

        // motorControl(LEFT_GO, map(result.xCenter, HUSKY_INRANGEVALUE, HUSKY_WIDTH / 2, MAX_SPEED, MIN_SPEED), 100);

        //int th = (HUSKY_WIDTH / 2) / (MAX_SPEED - MIN_SPEED);
        //int tempSpeed = map(result.xCenter, HUSKY_WIDTH / 2, HUSKY_WIDTH, MIN_SPEED, MAX_SPEED);

        // motorControl(LEFT_TURN, MIN_SPEED, 80);
        if (random(0, 2) == 0) {
          motorControl(LEFT_GO, MIN_SPEED, 80);
        } else {
          motorControl(RIGHT_BACK, MIN_SPEED, 80);
        }
      }
    }
  }


  //音声認識
  int vcRead = Vc.read();
  if (!isCalled) {
    if (canSpeak) {
      if (vcRead == 0) {
        isCalled = true;
        callTime = millis();
        Serial.println("beak");
        speakLSI("ha'i.");
      }
    }
  } else {
    if (canSpeak) {
      isCalled = false;  //falseに戻すのは、何か言ったことを検知したらということでそれ以外だと、defaultでtrueにしてる。

      // bool isTrue = true;  //どれか一つでも、caseに入っているか
      switch (vcRead) {  // 認識を判断します
        case 0:          // "kai deng"コマンドの場合
          Serial.println("beak");
          speakLSI("ha'i");
          break;
        case 1:  // "guan deng"コマンドの場合
          Serial.println("おはよう");
          speakLSI("ohayo-");
          break;
        case 2:  // "kai deng"コマンドの場合
          Serial.println("LOW");
          speakLSI("de'nnkio/keshima'_su");
          break;
        case 3:  // "guan deng"コマンドの場合
          Serial.println("thankyou");
          speakLSI("i'idesuyo");
          break;
        case 4:  // "guan deng"コマンドの場合
          Serial.println("右");
          speakLSI("migini/ugokima'_su");
          rArmServo.write(110);
          delay(150);
          lArmServo.write(110);
          break;
        case 5:
          Serial.println("左");
          speakLSI("hidarini/ugokima'_su");
          rArmServo.write(70);
          delay(150);
          lArmServo.write(70);
          break;
        case 6:
          Serial.println("はんだ");
          speakLSI("hanndasa'gyo-ni/utsurima'_su");
          break;
        case 7:
          Serial.println("GO");
          speakLSI("bi-ku /ikkima--'su");
          break;
        case 8:
          Serial.println("come");
          speakLSI("do'koni/ima'_suka");
          break;
        case 9:
          Serial.println("パワーダウン");
          speakLSI("ba'ibai");
          neckServo.write(NECK_SERVO_MAX);
          delay(1000);
          break;
        case 10:
          Serial.println("キャンセル");
          speakLSI("kya'nnseru+shima'_su");
          break;
        case 11:
          Serial.println("yes");
          speakLSI("syouti");
          break;
        case 12:
          Serial.println("赤外線送信");
          speakLSI("sekigaisenno/so-shinn");
          // IrSender.sendRaw(tempAddress, tempCommand, 0);
          break;
        case 13:
          Serial.println("写真");
          speakLSI("satsue-shima'_su");
          takePhoto(5);
          break;
        case 14:
          Serial.println("");
          speakLSI("");
          break;
        case 15:
          Serial.println("test!!");
          speakLSI("te'_sutode_su");
          break;
        default:
          isCalled = true;
          // isTrue = false;
          // Serial.print(read);
          // Serial.println("その他がある");
          break;
      }
      // if (isTrue) callTime = millis();
    }
    if (isCalled && millis() - callTime >= VALID_CALL_TIME) isCalled = false;
  }


  // //IR receive
  // if (IrReceiver.decode()) {
  //   // if (!(IrReceiver.decodedIRData.address == 0 && IrReceiver.decodedIRData.command == 0)) {
  //   IrReceiver.printIRResultShort(&Serial);
  //   Serial.println(IrReceiver.decodedIRData.address);
  //   Serial.println(IrReceiver.decodedIRData.command);
  //   speakLSI("sekigaisenno/jushinn");
  //   speakLSI("hozonnshima'_suka ie'_su no'-");
  //   int vcRead = Vc.read();
  //   while (vcRead != 11 && vcRead != 7) {
  //     vcRead = Vc.read();
  //     delay(10);
  //   }
  //   if (vcRead == 11) {
  //     tempAddress = IrReceiver.decodedIRData.address;
  //     tempAddress = IrReceiver.decodedIRData.command;
  //     speakLSI("hozonnshima'_shita");
  //   } else {
  //     speakLSI("haki");
  //   }
  //   // }
  //   IrReceiver.resume();
  // }

  // if (IrReceiver.decode(&results)) {
  //   Serial.println("IR signal received!");
  //   delay(2000);
  //   // 受信した信号のデータをそのまま送信する
  //   IrSender.sendRaw(results.rawbuf, results.rawlen, 38);
  //   Serial.println("IR signal sent!");

  //   IrReceiver.resume();  // 次の信号受信の準備
  // }


  if (millis() - startMillis >= timeRemaining && !isKeepRotating) {
    motorControl(STOP, 0, 0);
  }
}

void printResult(HUSKYLENSResult result) {
  if (result.command == COMMAND_RETURN_BLOCK) {
    Serial.println(String() + F("Block:xCenter=") + result.xCenter + F(",yCenter=") + result.yCenter + F(",width=") + result.width + F(",height=") + result.height + F(",ID=") + result.ID);
  } else if (result.command == COMMAND_RETURN_ARROW) {
    Serial.println(String() + F("Arrow:xOrigin=") + result.xOrigin + F(",yOrigin=") + result.yOrigin + F(",xTarget=") + result.xTarget + F(",yTarget=") + result.yTarget + F(",ID=") + result.ID);
  } else {
    Serial.println("Object unknown!");
  }
}

//音声発声
void speakLSI(String text) {
  if (digitalRead(LSI_PLAY_PIN) == HIGH) {
    canSpeak = false;
    Serial1.println(text);
  }
  delay(50);
  while (digitalRead(LSI_PLAY_PIN) == LOW) {
    Vc.read();
    Serial.print(".");
    delay(50);
  }
  // delay(400);
  Vc.read();
  Serial.println("発声終了");
  canSpeak = true;
  Vc.read();
  delay(50);
}

//motor制御
void motorControl(Dirs dir, int speed, int time) {
  //speed max 255
  switch (dir) {
    case GO:
      // GOに対する処理
      digitalWrite(MOTOR_PIN1, HIGH);
      digitalWrite(MOTOR_PIN2, LOW);
      digitalWrite(MOTOR_PIN3, LOW);
      digitalWrite(MOTOR_PIN4, HIGH);
      analogWrite(ENA, speed + betweenR);
      analogWrite(ENB, speed);
      break;
    case BACK:
      // BACKに対する処理
      digitalWrite(MOTOR_PIN1, LOW);
      digitalWrite(MOTOR_PIN2, HIGH);
      digitalWrite(MOTOR_PIN3, HIGH);
      digitalWrite(MOTOR_PIN4, LOW);
      analogWrite(ENA, speed + betweenR);
      analogWrite(ENB, speed);
      break;
    case RIGHT_GO:
      // RIGHT_GOに対する処理
      digitalWrite(MOTOR_PIN1, LOW);
      digitalWrite(MOTOR_PIN2, LOW);
      digitalWrite(MOTOR_PIN3, LOW);
      digitalWrite(MOTOR_PIN4, HIGH);
      analogWrite(ENA, 0);  //LOW
      // analogWrite(ENA, speed - 70);  //LOW
      analogWrite(ENB, speed);  //HIGH
      break;
    case RIGHT_BACK:
      // RIGHT_BACKに対する処理
      digitalWrite(MOTOR_PIN1, LOW);
      digitalWrite(MOTOR_PIN2, LOW);
      digitalWrite(MOTOR_PIN3, HIGH);
      digitalWrite(MOTOR_PIN4, LOW);
      analogWrite(ENA, 0);      //LOW
      analogWrite(ENB, speed);  //HIGH
      break;
    case RIGHT_TURN:
      // RIGHT_TURNに対する処理
      digitalWrite(MOTOR_PIN1, LOW);
      digitalWrite(MOTOR_PIN2, HIGH);
      digitalWrite(MOTOR_PIN3, LOW);
      digitalWrite(MOTOR_PIN4, HIGH);
      analogWrite(ENA, speed + betweenR);
      analogWrite(ENB, speed);
      break;
    case LEFT_GO:
      // LEFT_GOに対する処理
      digitalWrite(MOTOR_PIN1, HIGH);
      digitalWrite(MOTOR_PIN2, LOW);
      digitalWrite(MOTOR_PIN3, LOW);
      digitalWrite(MOTOR_PIN4, LOW);
      analogWrite(ENA, speed + betweenR);  //HIGH
      analogWrite(ENB, 0);                 //LOW
      // analogWrite(ENB, speed - 70);  //LOW
      break;
    case LEFT_BACK:
      // LEFT_BACKに対する処理
      digitalWrite(MOTOR_PIN1, LOW);
      digitalWrite(MOTOR_PIN2, HIGH);
      digitalWrite(MOTOR_PIN3, LOW);
      digitalWrite(MOTOR_PIN4, LOW);
      analogWrite(ENA, speed + betweenR);  //HIGH
      analogWrite(ENB, 0);                 //LOW
      break;
    case LEFT_TURN:
      // LEFT_TURNに対する処理
      digitalWrite(MOTOR_PIN1, HIGH);
      digitalWrite(MOTOR_PIN2, LOW);
      digitalWrite(MOTOR_PIN3, HIGH);
      digitalWrite(MOTOR_PIN4, LOW);
      analogWrite(ENA, speed + betweenR);
      analogWrite(ENB, speed);
      break;
    case STOP:
      // STOPに対する処理
      digitalWrite(MOTOR_PIN1, LOW);
      digitalWrite(MOTOR_PIN2, LOW);
      digitalWrite(MOTOR_PIN3, LOW);
      digitalWrite(MOTOR_PIN4, LOW);
      analogWrite(ENA, 0);
      analogWrite(ENB, 0);
      break;
  }
  if (time >= 0) {
    startMillis = millis();
    timeRemaining = time;
    isKeepRotating = false;
  } else {  //0よりも低い場合は永遠に動く
    timeRemaining = 0;
    isKeepRotating = true;
  }
}


//写真を撮る
void takePhoto(int countDown) {
  for (int i = countDown; i > 0; i--) {
    Serial.println(i);
    Serial1.println("<NUMK VAL=" + String(i) + ">");
    delay(1000);
  }
  huskylens.savePictureToSDCard();
  speakLSI("kashaxtu");
}
