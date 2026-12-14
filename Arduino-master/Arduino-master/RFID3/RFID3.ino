#include <SPI.h> //library serial parallel interface
#include <Wire.h> //library untuk wire i2c
#include <RFID.h> //library RFID
#include <LiquidCrystal_I2C.h> //library LCD+I2c

LiquidCrystal_I2C lcd(0x27,16,2);  //Intialize LCD Display at address 0x27

#define sda 10 //pin Serialdata (SDA)
#define rst 9 //pin reset

RFID rfid(sda,rst);

void setup(){
  Serial.begin(9600); //baud komunikasi serial monitor
  lcd.init();
  lcd.setBacklight(255); //menghidupkan lampu latar LCD
  SPI.begin(); //Prosedur antar muka SPI
  rfid.init(); //Memulai inialisasi module RFID

 lcd.setCursor (0,0);
 lcd.print("***Selamat Datang***");
 lcd.setCursor (0,1);
 lcd.print("-Made by Azka-");
 delay (4000);
 lcd.clear();
}

void loop(){
  lcd.setCursor (0,0);
  lcd.print("-Silahkan Scan RFID-");
  lcd.setCursor (0,1);
  lcd.print("Catat IDnya");

if(rfid.isCard()){
if(rfid.readCardSerial()){
  lcd.setCursor (0,0);
  lcd.print("ID terbaca :  ");

  lcd.setCursor (0,1);
  Serial.print(rfid.serNum[0]); //serial no.1
  Serial.print(" ");
  lcd.print(rfid.serNum[0]);

  Serial.print(rfid.serNum[1]); //serial no.2
  Serial.print(" ");
  lcd.print(rfid.serNum[0]);

  Serial.print(rfid.serNum[1]); //serial no.2
  Serial.print(" ");
  lcd.print(rfid.serNum[1]);

  Serial.print(rfid.serNum[2]); //serial no.3
  Serial.print(" ");
  lcd.print(rfid.serNum[2]);

  Serial.print(rfid.serNum[3]); //serial no.4
  Serial.print(" ");
  lcd.print(rfid.serNum[3]);

  Serial.print(rfid.serNum[4]); //serial no.5
  Serial.println("");

  delay(10000);
  lcd.clear();
  }   }
        }
  
