byte ldr = A2;
byte led = 13;
byte led2 = 12;
int nilai;
int nilai2;
#include <dht.h>
#define sensor A0 
dht DHT;
// RGB LED - Warna acak LED RGB
 
int tunda = 1000; //nilai tunda 1 detik
int merah = 6; //nama alias pin 6 dengan nama merah
int hijau = 5; //nama alias pin 5 dengan nama hijau
int biru = 3; //nama alias pin 3 dengan nama biru


void setup() {
  pinMode(led, OUTPUT);
  Serial.begin(9600);
  Serial.begin(9600);
  delay(500);
  Serial.println("Sensor Suhu dan Kelembaban Udara dg DHT11\n\n");
  delay(2000);
  //deklarasi untuk purpose output
pinMode(merah, OUTPUT);
pinMode(hijau, OUTPUT);
pinMode(biru, OUTPUT);
 
}

void loop() {
  
  nilai = analogRead(ldr);
  Serial.print("Nilai LDR: ");
  Serial.println(nilai);

  if (nilai < 800) {
    digitalWrite(led, HIGH);
  }
  else {
    digitalWrite(led, LOW);
  }
  DHT.read11(sensor);
  Serial.print("Kelembaban udara = ");
  Serial.print(DHT.humidity);
  Serial.print("% ");
  Serial.print("Suhu = ");
  Serial.print(DHT.temperature); 
  Serial.println(" C ");
  delay(6000); 
  nilai2 = DHT.temperature;
  if (nilai2 > 28.00) {
    digitalWrite(led2, HIGH);
  }
  else {
    digitalWrite(led2, LOW);
    
  //penulisan PWM dengan nilai acak dengan nilai tunda 1 detik
analogWrite(biru, random(255));
analogWrite(merah, random(255));
analogWrite(hijau, random(255));
delay(tunda);
   
 }
}
