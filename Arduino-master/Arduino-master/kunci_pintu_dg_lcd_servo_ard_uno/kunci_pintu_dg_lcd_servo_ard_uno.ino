#include <Servo.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Password.h>
#define buzzer A0

Servo servo;
Servo servo2;
Servo servo3;
Servo servo4;
LiquidCrystal_I2C lcd(0x27, 16, 2);
String newPasswordString; //hold the new password
char newPassword[6]; //charater string of newPasswordString
byte a = 5;
bool value = false;
bool value2 = false;
bool value3 = false;
bool value4 = false;
Password password = Password("0123"); //Enter your password
Password password2 = Password("4567"); //Enter your password
Password password3 = Password("8910"); //Enter your password
Password password4 = Password("1112"); //Enter your password
byte maxPasswordLength = 6;
byte currentPasswordLength = 0;
const byte ROWS = 4; // Four rows
const byte COLS = 4; // Four columns
char keys[ROWS][COLS] = {

  {'D', 'C', 'B', 'A'},

  {'#', '9', '6', '3'},

  {'0', '8', '5', '2'},

  {'*', '7', '4', '1'},

};
byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, 9};
Keypad keypad = Keypad( makeKeymap(keys), rowPins, colPins, ROWS, COLS );
void setup() {
  Serial.begin(9600);
  pinMode(buzzer, OUTPUT);
  servo.attach(10);
  servo2.attach(12);
  servo3.attach(13);
  servo4.attach(11);
  servo.write(150);
  servo2.write(150);
  servo3.write(150);
  servo4.write(150);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(3, 0);
  lcd.print("WELCOME :)");
  lcd.setCursor(0, 1);
  lcd.print("[PROTOTYPE]");
  delay(3000);
  lcd.clear();
}

void loop() {
  lcd.setCursor(1, 0);
  lcd.print("ENTER PASSWORD");
  char key = keypad.getKey();
  if (key != NO_KEY) {
    Serial.println(key);
    delay(60);
    if (key == 'C') {
      resetPassword();
    } else if (key == 'D') {
      if (value == true) {
        doorlocked();
        value = false;
      } else if (value == false) {
        dooropen();
        value = true;
      } 
    } else {
      tone(buzzer, 1000);
      processNumberKey(key);
    }
  }
}

void processNumberKey(char key) {

  lcd.setCursor(a, 1);

  lcd.print("*");

  a++;

  if (a == 11) {

    a = 5;

  }

  currentPasswordLength++;

  password.append(key);
  password2.append(key);
  password3.append(key);
  


  if (currentPasswordLength == maxPasswordLength) {

    doorlocked();

    dooropen();



  }
  delay(300);
  noTone(buzzer);

}



void dooropen() {

  if (password.evaluate()) {

    tone(buzzer, 1000);

    delay(300);

    noTone(buzzer);
    servo.write(0);

    delay(100);

    lcd.setCursor(0, 0);

    lcd.print("CORRECT PASSWORD");

    lcd.setCursor(0, 1);

    lcd.print("DOOR 1 OPENED");

    delay(2000);

    lcd.clear();

    a = 5;

  }else if (password2.evaluate()) {

    tone(buzzer, 1000);

    delay(300);

    noTone(buzzer);
    servo2.write(0);

    delay(100);

    lcd.setCursor(0, 0);

    lcd.print("CORRECT PASSWORD");

    lcd.setCursor(0, 1);

    lcd.print("DOOR 2 OPENED");

    delay(2000);

    lcd.clear();

    a = 5;

  }else if (password3.evaluate()) {

    tone(buzzer, 1000);

    delay(300);

    noTone(buzzer);
    servo3.write(0);

    delay(100);

    lcd.setCursor(0, 0);

    lcd.print("CORRECT PASSWORD");

    lcd.setCursor(0, 1);

    lcd.print("DOOR 3 OPENED");

    delay(2000);

    lcd.clear();

    a = 5;

  } else {

    tone(buzzer, 1000);

    delay(200);

    noTone(buzzer);

    delay(200);

    tone(buzzer, 1000);

    delay(200);

    noTone(buzzer);

    delay(200);

    tone(buzzer, 1000);

    delay(200);

    noTone(buzzer);

    delay(200);

    lcd.setCursor(0, 0);

    lcd.print("WRONG PASSWORD!");

    lcd.setCursor(0, 1);

    lcd.print("PLEASE TRY AGAIN");

    delay(2000);

    lcd.clear();

    a = 5;

  }

  resetPassword();

}



void resetPassword() {

  password.reset();
  password2.reset();
  password3.reset();

  currentPasswordLength = 0;

  lcd.clear();

  a = 5;

}



void doorlocked() {

  if (password.evaluate()) {

    tone(buzzer, 1000);

    delay(300);

    noTone(buzzer);

    servo.write(150);

    delay(100);

    lcd.setCursor(0, 0);

    lcd.print("CORRECT PASSWORD");

    lcd.setCursor(2, 1);

    lcd.print("DOOR 1 LOCKED");

    delay(2000);

    lcd.clear();

    a = 5;

  }else if (password2.evaluate()) {

    tone(buzzer, 1000);

    delay(300);

    noTone(buzzer);

    servo2.write(150);

    delay(100);

    lcd.setCursor(0, 0);

    lcd.print("CORRECT PASSWORD");

    lcd.setCursor(2, 1);

    lcd.print("DOOR 2 LOCKED");

    delay(2000);

    lcd.clear();

    a = 5;

  }else if (password3.evaluate()) {

    tone(buzzer, 1000);

    delay(300);

    noTone(buzzer);

    servo3.write(150);

    delay(100);

    lcd.setCursor(0, 0);

    lcd.print("CORRECT PASSWORD");

    lcd.setCursor(2, 1);

    lcd.print("DOOR 3 LOCKED");

    delay(2000);

    lcd.clear();

    a = 5;

  } else {

    tone(buzzer, 1000);

    delay(200);

    noTone(buzzer);

    delay(200);

    tone(buzzer, 1000);

    delay(200);

    noTone(buzzer);
    delay(200);

    tone(buzzer, 1000);

    delay(200);

    noTone(buzzer);

    delay(200);

    tone(buzzer, 1000);

    delay(200);

    noTone(buzzer);

    delay(200);

    lcd.setCursor(0, 0);

    lcd.print("WRONG PASSWORD!");

    lcd.setCursor(0, 1);

    lcd.print("PLEASE TRY AGAIN");

    delay(2000);

    lcd.clear();

    a = 5;

  }

  resetPassword();

}
