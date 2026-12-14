//Berikut adalah kode Arduino untuk proyek hand sanitizer otomatis menggunakan Arduino Uno, sensor ultrasonik HC-SR04, dan servo MG90S. Servo akan bergerak hanya jika sensor ultrasonik mendeteksi tangan dalam jarak tertentu (misalnya ≤ 15 cm).




//Skema Koneksi:

//1. HC-SR04 (Sensor Ultrasonik)

//VCC → 5V Arduino

//GND → GND Arduino

//Trig → Pin 9 Arduino

//Echo → Pin 10 Arduino



//2. Servo MG90S

//Merah (VCC) → 5V Arduino

//Coklat (GND) → GND Arduino

//Oranye (Sinyal) → Pin 6 Arduino







//Kode Arduino:

#include <Servo.h>

#define TRIG_PIN 9
#define ECHO_PIN 10
#define SERVO_PIN 6

Servo servoMotor;

void setup() {
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
    
    servoMotor.attach(SERVO_PIN);
    servoMotor.write(180); // Posisi awal servo (diam)

    Serial.begin(9600);
}

void loop() {
    long duration;
    int distance;

    // Kirim sinyal ultrasonik
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    // Baca pantulan sinyal
    duration = pulseIn(ECHO_PIN, HIGH);
    distance = duration * 0.034 / 2; // Hitung jarak dalam cm

    Serial.print("Jarak: ");
    Serial.print(distance);
    Serial.println(" cm");

    // Jika tangan terdeteksi (≤ 15 cm), servo bergerak
    if (distance > 0 && distance <= 15) {
        servoMotor.write(0); // Gerakkan servo ke 0 derajat
        delay(2000); // Tunggu 1 detik
        servoMotor.write(180); // Kembali ke posisi awal
    }

    delay(500); // Tunggu sebelum membaca ulang
}




//Cara Kerja:

//1. Sensor mendeteksi tangan dalam jarak ≤ 15 cm.


//2. Servo bergerak ke 0° (misalnya menekan pompa hand sanitizer).


//3. Setelah 1 detik, servo kembali ke posisi awal 90°.


//4. Jika tidak ada tangan terdeteksi, servo tetap diam di 90°.



//Kamu bisa men