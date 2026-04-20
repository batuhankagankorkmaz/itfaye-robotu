const int alevSensorPin = A0; 
const int rolePin = 8; // Su pompasını tetikleyen röle

// Sensör eşik değeri ve püskürtme zamanlayıcısı
int alevEsik = 500; 
unsigned long sonPuskurtmeZamani = 0;
const long puskurtmeSuresi = 2000; // 2 saniye su sık
const long beklemeSuresi = 3000;   // 3 saniye bekle (aşırı püskürtmeyi engellemek için)

void setup() {
  pinMode(alevSensorPin, INPUT);
  pinMode(rolePin, OUTPUT);
  
  digitalWrite(rolePin, HIGH); // Röle aktif düşük (Low-level trigger) çalışıyorsa HIGH ile kapalı başlat
}

void loop() {
  int alevDurumu = analogRead(alevSensorPin);
  unsigned long simdikiZaman = millis();
  
  // Alev algılandıysa (değer eşiğin altına düştüyse)
  if (alevDurumu < alevEsik) {
    
    // Yeterli bekleme süresi geçtiyse suyu sık
    if (simdikiZaman - sonPuskurtmeZamani >= beklemeSuresi) {
      digitalWrite(rolePin, LOW); // Pompayı aç
      delay(puskurtmeSuresi);     // 2 saniye boyunca suyu bas
      digitalWrite(rolePin, HIGH); // Pompayı kapat
      
      sonPuskurtmeZamani = millis(); // Zamanlayıcıyı sıfırla
    }
  } 
  else {
    // Alev yoksa pompanın kesinlikle kapalı olduğundan emin ol
    digitalWrite(rolePin, HIGH); 
  }
  
  delay(100); // Sensörü yormamak için kısa bir okuma gecikmesi
}