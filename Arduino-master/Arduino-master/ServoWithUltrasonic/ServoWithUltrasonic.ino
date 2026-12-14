#include <Servo.h>

//int echoPin = 6; // Pin ECHO sensor ULTRASONIC
//int trigPin = 7; // Pin TRIG sensor ULTRASONIC
//int servo = 11;
#define echoPin 6
#define trigPin 7
#define servo 11
long duration, distanceCm;
Servo servo_9; // WAJIB menggunakan servo SG90

void setup() {
  Serial.begin(115200);
  servo_9.attach(servo); // Pin signal servo ke Arduino
  servo_9.write(90); // Servo mulai dari posisi 0 derajat
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  int xyz = 20; // Batas jarak dalam cm

  // Mengaktifkan sensor ultrasonic
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Mengukur jarak
  duration = pulseIn(echoPin, HIGH);
  distanceCm = duration * 0.034 / 2; // Hitung dalam cm

  Serial.print(distanceCm); // Tampilkan jarak di Serial Monitor
  Serial.println(" Cm");

  // Jika jarak kurang dari atau sama dengan 10 cm, buka servo ke 90 derajat dan tetap di sana
  if (distanceCm <= xyz) { 

    for (int i = 180; i >= 0; i-=1){
    servo_9.write(i); // Servo set ke 90 derajat
    Serial.println("Jarak sensor memenuhi syarat untuk membuka.");
    }
   
    delay(2000); // Menunggu 2 detik
    for (int z = 0; z <= 0; z +=1){
    servo_9.write(z); // Servo set ke 90 derajat
    Serial.println("Jarak sensor memenuhi syarat untuk membuka.");
    }

  }else{
    servo_9.write(90); // Menutup palang pintu kembali
    Serial.println("Jarak sensor tidak memenuhi syarat untuk membuka.");
  }

  delay(100); // Tunggu 3 detik sebelum membaca ulang
  //servo_9.write(90);
}
