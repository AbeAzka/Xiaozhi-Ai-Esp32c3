// Menyalakan LED Menggunakan Arduino UNO
// Menyalakan LED dengan Aktif HIGH
 
void setup()
{
   // menjadikan PIN 4, 5, dan 3 sebagai OUTPUT
   pinMode(5, OUTPUT);
   pinMode(4, OUTPUT);
   pinMode(3, OUTPUT);
}
 
void loop()
{
   // Menyalakan PIN 5 “Warna Hijau” (HIGH = Memberi tegangan pada PIN 5)
   digitalWrite(5, HIGH);
   // Pause selama 10 detik
   delay(10000);
   // Mematikan PIN 5 (LOW = Tidak Memberi tegangan pada PIN 5)
   digitalWrite(5, LOW);
 
   // Menyalakan PIN 4 “Warna Orange” (HIGH = Memberi tegangan pada PIN 4)
   digitalWrite(4, HIGH);
   // Pause selama 2 detik
   delay(2000);
   // Mematikan PIN 4 (LOW = Tidak Memberi tegangan pada PIN 4)
   digitalWrite(4, LOW);
 
   // Menyalakan PIN 3 “Warna Merah” (HIGH = Memberi tegangan pada PIN 3)
   digitalWrite(3, HIGH);
   // Pause selama 10 detik
   delay(10000);
   // Mematikan PIN 3 (LOW = Tidak Memberi tegangan pada PIN 3)
   digitalWrite(3, LOW);
}
