/*
  ==========================================
  Program: IoT Arduino System [PROTOTYPE]
  Author : Abe Azka
  Copyright (c) 2025 Abe. All rights reserved.
  Description: Sistem kontrol perangkat menggunakan Arduino.
  ==========================================
*/
#include <ESP8266HTTPClient.h>
#include <ESP8266mDNS.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DNSServer.h>
#include <PubSubClient.h>
#include <WiFiClient.h>
#include "HTML.h"
#include <ArduinoJson.h>

// 📌 Konfigurasi WiFi Default untuk AP Mode
const char* defaultSSID = "Wemos_Setup";
const char* defaultPassword = "";
const char* device_id = "arduino_1";
const char* serverNameupdate = "http://ahi.abeazka.my.id/api/arduino/update_devices.php";  // Ganti dengan IP/server API kamu
const char* serverName = "http://ahi.abeazka.my.id/api/arduino/add_device.php";


bool switch1State = false;
bool switch2State = false;

unsigned long lastStatusSent = 0;
unsigned long lastIPQTime = 0;                    // Menyimpan waktu terakhir IPQ() dikirim
const unsigned long intervalIPQ = 1 * 60 * 1000;  // 5 menit dalam milidetik (300.000 ms)

unsigned long lastIPQTime2 = 0;            // Menyimpan waktu terakhir IPQ() dikirim
const unsigned long intervalIPQ2 = 25000;  // 5 menit dalam milidetik (300.000 ms)

unsigned long lastSendTime = 0;
const unsigned long sendInterval = 300000;  // 5000 ms = 5 detik


String ssidNew = "", passNew;
ESP8266WebServer server(80);
DNSServer dnsServer;

// 📌 MQTT Konfigurasi
const char* mqtt_broker = "103.127.99.151";
String topic = "sending_telemetri_" + String(ESP.getChipId());
String topic2 = "sending_order_" + String(ESP.getChipId());
String ts = String(ESP.getChipId()) + "/switch1/set";
String ts2 = String(ESP.getChipId()) + "/switch2/set";
String tc = String(ESP.getChipId()) + "/switch1/status";
String tc2 = String(ESP.getChipId()) + "/switch2/status";
const int mqtt_port = 1883;

//📌 Konfigurasi Server
String host = "ahi.abeazka.my.id";
int httpPort = 80;
String url = "/api/arduino/set_status.php?device_id=";
HTTPClient http;


String host2 = "abeazka.my.id";
int httpPort2 = 80;
String url2 = "/arduino_keypad/insert_arduino.php?switch=";
HTTPClient http2;
//const char* serverName = "https://abeazka.my.id/arduino_keypad/insert_arduino.php";

// 📌 Pin LED
#define LED_Green D6
#define LED_Yellow D5

bool apModeActive = false;  // Status apakah sedang dalam mode AP
unsigned long lastBlinkTime = 0;
bool ledState = false;

WiFiClient wifiClient;
WiFiClient espClient;
PubSubClient client(espClient);

void startAPMode() {
  Serial.println("\n🚀 Mengaktifkan Mode AP...");
  WiFi.disconnect();
  WiFi.mode(WIFI_AP);

  bool result = WiFi.softAP(defaultSSID, defaultPassword);
  if (result) {
    Serial.println("✅ Mode AP Aktif!");
    Serial.print("Buka browser dan akses: http://");
    Serial.println(WiFi.softAPIP());

    Serial.print("Nama wifi: ");
    Serial.println(defaultSSID);

    dnsServer.start(53, "*", WiFi.softAPIP());  // Redirect semua domain ke Wemos
    apModeActive = true;
    IPQ();
  } else {
    Serial.println("❌ Gagal mengaktifkan Mode AP!");
  }
}

// 📌 Halaman utama
void handleRoot() {
  Serial.println("🌐 Mengakses halaman utama...");
  server.send(200, "text/html", index_html);
}

