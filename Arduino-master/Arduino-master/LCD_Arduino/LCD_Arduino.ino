#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27,16,4);  // Kalau gagal ganti 0x3F ke 0x27 for a 16 chars and 2 line display

void setup()
{
  lcd.init();                      // initialize the lcd 
  // Print a message to the LCD.
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Ultraman");
  
  lcd.setCursor(0,1);
  lcd.print("Boboiboy");

  lcd.setCursor(0,2);
  lcd.print("Siva-Siva");

  lcd.setCursor(0,3);
  lcd.print("Mobil Polisi");
}


void loop()
{
}
