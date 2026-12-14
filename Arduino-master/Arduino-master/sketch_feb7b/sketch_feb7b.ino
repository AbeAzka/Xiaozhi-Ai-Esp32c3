const int micPin = A0;   // Pin sensor mikrofon (analog)
//const int ledPin = 13;   // Pin LED (bisa diganti sesuai kebutuhan)
const int threshold = 500;  // Ambang batas suara

void setup() {
  //  pinMode(ledPin, OUTPUT);
    Serial.begin(9600);  // Untuk debugging
}

void loop() {
    int soundValue = analogRead(micPin); // Membaca data dari mikrofon
    Serial.println(soundValue); // Tampilkan nilai di Serial Monitor

    if (soundValue > threshold) {
        //digitalWrite(ledPin, HIGH);  // Nyalakan LED jika suara terlalu keras
        Serial.println("Suara ada");
    } else {
      Serial.println("Suara tak ada");
        //digitalWrite(ledPin, LOW);   // Matikan LED jika suara rendah
    }

    delay(100); // Beri jeda agar pembacaan stabil
}
