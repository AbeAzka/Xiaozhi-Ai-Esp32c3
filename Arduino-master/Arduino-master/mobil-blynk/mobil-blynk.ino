/*Nodemcu ESP8266 WIFI control car.
 * This code created by sritu hobby team.
 * https://www.srituhobby.com
 */
 #define BLYNK_PRINT Serial 
#define BLYNK_TEMPLATE_ID "TMPLTPHMnGBC"
#define BLYNK_TEMPLATE_NAME "Quickstart Template"
#define BLYNK_AUTH_TOKEN "E9EwCsXT3c7Agfw7BvNXrG--O7zVN1IS"
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
//#define BLYNK_AUTH_TOKEN "-05PNDa_QNWNI1C5k7KARYjTi4_MXsoY"

//Motor PINs
#define AIN1 16 //Depan KIRI
#define AIN2 17 //Belakang
#define BIN1 4  //Depan
#define BIN2 2  //Belakang
//#define ENB D5

bool forward = 0;
bool backward = 0;
bool left = 0;
bool right = 0;
//int Speed;
//char auth[] = "-05PNDa_QNWNI1C5k7KARYjTi4_MXsoY"; //Enter your Blynk application auth token
char ssid[] = "axa"; //Enter your WIFI name
char pass[] = "7948222004@"; //Enter your WIFI passowrd


void setup() {
  Serial.begin(9600);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  //pinMode(ENB, OUTPUT);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

BLYNK_WRITE(V4) {
  forward = param.asInt();
}

BLYNK_WRITE(V5) {
  backward = param.asInt();
}

BLYNK_WRITE(V6) {
  left = param.asInt();
}

BLYNK_WRITE(V7) {
  right = param.asInt();
}

// BLYNK_WRITE(V4) {
  // Speed = param.asInt();
// }


void smartcar() {
  if (forward == 1) {
    carforward();
    Serial.println("carforward");
  } else if (backward == 1) {
    carbackward();
    Serial.println("carbackward");
  } else if (left == 1) {
    carturnleft();
    Serial.println("carfleft");
  } else if (right == 1) {
    carturnright();
    Serial.println("carright");
  } else if (forward == 0 && backward == 0 && left == 0 && right == 0) {
    carStop();
    Serial.println("carstop");
  }
}
void loop() {
  Blynk.run();
  smartcar();
}

void carforward() {
  // analogWrite(ENA, Speed);
  // analogWrite(ENB, Speed);
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
}
void carbackward() {
  // analogWrite(ENA, Speed);
  // analogWrite(ENB, Speed);
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
}
void carturnleft() {
  // analogWrite(ENA, Speed);
  // analogWrite(ENB, Speed);
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
}
void carturnright() {
  // analogWrite(ENA, Speed);
  // analogWrite(ENB, Speed);
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
}
void carStop() {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, LOW);
}
