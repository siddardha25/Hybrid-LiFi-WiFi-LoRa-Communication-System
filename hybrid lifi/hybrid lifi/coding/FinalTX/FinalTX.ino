#include <Wire.h>
#include <BluetoothSerial.h>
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
#define OK 12
#define SET 21
int q,w,e,r,t,y;
LiquidCrystal lcd(33,25,26,27,14,13);
uint8_t broadcastAddress[] = {0x00, 0x4b, 0x12, 0xee, 0xc2, 0xa0};
BluetoothSerial SerialBT;
typedef struct struct_message {
  char a[32];
} struct_message;
char serInString[60];  
int serInIndx = 0;    
char sb;
struct_message myData;

esp_now_peer_info_t peerInfo;

// callback when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  Serial.print("\r\nLast Packet Send Status:\t");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}
void setup() {
  Serial.begin(9600);   
  Serial2.begin(9600, SERIAL_8N1, 16, 17);  
  SerialBT.begin("LIFI_Transmitter");
  WiFi.mode(WIFI_STA); 
   if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
   esp_now_register_send_cb(OnDataSent);
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
        
  if (esp_now_add_peer(&peerInfo) != ESP_OK){
    Serial.println("Failed to add peer");
    return;
  }
  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(433E6)) { 
    Serial.println("Starting LoRa failed!");
    while (1);
  }

  Serial.println("LoRa Initialized!");
  pinMode(OK,INPUT_PULLUP);
  pinMode(SET,INPUT_PULLUP);
  pinMode(buzzer,OUTPUT);
  lcd.begin(16,2);   
  lcd.setCursor(0, 0);
  lcd.print("   THREE WAY  ");
  lcd.setCursor(0, 1);
  lcd.print(" COMMUNICATOR ");
  delay(2500);         
  lcd.clear(); 
  lcd.setCursor(0, 0);
  lcd.print(" TRANSMITTING ");
  lcd.setCursor(0, 1);
  lcd.print("DEVICE'S READY");
  delay(2500);digitalWrite(buzzer,HIGH);delay(500);digitalWrite(buzzer,LOW);
  lcd.clear(); q=0;w=0;
}

void loop() {
// if(digitalRead(pb1)==LOW){Serial.println("PB1 LOWW");delay(500);}
// if(digitalRead(pb)==LOW){Serial.println("PB LOWW");delay(500);}
 if(digitalRead(SET)==LOW){Serial.println("PB1 LOWW");q++;delay(500);}
 if(q==0){lcd.setCursor(0, 0);lcd.print("    SELECT   ");lcd.setCursor(0, 1);lcd.print(" COMMUNICATOR ");}
 if(q==1){lcd.setCursor(0, 0);lcd.print(" LI-FI    ");lcd.setCursor(0, 1);lcd.print(" COMMUNICATOR ");}
 if(q==2){lcd.setCursor(0, 0);lcd.print(" WIFI-ESP_NOW ");lcd.setCursor(0, 1);lcd.print(" COMMUNICATOR ");}
 if(q==3){lcd.setCursor(0, 0);lcd.print("     LORAWan ");lcd.setCursor(0, 1);lcd.print(" COMMUNICATOR ");}
 
 if(digitalRead(OK)==LOW && q==1){LIFI();q=0;}
 if(digitalRead(OK)==LOW && q==2){Esp();q=0;}
 if(digitalRead(OK)==LOW && q==3){lora();q=0;}
 if(q>=4){q=0;}
 readSerialString();

 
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

    if (strcmp(serInString, "RECEIVED") == 0) {
        Serial.println("MATCH ");digitalWrite(buzzer,HIGH);delay(500);digitalWrite(buzzer,LOW);
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("REPLY RECEIVED");
        lcd.setCursor(0,1);
        lcd.print(" LI-FI WORKS ");
        delay(3500);
        lcd.clear();
        
    } 
}
}

void LIFI(){
    lcd.setCursor(0, 0);digitalWrite(buzzer,HIGH);delay(500);digitalWrite(buzzer,LOW);
    lcd.print("  LI-FI BEGINS  ");
    lcd.setCursor(0, 1);
    lcd.print("                ");
    delay(2000);
    Serial2.println("DOCKING START"); 
    lcd.setCursor(0, 0);
    lcd.print("  WAITING FOR  ");
    lcd.setCursor(0, 1);
    lcd.print("    RESPOND    ");delay(2000);
    }
    
void Esp(){

  lcd.setCursor(0, 0);digitalWrite(buzzer,HIGH);delay(500);digitalWrite(buzzer,LOW);
  lcd.print("  ESP-WIFI_NOW ");
  lcd.setCursor(0, 1);
  lcd.print("     BEGINS     ");
  delay(2000);
  lcd.setCursor(0, 0);
  lcd.print(" SENDING DATA   ");
  lcd.setCursor(0, 1);
  lcd.print("FROM ESP-WIFI_NOW");
  delay(3000);lcd.clear();
  strcpy(myData.a, "Hi!! ,I'm ESP-WIFI_NOW ");
  esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *) &myData, sizeof(myData));
   
  if (result == ESP_OK) {
    Serial.println("Sent with success");
  }
  else {
    Serial.println("Error sending the data");
  }
  delay(1000);
  }
  
  void lora(){
 digitalWrite(buzzer,HIGH);delay(500);digitalWrite(buzzer,LOW);
  lcd.setCursor(0, 0);
  lcd.print("  LoRaWan BEGINS  ");
  lcd.setCursor(0, 1);
  lcd.print("                ");
  delay(2000);
  lcd.setCursor(0, 0);
  lcd.print("   SENDING   ");
  lcd.setCursor(0, 1);
  lcd.print("DATA FROM LoRa");
  delay(3000);lcd.clear();
  LoRa.beginPacket();
  LoRa.print("HI!!,Im LoRaWan Tech");
  LoRa.endPacket();
  Serial.println("Packet sent!");
  delay(1000); 
  }
  
