/*
 ==================<PIN LOC>=================
 KEYPAD_I2C VCC > 5v
            GND > GND
            SDA > SDA
            SCL > SCL

 LCD_I2C    VCC > 5v
            GND > GND
            SDA > A4
            SCL > A5

 SERVO_1    COLKAT  > GND
            MERAH   > 5V
            KUNING  > 10

 SERVO_2    COLKAT  > GND
            MERAH   > 5V
            KUNING  > 12

 SERVO_3    COLKAT  > GND
            MERAH   > 5V
            KUNING  > 11

 SERVO_4    COLKAT  > GND
            MERAH   > 5V
            KUNING  > 13

 BUZZER     + > A0
            - > GND

*/
#include <Keypad_I2C.h>
#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#define buzzer A0

int i2caddress = 0x20; // alamat PCF8574, semua pin A0 - A2 ke Ground.
byte a = 5;
Servo myservo, myservo2, myservo3, myservo4;

LiquidCrystal_I2C lcd(0x27, 16, 2);

#define Password_Lenght 5 // Give enough room for six chars + NULL char

int pos = 0;    // variable to store the servo position

char Data[Password_Lenght]; // 6 is the number of chars it can hold + the null char = 7
char Master[Password_Lenght] = "1234";     //Change PASSWORD here
char Master2[Password_Lenght] = "5678";     //Change PASSWORD here
char Master3[Password_Lenght] = "9100";     //Change PASSWORD here
char Master4[Password_Lenght] = "1112";     //Change PASSWORD here
char Secret[Password_Lenght] = "ABCD";     //Change PASSWORD here
byte data_count = 0, master_count = 0;
bool Pass_is_good;
char customKey;

int countSrv1 = 0;
int countSrv2 = 0;
int countSrv3 = 0;
int countSrv4 = 0;

byte maxPasswordLength = 6;
byte currentPasswordLength = 0;

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

// define active Pin (4x4)
byte rowPins [ROWS] = {0, 1, 2, 3}; // Connect to Keyboard Row Pin
byte colPins [COLS] = {4, 5, 6, 7}; // Connect to Pin column of keypad.

bool door = true;

//Servo Type Bool
bool servo1;
bool servo2;
bool servo3;
bool servo4;
bool servoall;

//Keypad customKeypad( makeKeymap(keys), rowPins, colPins, ROWS, COLS); //initialize an instance of class NewKeypad
Keypad_I2C customKeypad = Keypad_I2C( makeKeymap(keys), rowPins, colPins, ROWS, COLS, i2caddress, PCF8574  );

void setup()
{
  Wire .begin ();
  Serial.begin(9600);

  customKeypad.begin(makeKeymap (keys));
  myservo.attach(10);
  myservo2.attach(12);
  myservo3.attach(11);
  myservo4.attach(13);
  myservo2.write(150);    
  myservo3.write(150);    
  myservo4.write(150);  
  ServoClose();
  pinMode(buzzer, OUTPUT);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(3, 0);
  lcd.print("Lock Door");
  lcd.setCursor(0, 1);
  lcd.print("Project By Azka");
  delay(1000);
  lcd.clear();
  lcd.setCursor(3, 0);
  lcd.print("Starting");
  lcd.setCursor(4, 1);
  lcd.print("System");
  delay(400);
  lcd.setCursor(11, 0);
  lcd.print(".");
  delay(400);
  lcd.setCursor(12, 0);
  lcd.print(".");
  delay(400);
  lcd.setCursor(13, 0);
  lcd.print(".");
  delay(400);
  lcd.setCursor(14, 0);
  lcd.print(".");
  delay(2000);
  lcd.clear();
}

