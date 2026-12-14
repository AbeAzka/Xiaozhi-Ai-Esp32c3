#include <Servo.h>

const int trigPin = 10;  // Pin Trigger pada HC-SR04
const int echoPin = 9;   // Pin Echo pada HC-SR04
const int servoPin = 6;  // Pin untuk kontrol Servo

Servo tempatSampah;  // Membuat objek Servo untuk mengontrol penutup tempat sampah

long duration;
int distance;

void setup() {
  // Inisialisasi pin
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  // Inisialisasi servo
  tempatSampah.attach(servoPin);
  
  // Menutup penutup tempat sampah saat pertama kali dihidupkan
  tempatSampah.write(0); // posisi 0 derajat (penutup tertutup)
  
  Serial.begin(9600);

  delay(1000);
}

void loop() {
  // Kirim sinyal untuk mengukur jarak
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Hitung waktu pantulan
  duration = pulseIn(echoPin, HIGH);
  
  // Konversi ke jarak dalam cm
  distance = duration * 0.034 / 2;
  
  Serial.print("Jarak: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Jika jarak lebih kecil dari 10 cm, buka tempat sampah
  if (distance < 10) {
       close();
  } else {

    open();
    //delay(1000);
  }
  
  delay(5000);
}

void open(){
Serial.println("Menutup tempat sampah...");
    tempatSampah.write(150);  // Buka (90 derajat)
}

void close(){
 Serial.println("Membuka tempat sampah...");
    
    tempatSampah.write(0);   // Tutup (0 derajat)
}
