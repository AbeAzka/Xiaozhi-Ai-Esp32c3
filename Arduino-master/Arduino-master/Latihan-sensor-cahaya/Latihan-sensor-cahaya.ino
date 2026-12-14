byte ldr = A2;
byte led = 13;
int nilai;
#include <dht.h>
#define sensor A0 
dht DHT;


void setup() {
  pinMode(led, OUTPUT);
  Serial.begin(9600);
  Serial.begin(9600);
  delay(500);
  Serial.println("Sensor Suhu dan Kelembaban Udara dg DHT11\n\n");
  delay(6000);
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
}