void loop()
{
  if (door == false)
  {
    customKey = customKeypad.getKey();

    if (customKey == '#')

    {

      lcd.clear();
      //      tone(buzzer, 1000);
      //      lcd.setCursor (3, 0);
      //      lcd.print("Locking");
      //      delay(500);
      //      noTone(buzzer);
      //      delay (500);
      //
      //      tone(buzzer, 1000);
      //      lcd.setCursor (10, 0);
      //      lcd.print(".");
      //      delay(500);
      //      noTone(buzzer);
      //      delay (500);
      //
      //      tone(buzzer, 1000);
      //      lcd.setCursor (11, 0);
      //      lcd.print(".");
      //      delay(500);
      //      noTone(buzzer);
      //      delay (500);
      //
      //      tone(buzzer, 1000);
      //      lcd.setCursor (12, 0);
      //      lcd.print(".");
      //      delay(500);
      //      noTone(buzzer);
      //      delay (500);
      //
      //      tone(buzzer, 1000);
      //      lcd.setCursor (13, 0);
      //      lcd.print(".");
      //      delay(500);
      //      noTone(buzzer);
      //      lcd.clear();
      //      ServoClose();
      //      ServoClose2();
      //      ServoClose3();
      //      ServoClose4();
      //      lcd.setCursor (5, 0);
      //      lcd.print("LOCKED");
      //      tone(buzzer, 1000);
      //      delay (500);
      //      noTone(buzzer);
      //      delay (1000);
      door = true;

      if (servo1 == true) {
        ServoClose();
        lcd.clear();
        lcd.setCursor (1, 0);
        lcd.print("DOOR 1 LOCKED!");
        tone(buzzer, 1000);
        delay (500);
        noTone(buzzer);
        delay(3000);
        servo1 = false;
      } else if (servo2 == true) {
        ServoClose2();
        lcd.clear();
        lcd.setCursor (1, 0);
        lcd.print("DOOR 2 LOCKED!");
        tone(buzzer, 1000);
        delay (500);
        noTone(buzzer);
        delay(3000);
        servo2 = false;
      } else if (servo3 == true) {
        ServoClose3();
        lcd.clear();
        lcd.setCursor (1, 0);
        lcd.print("DOOR 3 LOCKED!");
        tone(buzzer, 1000);
        delay (500);
        noTone(buzzer);
        delay(3000);
        servo3 = false;
      } else if (servo4 == true) {
        ServoClose4();
        lcd.clear();
        lcd.setCursor (1, 0);
        lcd.print("DOOR 4 LOCKED!");
        tone(buzzer, 1000);
        delay (500);
        noTone(buzzer);
        delay(3000);
        servo4 = false;
      } else if (servoall == true) {
        ServoClose();
        ServoClose2();
        ServoClose3();
        ServoClose4();
        lcd.clear();
        lcd.setCursor (0, 0);
        lcd.print("ALL DOOR LOCKED!");
        tone(buzzer, 1000);
        delay (500);
        noTone(buzzer);
        delay(3000);
        servoall = false;
      } else {
        lcd.clear();
        lcd.setCursor (0, 0);
        lcd.print("Error!");
        lcd.setCursor (0, 1);
        lcd.print("Press reset btn!");
      }
    }
    //    else if (customKey == '*') {
    //      lcd.clear();
    //      lcd.setCursor (0, 0);
    //      lcd.print("DOOR COUNT OPENED");
    //      lcd.setCursor (0, 1);
    //      lcd.print("1:");
    //      lcd.print(countSrv1);
    //      lcd.print(",");
    //      lcd.print("2:");
    //      lcd.print(countSrv2);
    //      lcd.print(",");
    //      lcd.print("3:");
    //      lcd.print(countSrv3);
    //      lcd.print(",");
    //      lcd.print("4:");
    //      lcd.print(countSrv4);
    //      delay(5000);
    //    }
  }

  else Open();
}

void clearData()
{
  while (data_count != 0)
  { // This can be used for any array size,
    Data[data_count--] = 0; //clear array for new data
  }
  return;
}

//OPEN

void ServoOpen()
{

  myservo.write(0);              // tell servo to go to position in variable 'pos'
  delay(15);                       // waits 15ms for the servo to reach the position

}

void ServoOpen2()
{

  myservo2.write(0);              // tell servo to go to position in variable 'pos'
  delay(15);                       // waits 15ms for the servo to reach the position

}

void ServoOpen3()
{

  myservo3.write(0);              // tell servo to go to position in variable 'pos'
  delay(15);                       // waits 15ms for the servo to reach the position

}

void ServoOpen4()
{

  myservo4.write(0);              // tell servo to go to position in variable 'pos'
  delay(15);                       // waits 15ms for the servo to reach the position

}
//CLOSE

void ServoClose()
{

  myservo.write(150);              // tell servo to go to position in variable 'pos'
  delay(15);                       // waits 15ms for the servo to reach the position

}

void ServoClose2()
{

  myservo2.write(150);              // tell servo to go to position in variable 'pos'
  delay(15);                       // waits 15ms for the servo to reach the position

}

