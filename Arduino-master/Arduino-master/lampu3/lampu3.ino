


/*
   NodemcuFlowControl
   Origin source https://how2electronics.com/iot-water-flow-meter-using-esp8266-water-flow-sensor/
   Modified by tangset@gmail.com To use with MQTT protocol
*/

#include <ESP8266WiFi.h>
#include <PubSubClient.h>
//#include <dht.h>
//#include <dht.h>
//#define sensordht D8
//dht DHT;
//#define sensor D8

#include <DHT.h> //library DHT22
//#define DHTPIN D8 //pin data DHT22 konek ke pin 8 Arduino
//#define DHTTYPE DHT22 //jenis sensor DHT22
//DHT dht(DHTPIN, DHTTYPE); //setup pin dan jenis DHTT ke library

#include <ESP8266HTTPClient.h>
String host = "abeazka.my.id";
int httpPort = 80;
String url = "/telemetri/input_mqtt.php?type=";

HTTPClient http;

#include <WiFiClient.h>

WiFiClient wifiClient;

String type;
String telemetri;

const char *ssid = "terlalu43@";     // replace with your wifi ssid and wpa2 key
const char *pass = "7948222004@";

// MQTT Broker
const char *mqtt_broker = "103.127.99.151"; // pub
const char *topic = "sending_telemetri2";
//const char *topic = "sending_order2";
const char *topic2 = "sending_order2";
const char *mqtt_username = "";
const char *mqtt_password = "";
const int mqtt_port = 1883;

//#define LED_BUILTIN D6
//byte led = D6;
#define LED_Blue D6
#define LED_Yellow D5
#define LED_Red D4
//int led = 6;

//#define sensor1 D5
int sensor1_value;
int sensor1_value2;

WiFiClient espClient;
//WiFiClient espClient2;
PubSubClient client(espClient);
//PubSubClient client2(espClient2);

