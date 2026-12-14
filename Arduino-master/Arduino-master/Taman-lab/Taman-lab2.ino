


/*
   NodemcuFlowControl
   Origin source https://how2electronics.com/iot-water-flow-meter-using-esp8266-water-flow-sensor/
   Modified by tangset@gmail.com To use with MQTT protocol
*/

#include <ESP8266WiFi.h>
#include <PubSubClient.h>
//#include <dht.h>

#include <DHT.h>//library sensor yang telah diimportkan
#define DHTPIN D8     //Pin apa yang digunakan
#define DHTTYPE DHT11   // DHT 11
//#define sensor D8
//dht DHT
DHT dht(DHTPIN, DHTTYPE);
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <WiFiUdp.h>
#include <NTPClient.h>
String host = "abeazka.my.id";
int httpPort = 80;
String url = "/telemetri/input_mqtt.php?type=";

// Create a secure client
WiFiClientSecure wifiClientSecure;
//wifiClientSecure.setInsecure();

HTTPClient http;

#include <WiFiClient.h>

WiFiClient wifiClient;

String type;
String telemetri;

const char *ssid = "terlalu43@";     // replace with your wifi ssid and wpa2 key
const char *pass = "7948222004@";
const char* proxyHost = "192.168.43.1";   // Proxy server address
const uint16_t proxyPort = 80;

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
#define LED_Green D6
//int led = 6;

#define sensor1 D5
int sensor1_value;
int sensor1_value2;

WiFiClient espClient;
//WiFiClient espClient2;
PubSubClient client(espClient);
//PubSubClient client2(espClient2);

WiFiUDP udp;
NTPClient timeClient(udp, "pool.ntp.org", 25200, 60000);


void jawabON(){
  timeClient.update();
  String formattedTime = timeClient.getFormattedTime();

  // Publish the time to an MQTT topic
  String message = "Waktu: " + formattedTime + " WIB";
  client.publish(topic, message.c_str());

	  String payload2 = "{ON";  
      payload2 += "}";
      char attributes2[1000];
      payload2.toCharArray( attributes2, 1000 );
      client.publish(topic, attributes2);
      Serial.println( attributes2 );
}

void jawabOFF(){
  timeClient.update();
  String formattedTime = timeClient.getFormattedTime();

  // Publish the time to an MQTT topic
  String message = "Waktu: " + formattedTime + " WIB";
  client.publish(topic, message.c_str());
  
	  String payload2 = "{OFF";  
      payload2 += "}";
      char attributes2[1000];
      payload2.toCharArray( attributes2, 1000 );
      client.publish(topic, attributes2);
      Serial.println( attributes2 );
}

void IPQ(){
// Get the local IP address
  IPAddress localIP = WiFi.localIP();
  
  // Convert IPAddress to String
  String ipString = localIP.toString();
  
  // Convert String to character array (C-string)
  const char* ipCStr = ipString.c_str();
      client.publish(topic, ipCStr);
      Serial.println(ipCStr);
}

void ResHTTP(){
  // Specify the URL
  //http.begin(client1, "http://v6.ipv6-test.com/api/myip.php"); // Replace with your URL
  http.begin(wifiClient, "ip-api.com", 80, "/json");
  //http.begin(wifiClient, "v6.ipv6-test.com", 80, "/api/myip.php");
  delay(5000);
  // Send the request
  int httpCode = http.GET();

  // Check the returning code
  if (httpCode > 0) {
    // HTTP header has been send and Server response header has been handled
    Serial.printf("HTTP Status Code: %d\n", httpCode);

    // Get the response payload
    String payload = http.getString();
    Serial.println("Response:");
    Serial.println(payload);

    DynamicJsonDocument doc(1024);
    deserializeJson(doc, payload); 

    const char* ipAddressq = doc["query"]; // Access the "ip" field
    Serial.print("Public IP Address: ");
    Serial.println(ipAddressq);

    //String ipStringq = ipAddressq.toString();
    
  // Convert String to character array (C-string)
      //const char* ipCStrq = ipStringq.c_str();
      client.publish(topic, ipAddressq);
      //Serial.println(ipCStrq);
  } else {
    Serial.printf("Error on HTTP request: %s\n", http.errorToString(httpCode).c_str());
    Serial.println(http.errorToString(httpCode).c_str());
  }

  // Close connection
  http.end();
  delay(10000);
}

