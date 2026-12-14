/*
   NodemcuFlowControl
   Origin source https://how2electronics.com/iot-water-flow-meter-using-esp8266-water-flow-sensor/
   Modified by tangset@gmail.com To use with MQTT protocol
*/

#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>

const char *ssid = "terlalu43@";     // replace with your wifi ssid and wpa2 key
const char *pass = "7948222004@";

// MQTT Broker
const char *mqtt_broker = "103.127.99.151"; // pub
const char *mqtt_broker2 = "103.127.99.151"; // sub
const char *topic = "sending_telemetri";
const char *topic2 = "sending_order";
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
WiFiClient espClient2;
PubSubClient client(espClient);
PubSubClient client2(espClient2);

void reconnect(){
  while (!client.connected()) {
    String client_id = "esp8266-client-";
    client_id += String(WiFi.macAddress());
    Serial.printf("The client %s connects to the public mqtt broker\n", client_id.c_str());
    if (client.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
      Serial.println("Public pub Azka mqtt broker connected");
    } else {
      Serial.print("failed with state ");
      Serial.print(client.state());
      delay(2000);
    }
  }
  while (!client2.connected()) {
    String client_id = "esp8266-client2-";
    client_id += String(WiFi.macAddress());
    Serial.printf("The client %s connects to the public mqtt broker\n", client_id.c_str());
    if (client2.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
      Serial.println("Public subs Azka mqtt broker connected");
      client2.subscribe(topic2);
      if (client2.subscribe(topic2)) {
                Serial.println("Succesful subscription.");
            } else {
                Serial.println("Subscription failed.");
            }
    } else {
      Serial.print("faiLED_Green with state ");
      Serial.print(client2.state());
      delay(2000);
    }
  }
}

void callback(char* topic2, byte* payload, unsigned int length) {
  Serial.print("Message arrived in topic2: ");
  Serial.println(topic2);
  Serial.print("Message:");
  String payloadTemp2;
  
  for (int i = 0; i < length; i++) {
    Serial.print((char) payload[i]);
    payloadTemp2 += (char)payload[i];
  }
  Serial.println();
  Serial.println("-----------------------");
  Serial.println(payloadTemp2);
  if (String (topic2) == "sending_order") { //String(topic2)
    Serial.print("Changing output to ");
    if(payloadTemp2 == "1"){
      Serial.println("on");
      digitalWrite(LED_Green, HIGH);
    }
    else if(payloadTemp2 == "2"){
      Serial.println("off");
      digitalWrite(LED_Green, LOW);
    }
    else{
      Serial.println("Code tidak berjalan.");
    }
  }
  else{
    Serial.println("Tidak ada pesan yang masuk.");
  }
}

void setup()
{
  // Set software serial baud to 115200;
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

  client2.setServer(mqtt_broker2, 1883);
  client2.setCallback(callback);
  reconnect();
  pinMode(sensor1, INPUT);
  digitalWrite(sensor1,LOW);

  pinMode(LED_Green, OUTPUT);
  
}

void loop()
{
  client.loop();
  client2.loop();
  
  if(digitalRead(sensor1) == HIGH){
  Serial.println("Movement Sensor1");
  sensor1_value=digitalRead(sensor1);
  sensor1_value2=sensor1_value*2;
  Serial.println(sensor1_value2);
  } else {
  Serial.println("No Movement Sensor1");
  sensor1_value=digitalRead(sensor1);
  Serial.println(sensor1_value);
  sensor1_value2=0;
  }
  
  String payload = "{";
  payload += "\"eventName\":\"MovementChanged\"";
  payload += ",";
  payload += "\"status\":\"OK\"";
  payload += ",";
  payload += "\"Movement\":";
  payload += String(sensor1_value2); 
  payload += "}";
  
  char attributes[1000];
  payload.toCharArray( attributes, 1000 );
  client.publish(topic, attributes);

  Serial.println( attributes );
  delay(120000);
  }
 
