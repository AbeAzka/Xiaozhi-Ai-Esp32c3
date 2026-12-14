/*
   NodemcuFlowControl
   Origin source https://how2electronics.com/iot-water-flow-meter-using-esp8266-water-flow-sensor/
   Modified by tangset@gmail.com To use with MQTT protocol
*/

#include <ESP8266WiFi.h>

#include <Wire.h>
#include "EmonLib.h"
#include <ESP8266HTTPClient.h>

String host = "abeazka.my.id";
int httpPort = 80;
String url = "/telemetri/input.php?type=";
String url_uti = "/telemetri/input_uti.php?type=";

HTTPClient http;

#include <WiFiClient.h>

WiFiClient wifiClient;

const char *ssid = "terlalu43@";     // replace with your wifi ssid and wpa2 key
const char *pass = "7948222004@";


//#define LED_BUILTIN D13
//#define LED_BUILTIN2 D10
//#define RELAY D3
#define SENSOR  D4
#define SENSOR3 D5

long currentMillis = 0;
long previousMillis = 0;
int interval = 1000;
boolean ledState = LOW;
float calibrationFactor = 4.5;
volatile byte pulseCount;
byte pulse1Sec = 0;
float flowRate;
String type;
String telemetri;
unsigned long flowMilliLitres;
unsigned int totalMilliLitres;
float flowLitres;
float totalLitres;

long currentMillis2 = 0;
long previousMillis2 = 0;
int interval2 = 1000;
boolean ledState2 = LOW;
float calibrationFactor2 = 4.5;
volatile byte pulseCount2;
byte pulse1Sec2 = 0;
float flowRate2;
String type2;
String telemetri2;
unsigned long flowMilliLitres2;
unsigned int totalMilliLitres2;
float flowLitres2;
float totalLitres2;

EnergyMonitor emon1;
int tegangan = 222.0;

//#define LED_BUILTIN D13
//#define LED_BUILTIN2 D10
//#define RELAY D3
#define SENSOR2  A0
String type_uti;
String telemetri_uti;
float arus;
int daya;

void IRAM_ATTR pulseCounter()
{
  pulseCount++;
}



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

  //pinMode(LED_BUILTIN, OUTPUT);
  //pinMode(LED_BUILTIN2, OUTPUT);
  //pinMode(RELAY, OUTPUT);
  pinMode(SENSOR, INPUT_PULLUP);
  pinMode(SENSOR3, INPUT_PULLUP);

  pulseCount = 0;
  flowRate = 0.0;
  flowMilliLitres = 0;
  totalMilliLitres = 0;
  previousMillis = 0;

  pulseCount2 = 0;
  flowRate2 = 0.0;
  flowMilliLitres2 = 0;
  totalMilliLitres2 = 0;
  previousMillis2 = 0;

  attachInterrupt(digitalPinToInterrupt(SENSOR), pulseCounter, FALLING);
  attachInterrupt(digitalPinToInterrupt(SENSOR3), pulseCounter, FALLING);
  
  pinMode(SENSOR2, INPUT_PULLUP);

  emon1.current(SENSOR2, 55);
}

void loop()
{
  currentMillis = millis();
  type = "water01";
  if (currentMillis - previousMillis > interval)
  {

    pulse1Sec = pulseCount;
    pulseCount = 0;

    // Because this loop may not complete in exactly 1 second intervals we calculate
    // the number of milliseconds that have passed since the last execution and use
    // that to scale the output. We also apply the calibrationFactor to scale the output
    // based on the number of pulses per second per units of measure (litres/minute in
    // this case) coming from the sensor.
    flowRate = ((1000.0 / (millis() - previousMillis)) * pulse1Sec) / calibrationFactor;
    previousMillis = millis();
    
    // Divide the flow rate in litres/minute by 60 to determine how many litres have
    // passed through the sensor in this 1 second interval, then multiply by 1000 to
    // convert to millilitres.
    flowMilliLitres = (flowRate / 60) * 1000.0;
    //flowLitres = (flowRate / 60)*300000;
    flowLitres = flowRate*10;
    // Add the millilitres passed in this second to the cumulative total
    totalMilliLitres += flowMilliLitres;
    totalLitres += flowLitres;
   
  telemetri = url +(String)type + "&value1=" +(String)flowRate + "&value2=" +(String)totalLitres;
  http.begin(wifiClient, host, httpPort, telemetri);
  int httpCode = http.GET();
  Serial.println(httpCode);
  }
  delay(2000);
  
  currentMillis2 = millis();
  type2 = "water_uti";
  if (currentMillis2 - previousMillis2 > interval2)
  {

    pulse1Sec2 = pulseCount;
    pulseCount = 0;

    // Because this loop may not complete in exactly 1 second intervals we calculate
    // the number of milliseconds that have passed since the last execution and use
    // that to scale the output. We also apply the calibrationFactor to scale the output
    // based on the number of pulses per second per units of measure (litres/minute in
    // this case) coming from the sensor.
    flowRate2 = ((1000.0 / (millis() - previousMillis2)) * pulse1Sec2) / calibrationFactor2;
    previousMillis2 = millis();
    
    // Divide the flow rate in litres/minute by 60 to determine how many litres have
    // passed through the sensor in this 1 second interval, then multiply by 1000 to
    // convert to millilitres.
    flowMilliLitres2 = (flowRate2 / 60) * 1000.0;
    //flowLitres = (flowRate / 60)*300000;
    flowLitres2 = flowRate2*10;
    // Add the millilitres passed in this second to the cumulative total
    totalMilliLitres2 += flowMilliLitres2;
    totalLitres2 += flowLitres2;
   
  telemetri2 = url +(String)type2 + "&value1=" +(String)flowRate2 + "&value2=" +(String)totalLitres2;
  http.begin(wifiClient, host, httpPort, telemetri2);
  int httpCode = http.GET();
  Serial.println(httpCode);
  }
  delay(2000);
  
  float Irms = emon1.calcIrms(1480);
  type_uti = "uti";
  if (Irms > 0)
  {
    float arus = Irms*0.85;
    int daya = tegangan*arus;
    
    
  telemetri_uti = url_uti +(String)type_uti + "&value1=" +(String)arus + "&value2=" +(String)daya;
  http.begin(wifiClient, host, httpPort, telemetri_uti);
  int httpCode_uti = http.GET();
  Serial.println(httpCode_uti);
  Serial.println(arus);
  Serial.println(daya);
  }
  delay(300000);
}
