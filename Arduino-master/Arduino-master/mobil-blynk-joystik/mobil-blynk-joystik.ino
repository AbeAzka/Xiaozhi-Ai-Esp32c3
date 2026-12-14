#define BLYNK_TEMPLATE_ID "TMPL60ruwbJg9"
#define BLYNK_TEMPLATE_NAME "WiFi Car"
#define BLYNK_AUTH_TOKEN "79Ew3X0G4ubCs5yPI9NZ5VwHwhQf8_CJ"
#define BLYNK_PRINT Serial 
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>



// You should get Auth Token in the Blynk App. 
// Go to the Project Settings (nut icon). 
//char auth[] = BLYNK_AUTH_TOKEN;

// Your WiFi credentials. 
// Set password to "" for open networks. 
char ssid[] = "terlalu43@"; //Enter your WIFI name
char pass[] = "7948222004@"; //Enter your WIFI passowrd 

#define ENA 19
#define IN1 18
#define IN2 17
#define IN3 16
#define IN4 15
#define ENB 13
int Speed = 0;

//int MAX_PWM_VOLTAGE = 50;

void setup() {
    Serial.begin(9600); 
    pinMode(ENA, OUTPUT);
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    pinMode(IN3, OUTPUT);
    pinMode(IN4, OUTPUT);
    pinMode(ENB, OUTPUT);
    Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass); 
    
}



// void left_forward(){
    // digitalWrite(AIN1, LOW);
  // digitalWrite(AIN2, HIGH);
  // digitalWrite(BIN1, LOW);
  // digitalWrite(BIN2, HIGH);
// }

// void left_backward(){
    // digitalWrite(AIN1, LOW);
  // digitalWrite(AIN2, HIGH);
  // digitalWrite(BIN1, LOW);
  // digitalWrite(BIN2, HIGH);
// }

// void left_stop(){
    // digitalWrite(AIN1, LOW);
    // digitalWrite(AIN2, LOW);
    // digitalWrite(BIN1, HIGH);
    // digitalWrite(BIN2, HIGH);
// }

// void right_forward(){
    // digitalWrite(AIN1, HIGH);
  // digitalWrite(AIN2, LOW);
  // digitalWrite(BIN1, HIGH);
  // digitalWrite(BIN2, LOW);
// }

// void right_backward(){
    
    // digitalWrite(AIN1, HIGH);
  // digitalWrite(AIN2, LOW);
  // digitalWrite(BIN1, HIGH);
  // digitalWrite(BIN2, LOW);
// }

// void right_stop(){
    // digitalWrite(AIN1, HIGH);
    // digitalWrite(AIN2, HIGH);
    // digitalWrite(BIN1, LOW);
    // digitalWrite(BIN2, LOW);
// }

void forward(){
    // digitalWrite(AIN1, LOW);
    // digitalWrite(AIN2, HIGH);
    // digitalWrite(BIN1, HIGH);
    // digitalWrite(BIN2, LOW);
  digitalWrite(ENA, Speed);
  digitalWrite(ENB, Speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward(){
    // digitalWrite(AIN1, HIGH);
    // digitalWrite(AIN2, LOW);
    // digitalWrite(BIN1, LOW);
    // digitalWrite(BIN2, HIGH);
  digitalWrite(ENA, Speed);
  digitalWrite(ENB, Speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void right(){
  // digitalWrite(AIN1, HIGH);
  // digitalWrite(AIN2, LOW);
  // digitalWrite(BIN1, HIGH);
  // digitalWrite(BIN2, LOW);
  digitalWrite(ENA, Speed);
  digitalWrite(ENB, Speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void left(){
  // digitalWrite(AIN1, LOW);
  // digitalWrite(AIN2, HIGH);
  // digitalWrite(BIN1, LOW);
  // digitalWrite(BIN2, HIGH);
  digitalWrite(ENA, Speed);
  digitalWrite(ENB, Speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void carStop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}


// Handling Joystick data 
BLYNK_WRITE(V1) {
     int x = param[0].asInt(); 
     int y = param[1].asInt();
     
     // Do something with x and y
     Serial.print("X = ");
     Serial.print(x);
     Serial.print("; Y = ");
     Serial.println(y);

     if(x<128 && y<128 && y>0){             //Backward and Left     
          Serial.println("BL");
          left();
     } else if(x>128 && y>128 && y<255){     
          Serial.println("FR");
          right();
     } else if(y==0){        //Backward 
          Serial.println("B");
          backward();
     } else if(x==128 && y==128){        //Stay 
          Serial.println("S");
          carStop();
     } else if(y==255){        //Forward 
          Serial.println("F");
          forward();
     } else if(x>128 && y<128 && y>0){        //Backward and Right     
          Serial.println("BR");
          right();
     } else if(x<128 && y>128 && y<255) { 
          Serial.println("FL");
          left();
     } 
}

BLYNK_WRITE(V0) {
  Speed = param.asInt();
}
void loop(){
     Blynk.run();
}
