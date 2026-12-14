/**
*    Program Keypad dan Servo
*    Oleh
*    Bayu Dwi Rizkyadha Putra
*
*
*    Program ini, akan mengecek inputan dari keypad. 
*    Apabila user menekan tombol keypad 1, maka program akan mengirimkan perintah kepada motor servo,
*    Untuk menggerakan motor servo sebanyak 180derajat.
*    Sedangkan apabila user menekan tombol keypad 2, maka program akan mengirimkan perintah kepada motor servo,
*    Untuk menggerakan motor servo sebanyak 90derajat.
*
*   MOHON SERTAKAN SUMBER / KONTAK PENULIS (bayudwirp.in / me@bayudwirp.in) DI SOURCECODE ANDA
*/

#include <Keypad.h>    //Menyertakan Library Keypad.h
#include <Servo.h>     //Menyertakan Library Servo
 
//Membuat Object untuk servo, yang diberi nama myservo
Servo myservo;       

/* Mendeklarasikan beberapa variabel yang dibutuhkan */
//Deklarasi Variabel untuk Servo
int pos = 0;          //Menentukan nilai awal sudut servo.

//Deklarasi Variabel untuk keypad. Dimana keypad yang akan dipakai merupakan keypad 4x4
const byte numRows= 4;
const byte numCols= 4;

//Array dibawah ini, berguna untuk mendeteksi inputan dari keypad.
//Lalu inputan keypad, akan diterjemahkan menjadi karakter.
char keymap[numRows][numCols]= 
{
  {'1', '2', '3', 'A'}, 
  {'4', '5', '6', 'B'}, 
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

//Deklarasi Variabel untuk penggunaan pin keypad di arduino (Percobaan Menggunakan Arduino Mega 2560)
byte rowPins[numRows] = {39,41,43,45};  // Pin yang digunakan untuk mendeteksi inputan dari bagian baris
byte colPins[numCols]= {47,49,51,53};   // Pin yang digunakan untuk mendeteksi inputan dari bagian kolom

Keypad myKeypad= Keypad(makeKeymap(keymap), rowPins, colPins, numRows, numCols);

void setup()
{
  Serial.begin(9600);    // Gunakan Baudrate sebesar 9600bps
  myservo.attach(10);     // Definisikan pin sinyal servo, pada Arduino Pin 8

}

void loop()
{
  char keypressed = myKeypad.getKey();                //Program akan mendeteksi inputan dari keypad, lalu disimpan dalam variabel keypressed
  if (keypressed != NO_KEY)                           //Mengecek inputan keypad yang ditekan oleh user 
  {
    if(keypressed == '1')    //Apabila user menekan tombol 1 pada keypad
    {
      for(pos = 0; pos <= 180; pos += 1) // Arduino akan memerintahkan servo untuk bergerak dari posisi 0derajat ke 180derajat
      {                                  // Pergerakan dilakukan sebanyak 1 derajat
        myservo.write(pos);              // Memerintahkan servo untuk bergerak sesuai dengan looping nilai pos
        delay(5);                        // Beri delay waktu, dari setiap 1 derajat pergerakan selama 5ms
      }
      for(pos = 180; pos>=0; pos-=1)     // Arduino akan memerintahkan servo untuk bergerak dari posisi 180derajat ke 0derajat
      {                                  // Pergerakan dilakukan sebanyak 1 derajat
        myservo.write(pos);              // Memerintahkan servo untuk bergerak sesuai dengan looping nilai pos
        delay(5);                        // Beri delay waktu, dari setiap 1 derajat pergerakan selama 5ms
      } 
      //Apabila selesai menggerakan motor servo, maka cetak ini pada serial terminal
      Serial.print("Anda menekan Tombol 1\n");
      Serial.print("Servo Berputar 180 Derajat\n");
    }
    else if(keypressed == '2')   //Apabila user menekan tombol 2 pada keypad
    {
      for(pos = 0; pos <= 90; pos += 1)  // Arduino akan memerintahkan servo untuk bergerak dari posisi 0derajat ke 90derajat
      {                                  // Pergerakan dilakukan sebanyak 1 derajat
        myservo.write(pos);              // Memerintahkan servo untuk bergerak sesuai dengan looping nilai pos
        delay(5);                        // Beri delay waktu, dari setiap 1 derajat pergerakan selama 5ms
      }
      for(pos = 90; pos>=0; pos-=1)      // Arduino akan memerintahkan servo untuk bergerak dari posisi 90derajat ke 0derajat
      {                                  // Pergerakan dilakukan sebanyak 1 derajat
        myservo.write(pos);              // Memerintahkan servo untuk bergerak sesuai dengan looping nilai pos
        delay(5);                        // Beri delay waktu, dari setiap 1 derajat pergerakan selama 5ms
      } 
      //Apabila selesai menggerakan motor servo, maka cetak ini pada serial terminal
      Serial.print("Anda menekan Tombol 2\n");
      Serial.print("Servo Berputar 90 Derajat\n");
    }  
  }
}
