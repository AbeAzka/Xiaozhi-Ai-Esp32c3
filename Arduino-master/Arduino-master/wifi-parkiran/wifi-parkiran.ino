/*
   NodemcuFlowControl
   Origin source https://how2electronics.com/iot-water-flow-meter-using-esp8266-water-flow-sensor/
   Modified by tangset@gmail.com To use with MQTT protocol
*/

#include <ESP8266WiFi.h>

#include <Wire.h>

#include <ESP8266HTTPClient.h>

String host = "abeazka.my.id";
int httpPort = 80;
String url = "/telemetri/input3.php?type=";
String urlx1 = "/telemetri/inputx1.php?type=";
String urlr1 = "/telemetri/inputr1.php?type=";
String urldht = "/telemetri/inputdht.php?type=";

HTTPClient http;

#include <WiFiClient.h>

WiFiClient wifiClient;

const char *ssid = "terlalu43@";     // replace with your wifi ssid and wpa2 key
const char *pass = "7948222004@";
//#include <dht.h>
//#define sensordht D3
//dht DHT;
#include <DHT.h> //library DHT22
#define DHTPIN D3 //pin data DHT22 konek ke pin 8 Arduino
#define DHTTYPE DHT22 //jenis sensor DHT22
DHT dht(DHTPIN, DHTTYPE); //setup pin dan jenis DHTT ke library
#define sensor1 D2

int sensor1_value;
String type;
String telemetri;

#define TRIGPINX1 D4          
#define ECHOPINX1 D5

long timerx1;
int jarakx1;
String typex1;
String telemetrix1;

#define TRIGPINR1 D6          
#define ECHOPINR1 D7

long timerr1;
int jarakr1;
String typer1;
String telemetrir1;

String typedht;
String telemetridht;

void setup()
{
  // Set software serial baud to 115200;
  Serial.begin(115200);  
  // connecting to a WiFi network
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(5000);
    Serial.println("Connecting to WiFi..");
  }
  Serial.println("Connected to the WiFi network");
  dht.begin();
  pinMode(sensor1, INPUT);
  digitalWrite(sensor1,LOW);
  //digitalWrite(D8,HIGH);
  //digitalWrite(D9,HIGH);
  pinMode(ECHOPINX1, INPUT);
  pinMode(TRIGPINX1, OUTPUT);
  pinMode(ECHOPINR1, INPUT);
  pinMode(TRIGPINR1, OUTPUT);
  
}

void loop()
{
  type = "xenia";
  if(digitalRead(sensor1) == HIGH){
  Serial.println("Movement Sensor1");
  sensor1_value=digitalRead(sensor1);
  Serial.println(sensor1_value);
  //delay(5000);
  //digitalWrite(sensor1,LOW);
  } else {
  Serial.println("No Movement Sensor1");
  sensor1_value=digitalRead(sensor1);
  Serial.println(sensor1_value);
  sensor1_value=0;
  }
  telemetri = url +(String)type + "&value1=" +(String)sensor1_value;
  http.begin(wifiClient, host, httpPort, telemetri);
  int httpCode = http.GET();
  Serial.println(httpCode); 
  delay(1000);

  typex1 = "movementx1";
  digitalWrite(TRIGPINX1, LOW);                   
  delayMicroseconds(2);
  digitalWrite(TRIGPINX1, HIGH);                  
  delayMicroseconds(10);
  digitalWrite(TRIGPINX1, LOW);                   

  timerx1 = pulseIn(ECHOPINX1, HIGH);
  jarakx1 = timerx1*0.034/2;
  
  telemetrix1 = urlx1 +(String)typex1 + "&value1=" +(String)jarakx1;
  http.begin(wifiClient, host, httpPort, telemetrix1);
  int httpCodex1 = http.GET();
  Serial.println(httpCodex1);
  delay(1000);
  
  typer1 = "movementr1";
  digitalWrite(TRIGPINR1, LOW);                   
  delayMicroseconds(2);
  digitalWrite(TRIGPINR1, HIGH);                  
  delayMicroseconds(10);
  digitalWrite(TRIGPINR1, LOW);                   

  timerr1 = pulseIn(ECHOPINR1, HIGH);
  jarakr1 = timerr1*0.034/2;
  
  telemetrir1 = urlr1 +(String)typer1 + "&value1=" +(String)jarakr1;
  http.begin(wifiClient, host, httpPort, telemetrir1);
  int httpCoder1 = http.GET();
  Serial.println(httpCoder1);
  delay(1000);
  
  typedht = "dht";
  //DHT.read11(sensordht);
  //float hum = DHT.humidity;
  //float temp = DHT.temperature;
  //Serial.print(F("Humidity : "));
  //Serial.println(hum);
  //Serial.print(F("Temperature : "));
  //Serial.println(temp);
  //char h[8];
  //char t[8];
  //itoa(hum, h, 10);
  //itoa(temp, t, 10);
  float hum = dht.readHumidity(); //baca kelembaban
  float temp = dht.readTemperature();//baca suhu
  Serial.print(F("Humidity : "));
  Serial.println(hum);
  Serial.print(F("Temperature : "));
  Serial.println(temp);
  char h[8];
  char t[8];
  itoa(hum, h, 10);
  itoa(temp, t, 10);

  if (isnan(hum) || isnan(temp)) {
    Serial.println("Pembacaan data dari module sensor gagal!");
    return;
  }
  telemetridht = urldht +(String)typedht + "&value1=" +(String)t + "&value2=" +(String)h;
  http.begin(wifiClient, host, httpPort, telemetridht);
  int httpCodedht = http.GET();
  Serial.println(httpCodedht);
  delay(300000);
}
