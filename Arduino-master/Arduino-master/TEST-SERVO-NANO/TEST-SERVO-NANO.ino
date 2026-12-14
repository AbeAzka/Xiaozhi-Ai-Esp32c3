#include <Servo.h>
#define servo 12
Servo servo12;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  servo12.attach(servo); // Pin signal servo ke Arduino
  servo12.write(0); // Servo mulai dari posisi 0 derajat
}

void loop() {
  // put your main code here, to run repeatedly:
  for (int pos = 0; pos >= 180; pos += 1){
    servo12.write(pos);
  }
}
