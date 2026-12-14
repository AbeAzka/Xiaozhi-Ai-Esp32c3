#include <ESP8266WiFi.h>            // For ESP32, use <ESP8266WiFi.h> if using ESP8266
#include <ESP8266HTTPClient.h>      // For HTTP requests
#include <DHT.h>             // DHT sensor library
#include <PubSubClient.h>
#include <WiFiClient.h>
#define DHTPIN D7             // DHT sensor pin
#define DHTTYPE DHT22        // DHT 22 (AM2302)

// Wi-Fi credentials
const char* ssid = "axa";
const char* password = "7948222004@";

// Server endpoint
const char* serverUrl = "https://abeazka.my.id/json/fire.php";
String host = "abeazka.my.id";
int httpPort = 80;
String url = "/json/fire.php";

WiFiClient wifiClient;
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  Serial.println("Connecting to Wi-Fi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nConnected to Wi-Fi");
  dht.begin();
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();
  Serial.print(F("Humidity : "));
  Serial.println(humidity);
  Serial.print(F("Temperature : "));
  Serial.println(temperature);
  char h[8];
  char t[8];
  itoa(humidity, h, 10);
  itoa(temperature, t, 10);

  
    if (isnan(temperature) || isnan(humidity)) {
      Serial.println("Failed to read from DHT sensor!");
      return;
    }

    // Create JSON payload
    String jsonPayload = "{\"temperature\":" + String(t) +
                         ",\"humidity\":" + String(h) + "}";
                         
    Serial.println(jsonPayload);

    // Send data to server via POST
    HTTPClient http;
    http.begin(wifiClient, host, httpPort, url);  // Specify the URL
    http.addHeader("Content-Type", "application/json");
    http.addHeader("Authorization", "2qWAsmLCSY");

    int httpResponseCode = http.POST(jsonPayload);

    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println("POST Response: " + response);
    } else {
      Serial.println("Error in POST: " + String(httpResponseCode));
    }

    http.end();  // Free resources

    delay(300000);  // Send data every 5 minutes
  } else {
    Serial.println("Wi-Fi disconnected! Reconnecting...");
    WiFi.begin(ssid, password);
  }
}