// 📌 Form WiFi Setup
void handleForm() {
  ssidNew = server.arg("ssidNew");
  passNew = server.arg("passNew");

  Serial.println("\n📡 SSID Baru: " + ssidNew);
  Serial.println("🔑 Password Baru: " + passNew);

  server.send(200, "text/html", "WiFi disimpan. Restart ESP...");
  delay(2000);

  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssidNew.c_str(), passNew.c_str());

  Serial.println("🔄 Menghubungkan ke WiFi baru...");
  unsigned long startAttemptTime = millis();

  while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ Terhubung Ke Jaringan!");
    Serial.print("🌍 IP Address: ");
    Serial.println(WiFi.localIP());  // Menampilkan IP terbaru
    setupMQTT();
    IPQ();
    // String ipAddress = WiFi.localIP().toString();
    // sendIpToServer(ipAddress);
  } else {
    Serial.println("\n❌ Gagal terhubung! Kembali ke Mode AP.");
    startAPMode();
  }
}

// 📌 Reset WiFi
void handleResetWiFi() {
  Serial.println("⚠️ Reset WiFi sedang diproses...");
  WiFi.disconnect();
  WiFi.persistent(false);
  WiFi.mode(WIFI_OFF);
  server.send(200, "text/plain", "WiFi telah direset! Restart ESP...");
  delay(2000);
  ESP.restart();
}

void handleWiFiList() {
  int n = WiFi.scanNetworks();  // Scan jaringan WiFi
  String json = "[";
  for (int i = 0; i < n; ++i) {
    if (i) json += ",";
    json += "\"" + WiFi.SSID(i) + "\"";
  }
  json += "]";

  server.send(200, "application/json", json);
}

void handleWiFiSetup() {
  if (server.hasArg("plain") == false) {
    server.send(400, "application/json", "{\"status\":\"error\", \"message\":\"No Data Received\"}");
    return;
  }

  String json = server.arg("plain");
  DynamicJsonDocument doc(256);
  deserializeJson(doc, json);

  ssidNew = doc["ssid"].as<String>();
  passNew = doc["password"].as<String>();

  Serial.println("\n📡 SSID Baru: " + ssidNew);
  Serial.println("🔑 Password Baru: " + passNew);

  server.send(200, "application/json", "{\"status\":\"success\", \"message\":\"WiFi disimpan. Restart ESP...\"}");

  delay(2000);
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssidNew.c_str(), passNew.c_str());

  Serial.println("🔄 Menghubungkan ke WiFi baru...");
  unsigned long startAttemptTime = millis();

  while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ Terhubung Ke Jaringan!");
    Serial.print("🌍 IP Address: ");
    Serial.println(WiFi.localIP());  // Menampilkan IP terbaru
    setupMQTT();
  } else {
    Serial.println("\n❌ Gagal terhubung! Kembali ke Mode AP.");
    startAPMode();
  }
}

void handleControl() {
  String ledState = server.arg("led");  // Ambil parameter dari request

  if (ledState == "1") {
    digitalWrite(LED_Green, HIGH);  // Nyalakan LED
    Serial.println("💡 LED ON");
  } else if (ledState == "0") {
    digitalWrite(LED_Green, LOW);  // Matikan LED
    Serial.println("🔴 LED OFF");
  }

  server.send(200, "text/plain", "OK");
}

void handleStatus() {
  server.send(200, "text/plain", "OK");
}

// 📌 MQTT Setup
void setupMQTT() {
  Serial.println("🔄 Menghubungkan ke MQTT...");
  client.setServer(mqtt_broker, mqtt_port);
  client.setCallback(callback);
  IPQ();
  reconnectMQTT();
}