void ServoClose3()
{

  myservo3.write(150);              // tell servo to go to position in variable 'pos'
  delay(15);                       // waits 15ms for the servo to reach the position

}

void ServoClose4()
{

  myservo4.write(150);              // tell servo to go to position in variable 'pos'
  delay(15);                       // waits 15ms for the servo to reach the position

}

void Open()
{
  //  lcd.setCursor(0, 0);
  //  lcd.print("Select Menu");
  //  lcd.setCursor(0, 1);
  //  lcd.print("(D) or (C)");
  customKey = customKeypad.getKey();
  lcd.setCursor(0, 0);
  lcd.print("Enter Password : ");


  if (customKey) // makes sure a key is actually pressed, equal to (customKey != NO_KEY)
  {
    Serial.println(customKey);
    tone(buzzer, 1000);
    //lcd.setCursor(0, 1);
    //lcd.print("****");     //To hide your PASSWORD, make sure its the same lenght as your password
    Data[data_count] = customKey; // store char into data array
    lcd.setCursor(a, 1);
    lcd.print("*");
    //lcd.setCursor(data_count, 1);
    //lcd.setCursor(data_count, 1); // move cursor to show each new char
    a++;

    if (a == 11) {

      a = 5;

    }
    //lcd.print(Data[data_count]); // print char at said cursor
    data_count++; // increment data array by 1 to store new char, also keep track of the number of chars entered
    delay(300);
    noTone(buzzer);


    //    switch (customKey)
    //    {
    //      //    case 'D':  //customKey is '1'
    //      //
    //      //
    //      //
    //      //      break;
    //      case 'C':  //customKey is '1'
    //        lcd.clear();
    //        lcd.setCursor (0, 0);
    //        lcd.print("DOOR COUNT OPENED");
    //        lcd.setCursor (0, 1);
    //        lcd.print("1:");
    //        lcd.print(countSrv1);
    //        lcd.print(",");
    //        lcd.print("2:");
    //        lcd.print(countSrv2);
    //        lcd.print(",");
    //        lcd.print("3:");
    //        lcd.print(countSrv3);
    //        lcd.print(",");
    //        lcd.print("4:");
    //        lcd.print(countSrv4);
    //        delay(5000);
    //        break;
    //      default:
    //        lcd.clear();
    //        lcd.setCursor(0, 0);
    //        lcd.print("Select Menu");
    //        lcd.setCursor(0, 1);
    //        lcd.print("(D) or (C)");
    //
    //    }


  }

  //  if (customKey) {
  //
  //    if (customKey == "C") {
  //
  //      lcd.clear();
  //      lcd.setCursor (0, 0);
  //      lcd.print("DOOR COUNT OPENED");
  //      lcd.setCursor (0, 1);
  //      lcd.print("1:");
  //      lcd.print(countSrv1);
  //      lcd.print(",");
  //      lcd.print("2:");
  //      lcd.print(countSrv2);
  //      lcd.print(",");
  //      lcd.print("3:");
  //      lcd.print(countSrv3);
  //      lcd.print(",");
  //      lcd.print("4:");
  //      lcd.print(countSrv4);
  //      delay(5000);
  //    } else if (customKey == "D") {
  //      lcd.clear();
  //      lcd.setCursor(0, 0);
  //      lcd.print("Enter Password : ");
  //
  //
  //      tone(buzzer, 1000);
  //      lcd.setCursor(0, 1);
  //      lcd.print("******");     //To hide your PASSWORD, make sure its the same lenght as your password
  //      Data[data_count] = customKey; // store char into data array
  //      lcd.setCursor(data_count, 1);
  //      //lcd.print("*");
  //      //lcd.setCursor(data_count, 1);
  //      //lcd.setCursor(data_count, 1); // move cursor to show each new char
  //
  //      lcd.print(Data[data_count]); // print char at said cursor
  //      data_count++; // increment data array by 1 to store new char, also keep track of the number of chars entered
  //
  //
  //
  //
  //
  //
  //      delay(300);
  //      noTone(buzzer);
  //      //    processNumberKey(customKey);
  //    }
  //  }


  if (data_count == Password_Lenght - 1) // if the array index is equal to the number of expected chars, compare data to master
  {
    if (!strcmp(Data, Master)) // equal to (strcmp(Data, Master) == 0)
    {
      lcd.clear();
      ServoOpen();
      lcd.print("DOOR 1 OPENED");
      lcd.setCursor(0, 1);
      lcd.print("Press # to close");
      door = false;
      servo1 = true;
      servo2 = false;
      servo3 = false;
      servo4 = false;
      countSrv1++;
      a = 5;
      tone(buzzer, 1000);
      delay (500);
      noTone(buzzer);
    }
    else if (!strcmp(Data, Master2)) // equal to (strcmp(Data, Master) == 0)
    {
      lcd.clear();
      ServoOpen2();
      lcd.print("DOOR 2 OPENED");
      lcd.setCursor(0, 1);
      lcd.print("Press # to close");
      door = false;
      servo1 = false;
      servo2 = true;
      servo3 = false;
      servo4 = false;
      countSrv2++;
      a = 5;
      tone(buzzer, 1000);
      delay (500);
      noTone(buzzer);
    }
    else if (!strcmp(Data, Master3)) // equal to (strcmp(Data, Master) == 0)
    {
      lcd.clear();
      ServoOpen3();
      lcd.print("DOOR 3 OPENED");
      lcd.setCursor(0, 1);
      lcd.print("Press # to close");
      door = false;
      servo1 = false;
      servo2 = false;
      servo3 = true;
      servo4 = false;
      countSrv3++;
      a = 5;
      tone(buzzer, 1000);
      delay (500);
      noTone(buzzer);
    }
    else if (!strcmp(Data, Master4)) // equal to (strcmp(Data, Master) == 0)
    {
      lcd.clear();
      ServoOpen4();
      lcd.print("DOOR 4 OPENED");
      lcd.setCursor(0, 1);
      lcd.print("Press # to close");
      door = false;
      servo1 = false;
      servo2 = false;
      servo3 = false;
      servo4 = true;
      countSrv4++;
      a = 5;
      tone(buzzer, 1000);
      delay (500);
      noTone(buzzer);
    }
    else if (!strcmp(Data, Secret)) // equal to (strcmp(Data, Master) == 0)
    {
      door = false;
      lcd.clear();
      ServoOpen();
      ServoOpen2();
      ServoOpen3();
      ServoOpen4();
      servoall = true;
      lcd.print("ALL DOOR OPENED");
      lcd.setCursor(0, 1);
      lcd.print("Press # to close");
      countSrv1++;
      countSrv2++;
      countSrv3++;
      countSrv4++;
      a = 5;
      //      delay(5000);
      //      lcd.clear();
      //      lcd.setCursor(0, 0);
      //      lcd.print("Bahaya Woi!");
      //      delay(2500);
      //      lcd.clear();
      //      lcd.setCursor(0, 0);
      //      lcd.print("Sebaiknya");
      //      delay(1000);
      //      lcd.setCursor(0, 1);
      //      lcd.print("Jangan gegabah.");
      //      delay(5000);
      //      lcd.clear();
      //      lcd.setCursor(0, 0);
      //      lcd.print("ACCS GRANTED ALL");
      //      lcd.setCursor(0, 1);
      //      lcd.print("press # to close");
      tone(buzzer, 1000);
      delay (500);
      noTone(buzzer);
    }
    else
    {
      lcd.clear();

      lcd.setCursor(1, 0);
      lcd.print("WRONG PASSWORD!");
      lcd.setCursor(1, 1);
      lcd.print("======<>======");
      tone(buzzer, 1000);
      delay(1000);
      noTone(buzzer);
      //      delay(500);
      //      tone(buzzer, 1000);
      //      delay(1000);
      //      noTone(buzzer);
      //      delay(500);
      //      tone(buzzer, 1000);
      //      delay(1000);
      //      noTone(buzzer);
      //      delay(1000);

      delay(1000);
      lcd.clear();
      door = true;
      a = 5;
    }
    clearData();
  }
}

//void processNumberKey(char key) {
//
//  lcd.setCursor(a, 1);
//
//  lcd.print("*");
//
//  a++;
//
//  if (a == 11) {
//
//    a = 5;
//
//  }
//
//  currentPasswordLength++;
//
//  // if (currentPasswordLength == maxPasswordLength) {
//
//  // doorlocked();
//
//  // dooropen();
//
//  // }
//  delay(300);
//  noTone(buzzer);
//
//}
