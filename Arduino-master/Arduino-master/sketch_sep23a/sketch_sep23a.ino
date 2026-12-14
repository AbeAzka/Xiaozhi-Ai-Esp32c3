#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  // put your setup code here, to run once:
lcd.backlight();
lcd.begin();
}

void loop() {
  // put your main code here, to run repeatedly:
int i;
lcd.setCursor(0,0);
lcd.print("PO Azka Ekspress");
 for (int i = 0; i <= 16; i++) {
  lcd.scrollDisplayLeft();
  delay(350);
 }
}