// 📌 MQTT Reconnect
void reconnectMQTT() {
  while (!client.connected()) {
    String client_id = "ESP8266-" + String(WiFi.macAddress());
    Serial.println("Connecting to MQTT...");
    if (client.connect(client_id.c_str())) {
      Serial.println("✅ MQTT Terhubung!");
      client.subscribe(topic2.c_str());
      client.subscribe((String(ESP.getChipId()) + "/switch1/set").c_str());
      client.subscribe((String(ESP.getChipId()) + "/switch2/set").c_str());
      // // Kirim status awal
      // client.publish(ESP.getChipId()+"/switch1/status", switch1State ? "on" : "off");
      // client.publish(ESP.getChipId()+"/switch2/status", switch2State ? "on2" : "off2");
      // client.publish(tc.c_str(), switch1State ? "on" : "off");
      // client.publish(tc2.c_str(), switch2State ? "on2" : "off2");
      IPQ();
    } else {
      Serial.print("❌ MQTT Gagal. State: ");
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

  Serial.println("📩 Pesan diterima: " + message);
  Serial.println("📨 Topik: " + String(topic));

  // Coba parse JSON
  StaticJsonDocument<200> doc;
  DeserializationError error = deserializeJson(doc, message);

  String topicStr = String(topic);
  String chipIdStr = String(ESP.getChipId());
  String switch1Topic = chipIdStr + "/switch1/set";
  String switch2Topic = chipIdStr + "/switch2/set";
  String controlTopic = topic2.c_str();  // asumsi topic2 = control topic

  // Jika JSON valid
  if (!error) {
    String received_id = doc["device_id"] | "";
    String command = doc["command"] | "";
    // Perintah kontrol umum (refresh, delete)
    if (topicStr == controlTopic || received_id == chipIdStr) {
      if (command == "delete") {
        Serial.println("🗑️ Deleting data...");
        handleResetWiFi();
      } else if (command == "refresh") {
        Serial.println("🔄 Refresh data...");
        IPQ();
      }
    }
  } else {
    Serial.println("❌ JSON Parsing Failed & unknown raw command.");
  }


  if (topicStr == String(ESP.getChipId()) + "/switch1/set") {
    digitalWrite(LED_Green, message == "ON" ? HIGH : LOW);
    client.publish((String(ESP.getChipId()) + "/switch1/status").c_str(), message.c_str(), true);

    String device_idd = String(ESP.getChipId());
    String status1 = message;  // atau payloadTemp, pastikan isinya sesuai
    String urlr = url + device_idd + "&status1=" + status1;
    http.begin(wifiClient, host, httpPort, urlr);
    int httpCode = http.GET();
    Serial.println(httpCode);

    kirimStatus("Switch1", status1);
  }

  if (topicStr == String(ESP.getChipId()) + "/switch2/set") {
    digitalWrite(LED_Yellow, message == "ON" ? HIGH : LOW);
    client.publish((String(ESP.getChipId()) + "/switch2/status").c_str(), message.c_str(), true);

    String device_idd = String(ESP.getChipId());
    String status2 = message;  // atau payloadTemp, pastikan isinya sesuai
    String urlr = url + device_idd + "&status2=" + status2;
    http.begin(wifiClient, host, httpPort, urlr);
    int httpCode = http.GET();
    Serial.println(httpCode);
    kirimStatus("Switch2", status2);
  }

  // Kalau bukan JSON, cek apakah command manual (angka 1-4)
  if (message == "1") {
    Serial.println("💡 Menyalakan LED");
    //switch1State = true;
    digitalWrite(LED_Green, HIGH);
    IPQ();
  } else if (message == "2") {
    Serial.println("🔴 Mematikan LED");
    //switch1State = false;
    digitalWrite(LED_Green, LOW);
    IPQ();
  } else if (message == "3") {
    Serial.println("💡 Menyalakan LED 2");
    //switch2State = true;
    digitalWrite(LED_Yellow, HIGH);
    IPQ();
  } else if (message == "4") {
    Serial.println("🔴 Mematikan LED 2");
    //switch2State = false;
    digitalWrite(LED_Yellow, LOW);
    IPQ();
  }
}

void stats1() {
  int ledState = digitalRead(LED_Green);
  String status1 = (ledState == HIGH) ? "ON" : "OFF";
  String device_idd = String(ESP.getChipId());
  Serial.println("Initial LED Status1: " + status1);
  String urlr = url + device_idd + "&status1=" + status1;
  http.begin(wifiClient, host, httpPort, urlr);
  int httpCode = http.GET();
  Serial.println(httpCode);
}

void stats2() {
  int ledState = digitalRead(LED_Green);
  String status2 = (ledState == HIGH) ? "ON" : "OFF";
  String device_idd = String(ESP.getChipId());
  Serial.println("Initial LED Status2: " + status2);
  String urlr = url + device_idd + "&status2=" + status2;
  http.begin(wifiClient, host, httpPort, urlr);
  int httpCode = http.GET();
  Serial.println(httpCode);
}

void getStats1_2() {

  HTTPClient http;

  String device_idd = String(ESP.getChipId());
  String url = "http://ahi.abeazka.my.id/api/arduino/get_status.php?device_id=" + device_idd;

  http.begin(wifiClient, url);
  int httpCode = http.GET();

      Serial.println(httpCode);

  if (httpCode > 0) {
    Serial.println("📥 Response dari server:");
    String payload = http.getString();
    Serial.println(payload);

    StaticJsonDocument<200> doc;
    DeserializationError error = deserializeJson(doc, payload);

    if (!error) {
      // Ambil status_s1 dan status_s2
      String status_s1 = doc["status_s1"] | "OFF";
      String status_s2 = doc["status_s2"] | "OFF";

      // Konversi ke huruf besar semua (jika perlu konsistensi)
      status_s1.toUpperCase();
      status_s2.toUpperCase();

      // Publish ke MQTT
      client.publish(tc.c_str(), status_s1.c_str());
      client.publish(tc2.c_str(), status_s2.c_str());

      Serial.println("✅ Status switch dikirim ke MQTT:");
      Serial.println("status_s1: " + status_s1);
      Serial.println("status_s2: " + status_s2);
    } else {
      Serial.println("❌ Gagal parse JSON.");
    }
  } else {
    Serial.println("❌ Gagal HTTP GET Request.");
  }

  http.end();
}


void setup() {
  Serial.begin(115200);
  delay(1000);
  // Dapatkan Chip ID (Unik untuk setiap ESP)

  //MDNS.begin("arduino_device");  // Nama host untuk perangkat Arduino
  pinMode(LED_Green, OUTPUT);
  pinMode(LED_Yellow, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  // Setelah terhubung ke WiFi, dapatkan IP dan kirimkan ke server
  IPQ();
  stats1();
  stats2();
  Serial.println("\n🔍 Mengecek koneksi WiFi terakhir...");
  WiFi.persistent(true);
  WiFi.setAutoReconnect(true);
  WiFi.mode(WIFI_STA);
  WiFi.begin();

  // Publish status awal


  unsigned long startAttemptTime = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 10000) {
    delay(500);
    Serial.print(".");
  }


  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ Terhubung Ke Jaringan!");
    Serial.print("🌍 IP Address: ");
    Serial.println(WiFi.localIP());  // Menampilkan IP terbaru
    setupMQTT();
    IPQ();
    SendJSONToServer();
    // String ipAddress = WiFi.localIP().toString();
    // sendIpToServer(ipAddress);
  } else {
    Serial.println("\n⚠️ Tidak ada koneksi WiFi. Beralih ke Mode AP.");
    startAPMode();
  }

  Serial.print("Device ID: ");
  Serial.println(ESP.getChipId());

  // Mendaftarkan service (opsional)
  //MDNS.addService("http", "tcp", 80);  // Menambahkan service HTTP pada port 80

  // Inisialisasi server
  server.on("/", handleRoot);
  server.on("/info", HTTP_GET, []() {
    String json = "{\"device_id\": \"" + String(ESP.getChipId()) + "\", \"type\": \"device_iot1\"}";
    server.send(200, "application/json", json);
  });
  server.on("/set_wifi", HTTP_POST, handleWiFiSetup);
  server.on("/wifi_list", handleWiFiList);
  server.on("/action_page", handleForm);
  server.on("/control", HTTP_GET, handleControl);  // Menangani perintah dari aplikasi
  server.on("/reset_wifi", HTTP_POST, handleResetWiFi);
  server.on("/status", handleStatus);
  server.begin();
}

void SendJSONToServer() {
  HTTPClient http_srv;
  Serial.println("status node");

  // Buat JSON payload
  String jsonData = "{";
  jsonData += "\"device_id\":\"" + String(ESP.getChipId()) + "\",";
  jsonData += "\"device_ip\":\"" + WiFi.localIP().toString() + "\"";
  jsonData += "}";

  //Kirim POST request
  http_srv.begin(wifiClient, serverName);
  http_srv.addHeader("Content-Type", "application/json");
  int httpResponseCode = http_srv.POST(jsonData);

  Serial.print("Response Code: ");
  Serial.println(httpResponseCode);

  if (httpResponseCode > 0) {
    String response = http_srv.getString();
    Serial.println("Response:");
    Serial.println(response);
  } else {
    Serial.println("Gagal mengirim data");
    http_srv.end();
    return;
  }


  //Jika device sudah terdaftar, update dengan PUT
  if (httpResponseCode == 409) {
    http_srv.begin(wifiClient, serverNameupdate);
    http_srv.addHeader("Content-Type", "application/json");
    int putResponseCode = http_srv.PUT(jsonData);

    Serial.print("PUT Response Code: ");
    Serial.println(putResponseCode);

    if (putResponseCode > 0) {
      String putResponse = http_srv.getString();
      Serial.println("PUT Response:");
      Serial.println(putResponse);
    } else {
      Serial.println("Gagal melakukan update data");
    }
  }
  http_srv.end();
}



void loop() {
  // 🔹 Cek apakah sedang dalam Mode AP

  server.handleClient();
  dnsServer.processNextRequest();

  unsigned long currentMillis = millis();



  if (WiFi.status() == WL_CONNECTED) {
    client.loop();

    if (!client.connected()) {
      reconnectMQTT();
    }

    if (currentMillis - lastSendTime >= sendInterval) {
      lastSendTime = currentMillis;
      SendJSONToServer();
    }

    if (millis() - lastStatusSent > 5000) {  // setiap 5 detik
      getStats1_2();
      lastStatusSent = millis();
      Serial.print("🔄 Sending Status... ");
    }

    // 🔹 Timer untuk mengirim IPQ() setiap 5 menit
    if (millis() - lastIPQTime2 >= intervalIPQ2) {
      lastIPQTime2 = millis();  // Update waktu terakhir
      Serial.println("🔄 Mengirim IPQ...");
      IPQ();  // Panggil fungsi IPQ()
    }

    // 🔹 Jika sudah terhubung ke WiFi, hentikan kedipan LED
    apModeActive = false;
    digitalWrite(LED_BUILTIN, HIGH);  // Matikan LED saat mode STA
  }

  if (apModeActive) {
    unsigned long currentMillis = millis();
    if (currentMillis - lastBlinkTime >= 500) {  // Kedip tiap 500 ms
      lastBlinkTime = currentMillis;
      ledState = !ledState;                              // Toggle LED
      digitalWrite(LED_BUILTIN, ledState ? LOW : HIGH);  // LED aktif LOW
    }
  }
}

void IPQQ() {
  String client_id = "ESP8266-" + String(WiFi.macAddress());
  if (!client.connected()) {
    client.connect(client_id.c_str());
  }
  client.loop();

  // Kirim device_id setiap 5 detik
  client.publish("device/info", device_id);
  Serial.print("TOPIC: device/info ");
  Serial.println("📤 Mengirim device_id: " + String(ESP.getChipId()));
}

void IPQ() {
  // Get the local IP address
  IPAddress localIP = WiFi.localIP();

  // Convert IPAddress to String
  String ipString = localIP.toString();



  // Kirim data dalam format JSON
  StaticJsonDocument<200> doc;
  doc["device_id"] = String(ESP.getChipId());  // ID unik perangkat
  doc["ip"] = WiFi.localIP().toString();       // IP Address perangkat
  char buffer[256];
  serializeJson(doc, buffer);

  client.publish(topic.c_str(), buffer);
  Serial.print("📡 Data terkirim: ");
  Serial.println(buffer);



  // // Convert String to character array (C-string)
  // const char* ipCStr = ipString.c_str();
  //     client.publish(topic, ipCStr);
  //     Serial.println(ipCStr);
}

void kirimStatus(String sw, String status) {
  if (WiFi.status() == WL_CONNECTED) {
    String device_idd = String(ESP.getChipId());

    String urlr = url2 + sw + "&status=" + status + "&device_id=" + device_idd;
    http2.begin(wifiClient, host2, httpPort2, urlr);
    int httpCode = http2.GET();
    Serial.println(httpCode);

    if (httpCode > 0) {
      String payload = http2.getString();
      Serial.println("Response dari server:");
      Serial.println(payload);
    } else {
      Serial.println("Gagal kirim data");
    }

    http2.end();  // akhiri koneksi
  } else {
    Serial.println("WiFi tidak terhubung");
  }
}
