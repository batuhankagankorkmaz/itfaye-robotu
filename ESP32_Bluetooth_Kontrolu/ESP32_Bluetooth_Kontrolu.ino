#include <SoftwareSerial.h>

// ESP32'den gelen veriyi okumak için (RX: 2, TX: 3)
// NOT: ESP32'nin TX pininden Arduino'nun 2 numaralı pinine gelirken gerilim bölücü kullanıyoruz!
SoftwareSerial espSerial(2, 3); 

// L298N Motor Sürücü Pinleri (Sağa çekmeyi engelleyecek şekilde ayarlanmış hali)
const int IN1 = 7;
const int IN2 = 6;
const int IN3 = 4;
const int IN4 = 5;

void setup() {
  espSerial.begin(9600); // ESP32 ile aynı hızda haberleşme
  
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  
  motorlariDurdur();
}

void loop() {
  if (espSerial.available()) {
    char komut = espSerial.read();
    
    switch (komut) {
      case 'W': ileriGit(); break;
      case 'S': geriGit(); break;
      case 'D': sagaDon(); break;
      case 'A': solaDon(); break;
      case '0': motorlariDurdur(); break;
    }
  }
}

// -- Hareket Fonksiyonları (Yönler dengelenmiş durumda) --
void ileriGit() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void geriGit() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void sagaDon() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void solaDon() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void motorlariDurdur() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}