#include <ESP8266WiFi.h>
#include <Hash.h>
#include <MySQL.h>

// wifi credentials
char *ssid  = "AzkaHotspot";
char *password = "AzkaGanteng";

// DB credentials
char *server_addr = "192.168.43.133"; 
static char user[] = "root";
static char dbpassword[] = "";
static char db[] = "latihan1";

Connector my_conn;


void setup() {

  Serial.begin(9600);
  setup_wifi();

  if(my_conn.mysql_connect(server_addr, 3306, user, dbpassword)){
      Serial.println("Connection ok!");
      delay(1000);
    }else{
      Serial.println("Connection failed!");
    }
  
}

void loop() {
    float rfid = 12345678910;
    float balance = 10000;
    
    Serial.print("rfid : ");
    Serial.println(rfid);
 
    Serial.print("balance : ");
    Serial.println(balance);
    
    Serial.println();

    char logString[50];

    sprintf(logString, "insert into azka1 (`rfid`) values(%d.%02d)", (int)rfid, (int)(rfid)%100);
    Serial.println(logString);

    boolean erg;
    erg = my_conn.cmd_query(logString);

    sprintf(logString, "insert into azka1 (`balance`) values(%d.%02d)", (int)balance, (int)(balance)%100);
    Serial.println(logString);

    erg = my_conn.cmd_query(logString);
    
    delay(60000);

  delay(1000);

}

void setup_wifi(){
  delay(10);
  Serial.println("Connecting");
  WiFi.begin(ssid, password);

  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
    }
  Serial.println("WiFi is connected");
}
