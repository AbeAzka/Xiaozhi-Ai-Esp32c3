/*
   ESP8266 MQTT LED Control
   Optimized by ChatGPT (Tanpa NTP, PIR, dan DHT)
*/

#include <ESP8266WiFi.h>
#include <PubSubClient.h>

// WiFi Credentials
const char *ssid = "terlalu43@";
const char *pass = "7948222004@";

// MQTT Broker
const char *mqtt_broker = "103.127.99.151";
const char *topic2 = "sending_order2";
const int mqtt_port = 1883;

// Pin Definitions
#define LED_Green D6

// WiFi & MQTT Client
WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
    Serial.begin(115200);

    // WiFi Connection
    WiFi.begin(ssid, pass);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.println("Connecting to WiFi...");
    }
    Serial.println("Connected to WiFi: " + WiFi.localIP().toString());

    // MQTT Setup
    client.setServer(mqtt_broker, mqtt_port);
    client.setCallback(callback);

    // LED Setup
    pinMode(LED_Green, OUTPUT);
}

void reconnect() {
    while (!client.connected()) {
        String client_id = "ESP8266-" + String(WiFi.macAddress());
        Serial.println("Connecting to MQTT...");
        if (client.connect(client_id.c_str())) {
            Serial.println("Connected to MQTT");
            client.subscribe(topic2);
        } else {
            Serial.print("MQTT Connection Failed. State: ");
            Serial.println(client.state());
            delay(2000);
        }
    }
}

void callback(char* topic, byte* payload, unsigned int length) {
    String message;
    for (int i = 0; i < length; i++) {
        message += (char)payload[i];
    }
    
    Serial.println("Received message: " + message);
    
    if (String(topic) == topic2) {
        if (message == "1") {
            Serial.println("Turning ON LED");
            digitalWrite(LED_Green, HIGH);
        } else if (message == "2") {
            Serial.println("Turning OFF LED");
            digitalWrite(LED_Green, LOW);
        }
    }
}

void loop() {
    if (!client.connected()) {
        reconnect();
    }
    client.loop();
}
