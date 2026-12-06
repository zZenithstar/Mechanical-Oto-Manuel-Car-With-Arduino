#include <Servo.h>
#include <SoftwareSerial.h>

// Bluetooth için Sanal Seri Port (RX, TX)
SoftwareSerial BTSerial(12, 13); // RX = 12, TX = 13

// Pin Tanımlamaları
const int trigPin = A1;
const int echoPin = A0;
const int servoPin = 5;

// Motor Sürücü Pinleri (L298N)
const int enA = 6;
const int in1 = 7;
const int in2 = 8;
const int in3 = 9;
const int in4 = 10;
const int enB = 11;

Servo myServo;

// Mod Kontrolü: true = Otonom (Engel Kaçan), false = Manuel (Bluetooth Kontrollü)
bool autonomousMode = true; 

const int leftSpeed = 230;  
const int rightSpeed = 230; 

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  pinMode(enA, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  
  myServo.attach(servoPin);
  myServo.write(90); // Servoyu ortala
  
  Serial.begin(9600);
  BTSerial.begin(9600); // Bluetooth baud hızı
  
  Serial.println("Sistem Hazir. Bluetooth bekleniyor...");
}

void loop() {
  // 1. Önce Bluetooth'tan veri gelmiş mi kontrol et
  if (BTSerial.available() > 0) {
    char command = BTSerial.read();
    Serial.print("Gelen Komut: ");
    Serial.println(command);

    // Mod Değiştirme Komutları
    if (command == 'A' || command == 'a') {
      autonomousMode = true;
      Serial.println("Mod: Otonom (Engel Kacan)");
    } 
    else if (command == 'M' || command == 'm') {
      autonomousMode = false;
      stopCar();
      Serial.println("Mod: Manuel (Bluetooth Kontrollu)");
    }

    // Eğer Manuel moddaysak, gelen harfe göre aracı hareket ettir
    if (!autonomousMode) {
      switch (command) {
        case 'F' || 'f': // İleri
          moveForward();
          break;
        case 'B'|| 'b': // Geri
          moveBackward();
          break;
        case 'L'|| 'l': // Sol
          turnLeft();
          break;
        case 'R'|| 'r': // Sağ
          turnRight();
          break;
        case 'S'|| 's': // Dur
          stopCar();
          break;
      }
    }
  }

  // 2. Eğer Otonom mod aktifse normal engel kaçma döngüsünü çalıştır
  if (autonomousMode) {
    int distance = getDistance();

    if (distance > 0 && distance < 50) {
      stopCar();
      delay(200);
      
      moveBackward();
      delay(400);
      stopCar();
      delay(200);
      
      int leftDistance = lookLeft();
      delay(200);
      int rightDistance = lookRight();
      delay(200);
      
      if (leftDistance > rightDistance) {
        turnLeft();
        delay(800);
      } else {
        turnRight();
        delay(800);
      }
      stopCar();
      delay(200);
    } else {
      moveForward();
    }
    delay(50);
  }
}

int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  long duration = pulseIn(echoPin, HIGH, 30000); 
  int cm = duration * 0.034 / 2;
  return cm;
}

int lookLeft() {
  myServo.write(170);
  delay(600);
  int distance = getDistance();
  myServo.write(90);
  delay(400);
  return distance;
}

int lookRight() {
  myServo.write(10);
  delay(600);
  int distance = getDistance();
  myServo.write(90);
  delay(400);
  return distance;
}

void moveForward() {
  analogWrite(enA, leftSpeed);
  analogWrite(enB, rightSpeed);
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void moveBackward() {
  analogWrite(enA, leftSpeed);
  analogWrite(enB, rightSpeed);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void turnLeft() {
  analogWrite(enA, 160);
  analogWrite(enB, 255);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void turnRight() {
  analogWrite(enA, 255);
  analogWrite(enB, 160);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void stopCar() {
  analogWrite(enA, 0);
  analogWrite(enB, 0);
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}