void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived in topic: ");
  Serial.println(topic);
  Serial.print("Message:");
  String payloadTemp;
  for (int i = 0; i < length; i++) {
    Serial.print((char) payload[i]);
    payloadTemp += (char)payload[i];
  }
  Serial.println();
  Serial.println("-----------------------");
  
  Serial.println(payloadTemp);
  if (String (topic) == "sending_order2") { //String(topic)
    Serial.print("Changing topic output to ");
  //LOGIC IF
    if(payloadTemp == "On-L1"){
       Serial.println("on");
       digitalWrite(LED_Blue, HIGH);
       //sent notif WA
       type = "Lampu 1";
       telemetri = url +(String)type + "&value1=" +(String)payloadTemp;
       http.begin(wifiClient, host, httpPort, telemetri);
       int httpCode = http.GET();
       Serial.println(httpCode);
    }
    else if(payloadTemp == "Off-L1"){
       Serial.println("off");
       digitalWrite(LED_Blue, LOW);
        // //sent notif Wa
       type = "Lampu 1";
       telemetri = url +(String)type + "&value1=" +(String)payloadTemp;
       http.begin(wifiClient, host, httpPort, telemetri);
       int httpCode = http.GET();
       Serial.println(httpCode);
    }
    else if(payloadTemp == "On-L2"){
       Serial.println("on");
       digitalWrite(LED_Yellow, HIGH);
       //sent notif WA
       type = "Lampu 2";
       telemetri = url +(String)type + "&value1=" +(String)payloadTemp;
       http.begin(wifiClient, host, httpPort, telemetri);
       int httpCode = http.GET();
       Serial.println(httpCode);
    }
    else if(payloadTemp == "Off-L2"){
       Serial.println("off");
       digitalWrite(LED_Yellow, LOW);
        // //sent notif Wa
       type = "Lampu 2";
       telemetri = url +(String)type + "&value1=" +(String)payloadTemp;
       http.begin(wifiClient, host, httpPort, telemetri);
       int httpCode = http.GET();
       Serial.println(httpCode);
    }
    else if(payloadTemp == "On-L3"){
       Serial.println("on");
       digitalWrite(LED_Red, HIGH);
       //sent notif WA
       type = "Lampu 3";
       telemetri = url +(String)type + "&value1=" +(String)payloadTemp;
       http.begin(wifiClient, host, httpPort, telemetri);
       int httpCode = http.GET();
       Serial.println(httpCode);
    }
    else if(payloadTemp == "Off-L3"){
       Serial.println("off");
       digitalWrite(LED_Red, LOW);
        // //sent notif Wa
       type = "Lampu 3";
       telemetri = url +(String)type + "&value1=" +(String)payloadTemp;
       http.begin(wifiClient, host, httpPort, telemetri);
       int httpCode = http.GET();
       Serial.println(httpCode);
    }
    else{
       Serial.println("Code tidak berjalan.");
    }
  
  //LOGIC SWITCH
  // switch(payloadTemp){
    // case "On-L1":
      // Serial.println("on");
      // digitalWrite(LED_Blue, HIGH);
      // //sent notif WA
      // type = "Lampu 1";
      // telemetri = url +(String)type + "&value1=" +(String)payloadTemp;
      // http.begin(wifiClient, host, httpPort, telemetri);
      // int httpCode = http.GET();
      // Serial.println(httpCode);
      // break;
    // case "Off-L1":
      // Serial.println("off");
      // digitalWrite(LED_Blue, LOW);
      // //sent notif WA
      // type = "Lampu 1";
      // telemetri = url +(String)type + "&value1=" +(String)payloadTemp;
      // http.begin(wifiClient, host, httpPort, telemetri);
      // int httpCode = http.GET();
      // Serial.println(httpCode);
      // break;
    // case "On-L2":
      // Serial.println("on");
      // digitalWrite(LED_Yellow, HIGH);
      // //sent notif WA
      // type = "Lampu 2";
      // telemetri = url +(String)type + "&value1=" +(String)payloadTemp;
      // http.begin(wifiClient, host, httpPort, telemetri);
      // int httpCode = http.GET();
      // Serial.println(httpCode);
      // break;
    // case "Off-L2":
      // Serial.println("off");
      // digitalWrite(LED_Yellow, LOW);
      // //sent notif WA
      // type = "Lampu 2";
      // telemetri = url +(String)type + "&value1=" +(String)payloadTemp;
      // http.begin(wifiClient, host, httpPort, telemetri);
      // int httpCode = http.GET();
      // Serial.println(httpCode);
      // break;
    // case "On-L3":
      // Serial.println("on");
      // digitalWrite(LED_Red, HIGH);
      // //sent notif WA
      // type = "Lampu 3";
      // telemetri = url +(String)type + "&value1=" +(String)payloadTemp;
      // http.begin(wifiClient, host, httpPort, telemetri);
      // int httpCode = http.GET();
      // Serial.println(httpCode);
      // break;
    // case "Off-L3":
      // Serial.println("off");
      // digitalWrite(LED_Red, LOW);
      // //sent notif WA
      // type = "Lampu 3";
      // telemetri = url +(String)type + "&value1=" +(String)payloadTemp;
      // http.begin(wifiClient, host, httpPort, telemetri);
      // int httpCode = http.GET();
      // Serial.println(httpCode);
      // break;
    // default:
      // Serial.println("Code tidak berjalan.");
      // break;
    
  //} 
  }
  else{
    Serial.println("Tidak ada pesan yang masuk.");
  }
}

//void callback2(char* topic2, byte* payload, unsigned int length) {
  //Serial.print("Message arrived in topic2: ");
  //Serial.println(topic2);
  //Serial.print("Message:");
  //String payloadTemp2;
  //for (int i = 0; i < length; i++) {
    //Serial.print((char) payload[i]);
    //payloadTemp2 += (char)payload[i];
  //}
  //Serial.println();
  //Serial.println("-----------------------");
  
  //Serial.println(payloadTemp2);
  //if (String (topic2) == "sending_order2") { //String(topic)
    //Serial.print("Changing topic2 output to ");
    //if(payloadTemp2 == "1"){
     // Serial.println("on");
     // digitalWrite(LED_Green, HIGH);
    //sent notif WA
    //type = "mqtt-lab";
    //telemetri = url +(String)type + "&value1=" +(String)payloadTemp2;
    //http.begin(wifiClient, host, httpPort, telemetri);
    //int httpCode = http.GET();
    //Serial.println(httpCode);
    //}
    //else if(payloadTemp2 == "2"){
    //  Serial.println("off");
     // digitalWrite(LED_Green, LOW);
    //sent notif Wa
    //type = "mqtt-lab";
    //telemetri = url +(String)type + "&value1=" +(String)payloadTemp2;
    //http.begin(wifiClient, host, httpPort, telemetri);
    //int httpCode = http.GET();
    //Serial.println(httpCode);
    //}
    //else{
     // Serial.println("Code tidak berjalan.");
    //}
  //}
  //else{
   // Serial.println("Tidak ada pesan yang masuk.");
  //}
