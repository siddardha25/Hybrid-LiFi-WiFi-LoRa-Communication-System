#include <Wire.h>
#include <LiquidCrystal.h>
#include <esp_now.h>
#include <WiFi.h>
#include <SPI.h>
#include <LoRa.h>
#define LORA_RST 15
#define LORA_DIO0 4
#define LORA_SS 5
#define LORA_MOSI 23
#define LORA_MISO 19
#define LORA_SCK 18
#define buzzer 22

LiquidCrystal lcd(33,25,26,27,14,13);

char serInString[60];  
int serInIndx = 0;    
char sb;String msg;     
typedef struct struct_message {
    char a[32];
    int b;
    float c;
    bool d;
} struct_message;

struct_message myData;    

  void OnDataRecv(const uint8_t * mac, const uint8_t *incomingData, int len) {
  memcpy(&myData, incomingData, sizeof(myData));
  Serial.print("Char: ");
  Serial.println(myData.a);
  lcd.setCursor(0, 0);
  lcd.print(" DATA RECEIVED");
  lcd.setCursor(0, 1);
  lcd.print("FROM ESP-WIFI_NOW");
  delay(2000);
digitalWrite(buzzer,HIGH);delay(500);digitalWrite(buzzer,LOW);
 len = strlen(myData.a);

lcd.clear();
lcd.setCursor(0, 0);
lcd.print("DATA: ");

if (len <= 10) {
  lcd.setCursor(6, 0);  // after "DATA: "
  lcd.print(myData.a);
} else {
  lcd.setCursor(6, 0);
  for (int i = 0; i < 10; i++) {
    lcd.print(myData.a[i]);
  }
  lcd.setCursor(0, 1);
  lcd.print(myData.a + 10);  // remaining text
}
delay(4000);
lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" WAITING FOR  ");
  lcd.setCursor(0, 1);
  lcd.print("     DATA     ");
  }

void setup() {
  Serial.begin(9600);  
  Serial2.begin(9600, SERIAL_8N1, 16, 17); 
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  esp_now_register_recv_cb(esp_now_recv_cb_t(OnDataRecv));

  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(433E6)) {
    Serial.println("Starting LoRa failed!");
    while (1);
  }
  pinMode(buzzer,OUTPUT);
  lcd.begin(16,2);   
  lcd.setCursor(0, 0);
  lcd.print("   THREE WAY  ");
  lcd.setCursor(0, 1);
  lcd.print(" COMMUNICATOR ");
  delay(2500);         
  lcd.clear(); 
  lcd.setCursor(0, 0);
  lcd.print("  RECEIVING   ");
  lcd.setCursor(0, 1);
  lcd.print("DEVICE'S READY");
  delay(2500);
  lcd.clear(); digitalWrite(buzzer,HIGH);delay(500);digitalWrite(buzzer,LOW);  
  lcd.setCursor(0, 0);
  lcd.print(" WAITING FOR  ");
  lcd.setCursor(0, 1);
  lcd.print("     DATA     ");
}

void loop() {

  readSerialString();
  Lora();  
}

void readSerialString() {

  if (Serial2.available()) {
    delay(20);
    serInIndx = 0;
    while (Serial2.available()) {
        sb = Serial2.read();
        if (sb == '\n' || sb == '\r') break;  // Stop at newline
        if (serInIndx < sizeof(serInString) - 1)
            serInString[serInIndx++] = sb;
    }

    serInString[serInIndx] = '\0'; // End string properly
    Serial.println(serInString);

    if (strcmp(serInString, "DOCKING START") == 0) {
        Serial.println("MATCH ");
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("DATA RECEIVED");
        lcd.setCursor(0,1);
        lcd.print("SENDING REPLY");
        delay(3500);digitalWrite(buzzer,HIGH);delay(500);digitalWrite(buzzer,LOW);
        Serial2.println("RECEIVED");lcd.clear();
   lcd.setCursor(0, 0);
  lcd.print(" WAITING FOR  ");
  lcd.setCursor(0, 1);
  lcd.print("     DATA     ");
        
    } 
}
}

void Lora(){
    int packetSize = LoRa.parsePacket();
    if (packetSize) {
    Serial.print("Received packet: ");

    while (LoRa.available()) {
       msg = LoRa.readString();
      Serial.print(msg);
    }
    Serial.print("  |  RSSI: ");
    Serial.println(LoRa.packetRssi());

  lcd.setCursor(0, 0);
  lcd.print(" DATA RECEIVED");
  lcd.setCursor(0, 1);
  lcd.print("  FROM LoRaWAn  ");
  delay(2000);lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("DATA: ");
digitalWrite(buzzer,HIGH);delay(500);digitalWrite(buzzer,LOW);
if (msg.length() <= 10) {
  lcd.print(msg);
} else {
  lcd.print(msg.substring(0, 10));
  lcd.setCursor(0, 1);
  lcd.print(msg.substring(10));
}
  delay(4000);lcd.clear();
    lcd.setCursor(0, 0);
  lcd.print(" WAITING FOR  ");
  lcd.setCursor(0, 1);
  lcd.print("     DATA     ");
  }
}
