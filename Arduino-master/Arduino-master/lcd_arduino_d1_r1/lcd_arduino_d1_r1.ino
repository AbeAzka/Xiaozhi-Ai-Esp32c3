#include <LiquidCrystal_I2C.h> // library LCD i2C
#include <Arduino.h>
#include <Servo.h>

Servo myservo;
LiquidCrystal_I2C lcd(0x27,16,2); // set Alamat hex (tentukan dengan cara
//scaning), untuk 16 kareakter dan 2 baris display
void setup()
{
  
lcd.init(); // inisialisasi lcd
// tuliskan tulisan di LCD
lcd.backlight(); //menghiupkan lampu latar
lcd.setCursor(0,0); //menentukan kursor mulai kolom ke 0 baris ke 0 (atas)
lcd.print("Latihan IOT"); //text yang akan ditampilkan
lcd.setCursor(0,1); //menentukan kursor mulai kolom ke 0 baris ke 1 (bawah)
lcd.print("LCD I2C Sukma");//text yang akan ditampilkan


myservo.attach(D12);
  
}
void loop()
{
  lcd.setCursor(0,0); //menentukan kursor mulai kolom ke 0 baris ke 0 (atas)
  lcd.print("Servo = 0°"); //text yang akan ditampilkan
  myservo.write(0);
  delay(2000);
  lcd.setCursor(0,0); //menentukan kursor mulai kolom ke 0 baris ke 0 (atas)
  lcd.print("Servo = 180°"); //text yang akan ditampilkan
  myservo.write(180);
  delay(2000);
}