//}

void reconnect(){
  while (!client.connected()) {
    String client_id = "esp8266-client-";
    client_id += String(WiFi.macAddress());
    Serial.printf("The client %s connects to the public mqtt broker\n", client_id.c_str());
    if (client.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
      //client.subscribe(topic2);
      client.subscribe(topic2);
      Serial.println("Public pub Azka mqtt broker connected");
      
    } else {
      Serial.print("failed with state ");
      Serial.print(client.state());
      delay(2000);
    }
  }
  //while (!client2.connected()) {
    //String client_id = "esp8266-client-2";
    //client_id += String(WiFi.macAddress());
    //Serial.printf("The client %s connects to the public mqtt broker\n", client_id.c_str());
    //if (client2.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
      //client2.subscribe(topic2);
      //Serial.println("Public sub Azka mqtt broker connected");
      //delay(2000);
    //} else {
      //Serial.print("failed with state ");
      //Serial.print(client2.state());
      //delay(2000);
    //}
  //}
}

void setup()
{
  // Set software serial baud to 115200;
  //Serial.begin(115200);  
  Serial.begin(115200);  
  // connecting to a WiFi network
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("Connecting to WiFi..");
  }
  Serial.println("Connected to the WiFi network");
  //connecting to a mqtt broker
  client.setServer(mqtt_broker, 1883);
  client.setCallback(callback);
  //client2.setServer(mqtt_broker, 1883);
  //client2.setCallback(callback2);
  //dht.begin();
  //pinMode(sensor1, INPUT);
  //digitalWrite(sensor1,LOW);
  pinMode(LED_Blue, OUTPUT);
  pinMode(LED_Yellow, OUTPUT);
  pinMode(LED_Red, OUTPUT);
  
}
void published()
{
  //sensor PIR
  //if(digitalRead(sensor1) == HIGH){
  //Serial.println("Movement Sensor1");
  //sensor1_value=digitalRead(sensor1);
  //sensor1_value2=sensor1_value*2;
  //Serial.println(sensor1_value2);
  //} else {
  //Serial.println("No Movement Sensor1");
  //sensor1_value=digitalRead(sensor1);
  //Serial.println(sensor1_value);
  //sensor1_value2=0;
  //}
 
  //batas sensor PIR
  
  //sensor DHT
 //DHT.read11(sensordht);
  //float hum = DHT.humidity;
  //float temp = DHT.temperature;
  // float hum = dht.readHumidity(); //baca kelembaban
  // float temp = dht.readTemperature();//baca suhu
  // Serial.print(F("Humidity : "));
  // Serial.println(hum);
  // Serial.print(F("Temperature : "));
  // Serial.println(temp);
  // char h[8];
  // char t[8];
  // itoa(hum, h, 10);
  // itoa(temp, t, 10);

  // if (isnan(hum) || isnan(temp)) {
    // Serial.println("Pembacaan data dari module sensor gagal!");
    // return;
  // }

  
  //batas sensor DHT
  
  String payload = "{";
  payload += "\"eventName\":\"Success Sending MQTT Test\"";
  payload += ",";
  payload += "\"status\":\"Fine\"";
  payload += ",";
  payload += "\"Kelembapan\":";
  // payload += String(h);
  payload += ",";   
  payload += "\"Suhu\":";
  // payload += String(t) ;  
  payload += "}";
  
  char attributes[1000];
  payload.toCharArray( attributes, 1000 );
  client.publish(topic, attributes);
  Serial.println( attributes );
  delay(1000);  
}
void loop()
{
  if (!client.connected()){
    reconnect();
  }
  //if (!client2.connected()){
  //  reconnect();
  //}
  client.loop();
  //client2.loop();
  
  published();
  delay(1000);
  }
 