void ResHTTPS(){
  // Specify the URL
  /*
  const char* host = "myexternalip.com";  // Replace with the desired hostname
    IPAddress ipv6;

    if (WiFi.hostByName(host, ipv6, true)) {
        Serial.print("IPv6 address for ");
        Serial.print(host);
        Serial.print(": ");
        Serial.println(ipv6.toString());
    } else {
        Serial.println("DNS lookup failed");
    }
    */
  http.begin(wifiClientSecure, "https://abeazka.my.id/iot/simulationipv6.php"); // Replace with your URL
  delay(5000);
    
  //http.begin(wifiClientSecure, "https://myexternalip.com/raw"); // Replace with your URL
  //http.begin(wifiClient, "192.168.43.198", 80, "/ipv6/index.php");
  //delay(5000);
  //Start Try Proxy
  /*
    if (wifiClient.connect(proxyHost, proxyPort)) {
    Serial.println("Connected to proxy");

    // Send HTTP GET request
    String url = "myexternalip.com/raw"; // Target URL
    String request = String("GET ") + url + " HTTP/1.1\r\n" +
                     "Host: " + url + "\r\n" +
                     "Connection: close\r\n\r\n";

    wifiClient.print(request);
    Serial.println("Request sent:");

    // Wait for response
    while (wifiClient.connected() || wifiClient.available()) {
      if (wifiClient.available()) {
        String line = wifiClient.readStringUntil('\n');
        Serial.println(line);
      }
    }
  } else {
    Serial.println("Failed to connect to proxy");
  }
  */
  //End Try Proxy
  // Send the request
  int httpCode = http.GET();

  // Check the returning code
  if (httpCode > 0) {
    // HTTP header has been send and Server response header has been handled
    Serial.printf("HTTP Status Code: %d\n", httpCode);

    // Get the response payload
    /*
    String payload = http.getString();
    DynamicJsonDocument doc(1024);
    deserializeJson(doc, payload); 

    const char* ipAddressq = doc["IP"]; // Access the "ip" field
    Serial.print("Public IP Address: ");
    Serial.println(ipAddressq);
    client.publish(topic, ipAddressq);
    */
    String payload2 = http.getString();
    Serial.println("Response IPv6:");
    Serial.println(payload2);

    //String ipStringq = ipAddressq.toString();
    
  // Convert String to character array (C-string)
      const char* ipCStrq = payload2.c_str();
      client.publish(topic, ipCStrq);
      Serial.println(ipCStrq);
  } else {
    Serial.printf("Error on HTTP request: %s\n", http.errorToString(httpCode).c_str());
    Serial.println(http.errorToString(httpCode).c_str());
    http.end();
  }

  // Close connection
  http.end();
  delay(10000);
}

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
    if(payloadTemp == "1"){
      Serial.println("on");
      digitalWrite(LED_Green, HIGH);
      //sent notif WA
      type = "mqtt-lab";
      telemetri = url +(String)type + "&value1=" +(String)payloadTemp;
      http.begin(wifiClient, host, httpPort, telemetri);
      int httpCode = http.GET();
      Serial.println(httpCode);
      jawabON();
      IPQ();
      ResHTTP();
      ResHTTPS();
      } 
      else if(payloadTemp == "2"){
      Serial.println("off");
      digitalWrite(LED_Green, LOW);
        //sent notif Wa
      type = "mqtt-lab";
      telemetri = url +(String)type + "&value1=" +(String)payloadTemp;
      http.begin(wifiClient, host, httpPort, telemetri);
      int httpCode = http.GET();
      Serial.println(httpCode);
      jawabOFF();
      IPQ();
      ResHTTP();
      ResHTTPS();
    }
    else{
      Serial.println("Code tidak berjalan.");
    }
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
  Serial.println(WiFi.localIP());
  //connecting to a mqtt broker
  client.setServer(mqtt_broker, 1883);
  client.setCallback(callback);
  //client2.setServer(mqtt_broker, 1883);
  //client2.setCallback(callback2);
  
  pinMode(sensor1, INPUT);
  digitalWrite(sensor1,LOW);
  dht.begin();
  pinMode(LED_Green, OUTPUT);
  wifiClientSecure.setInsecure();
  timeClient.begin();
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
  delay(2000); 
  //DHT.read11(sensor);
  //float hum = DHT.humidity;
  //float temp = DHT.temperature;
  //Pembacaan untuk data kelembaban
  float hum = dht.readHumidity();
  //Pembacaan dalam format celcius (c)
  float temp = dht.readTemperature();
  Serial.print("Kelembapan : ");
  Serial.print(hum);
  Serial.println("%");
  Serial.print("Suhu : ");
  Serial.print(temp);
  Serial.println("°C");
  char h[8];
  char t[8];
  itoa(hum, h, 10);
  itoa(temp, t, 10);

  if (isnan(hum) || isnan(temp)) {
    Serial.println("Pembacaan data dari module sensor gagal!");
    return;
  }

  
  //batas sensor DHT
  
  String payload = "{";
  payload += "\"eventName\":\"Success Sending MQTT Test\"";
  payload += ",";
  payload += "\"status\":\"Fine\"";
  payload += ",";
  payload += "\"Kelembapan\":";
  payload += String(h);
  payload += ",";
  payload += "\"Suhu\":";
  payload += String(t) ;  
  payload += "}";
  
  char attributes[1000];
  payload.toCharArray( attributes, 1000 );
  client.publish(topic, attributes);
  Serial.println( attributes );
  delay(60000);  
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
 
