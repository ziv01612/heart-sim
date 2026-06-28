#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); 
Servo heartServo; 

const int servoPin = 9;//伺服馬達
const int valve1Pin = 7; //震動模組1
const int valve2Pin = 10; //震動模組2
const int trigPin = 5; //超音波發送
const int echoPin = 6; //收訊

// 定義心臟圖案 (0: 大心臟, 1: 小心臟)
byte bigHeart[8] = {0b00000, 0b01010, 0b11111, 0b11111, 0b11111, 0b01110, 0b00100, 0b00000};
byte smallHeart[8] = {0b00000, 0b00000, 0b01010, 0b01110, 0b01110, 0b00100, 0b00000, 0b00000};

void setup() {
  heartServo.attach(servoPin);
  heartServo.write(0);
  pinMode(valve1Pin, OUTPUT);
  pinMode(valve2Pin, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  lcd.init();
  lcd.backlight();
  lcd.createChar(0, bigHeart);
  lcd.createChar(1, smallHeart);
}

void loop() {
  long duration, distance;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  // 感應區間：1cm - 5cm
  if (distance >= 1.0 && distance <= 5.0) {
    int heartRateDelay = map((int)(distance * 10), 10, 50, 100, 700);
    
    performSyncHeartBeat();
    
    delay(heartRateDelay);
  } else {
    // 待機狀態
    heartServo.write(0);
    digitalWrite(valve1Pin, LOW);
    digitalWrite(valve2Pin, LOW);
    
    // 只在剛進入待機時清空一次，避免螢幕閃爍
    lcd.setCursor(0, 0);
    lcd.print(""); 
    delay(200); 
  }
}

void performSyncHeartBeat() {
  // 1. 收縮期 (Systole)：這是心臟用力擠壓的階段，時間要稍微長一點
  lcd.setCursor(7, 0);
  lcd.write(0); // 顯示大心臟
  
  digitalWrite(valve1Pin, HIGH);
  digitalWrite(valve2Pin, HIGH);
  
  // 馬達收縮到 60 度
  for(int pos = 0; pos <= 60; pos += 15) {
    heartServo.write(pos);
    delay(5);
  }
  
  // 【關鍵修改】：延長收縮的「頂峰」停留時間，讓眼睛看得清楚現在是大心臟
  delay(150); 
  
  digitalWrite(valve1Pin, LOW);
  digitalWrite(valve2Pin, LOW);
  
  // 2. 舒張期 (Diastole)：迅速回彈
  lcd.setCursor(7, 0);
  lcd.write(1); // 顯示小心臟
  
  // 馬達舒張回到 0 度
  for(int pos = 60; pos >= 0; pos -= 15) {
    heartServo.write(pos);
    delay(5);
  }
  
  // 【關鍵修改】：舒張後加一個小停頓，與下一次心跳拉開距離
  delay(50); 
}