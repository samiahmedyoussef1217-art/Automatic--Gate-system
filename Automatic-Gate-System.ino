#include <Servo.h>

Servo gateServo;

// نفس توصيلاتك بالظبط بدون أي تغيير
const int trigPin = 7;
const int echoPin = 6;
const int servoPin = 8;
const int buzzerPin = 9;

// زوايا الباب الأساسية
const int openAngle = 90;  // زاوية الفتح
const int closeAngle = 0;  // زاوية القفل الثابتة

// مسافة الاستشعار (15 سم) ومدة فتح الباب (3 ثواني)
const int detectionDistance = 15; // يفتح على بعد 15 سم أو أقل
const int openDuration = 3000;    // 3000 مللي ثانية = 3 ثواني

bool gateOpen = false;

float getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) {
    return -1;
  }
  return duration * 0.0343 / 2;
}

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  gateServo.attach(servoPin);
  gateServo.write(closeAngle);
  digitalWrite(buzzerPin, LOW);
}

void loop() {
  float distance = getDistance();

  Serial.print("Distance: ");
  Serial.println(distance);

  // لو في جسم قرب لمسافة 15 سم أو أقل
  if (distance > 0 && distance <= detectionDistance) {

    if (!gateOpen) {
      // 1. فتح الباب
      gateServo.write(openAngle);
      gateOpen = true;
      Serial.println("Gate Open");

      // 2. صوت تنبيه قصير جداً لحظة الفتح
      digitalWrite(buzzerPin, HIGH);
      delay(200);
      digitalWrite(buzzerPin, LOW);

      // 3. انتظار 3 ثواني والباب مفتوح
      delay(openDuration);
    }
  }
  // لو الجسم بعد وانتهت مهلة الـ 3 ثواني
  else {
    if (gateOpen) {
      gateServo.write(closeAngle);
      gateOpen = false;
      Serial.println("Gate Closed");
    }
  }

  delay(100);
}
