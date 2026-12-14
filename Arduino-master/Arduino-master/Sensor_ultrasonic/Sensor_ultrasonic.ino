#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
const int trigPin = 9;
const int echoPin = 10;
long duration;
int jarakCm, jarakInch;

void setup() {
  // put your setup code here, to run once:
lcd.init();
lcd.backlight();
pinMode(trigPin, OUTPUT);
pinMode(echoPin, INPUT);

}

void loop() {
  // put your main code here, to run repeatedly:
digitalWrite(trigPin, LOW);
delayMicroseconds(2);
digitalWrite(trigPin, HIGH);
delayMicroseconds(10);
digitalWrite(trigPin, LOW);

duration = pulseIn(echoPin, HIGH);
jarakCm= duration*0.034/2;
jarakInch = duration*0.0133/2;

lcd.setCursor(0,0);
lcd.print("Jarak: ");
lcd.print(jarakCm);
lcd.print("  cm");
delay(500);
lcd.setCursor(0,1);
lcd.print("Jarak: ");
lcd.print(jarakInch);
lcd.print(" inch");
delay(500);
lcd.setCursor(0,2);
lcd.print(" Sensor Ultrasonic");
}
