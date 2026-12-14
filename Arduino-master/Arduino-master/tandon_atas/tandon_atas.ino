/*
   NodemcuFlowControl
   Origin source https://how2electronics.com/iot-water-flow-meter-using-esp8266-water-flow-sensor/
   Modified by tangset@gmail.com To use with MQTT protocol
*/

#include <ESP8266WiFi.h>

#include <Wire.h>
#include <NewPing.h>
#include <ESP8266HTTPClient.h>

String host = "abeazka.my.id";
int httpPort = 80;
String url = "/telemetri/input4.php?type=";
String url_rain = "/telemetri/input_rain.php?type=";

HTTPClient http;

#include <WiFiClient.h>

WiFiClient wifiClient;

const char *ssid = "axa";     // replace with your wifi ssid and wpa2 key
const char *pass = "7948222004@";


//#define TRIGPIN D4          
//#define ECHOPIN D5
#define trigPin D4
#define echoPin D5
#define MAX_DISTANCE 450
NewPing sonar = NewPing(trigPin, echoPin, MAX_DISTANCE);
//long timer;
int jarak;
String type;
String telemetri;

int sensorRead = 0;
String type_rain;
String telemetri_rain;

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

   //pinMode(ECHOPIN, INPUT);
  //pinMode(TRIGPIN, OUTPUT);
  pinMode(A0,  INPUT);
}

void loop()
{
  type = "tandon";
  //digitalWrite(TRIGPIN, LOW);                   
  //delayMicroseconds(2);
  //digitalWrite(TRIGPIN, HIGH);                  
  //delayMicroseconds(10);
  //digitalWrite(TRIGPIN, LOW);                   

  //timer = pulseIn(ECHOPIN, HIGH);
  //jarak = timer*0.034/2;
  delay(50); 
  Serial.print("Jarak Pembacaan = ");
  jarak = sonar.ping_cm();
  //Serial.print(sonar.ping_cm());  //nilai jarak yang terbaca
  Serial.print(jarak);  //nilai jarak yang terbaca
  Serial.println(" cm");
  
  telemetri = url +(String)type + "&value1=" +(String)jarak;
  http.begin(wifiClient, host, httpPort, telemetri);
  int httpCode = http.GET();
  Serial.println(httpCode);
  delay(2000);
 
  type_rain = "rain";
  int sensorRead= analogRead(A0);
  Serial.println(sensorRead);
  
  telemetri_rain = url_rain +(String)type_rain + "&value1=" +(String)sensorRead;
  http.begin(wifiClient, host, httpPort, telemetri_rain);
  int httpCode_rain = http.GET();
  Serial.println(httpCode_rain);
  delay(300000);   
  }
