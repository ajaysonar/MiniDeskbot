/*

Runs on XIAO ESP32S3 board
(https://www.seeedstudio.com/XIAO-ESP32S3-Sense-p-5639.html)

This is the Receiver on the Robot
Uses ESP-NOW protocol

Assign output pins for motor driver

Author: Ajay Sonar
Date: 10-22-2026

*/

#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_idf_version.h>
#include <string.h>

// ===================================
// CHANGE THESE SETTINGS FOR EACH BOARD
// ===================================

int ud;
int lr;
int yellow;
int red;
int green;
int blue;

// XIAO_A - Board with camera
// XIAO_B - Board with display
#define BOARD_NAME "XIAO"

// Replace with the OTHER board's Wi-Fi STA MAC address
// ESP32-S2 Reverse TFT
uint8_t peerMAC[] = {
  0x48, 0x27, 0xE2, 0x43, 0xB7, 0x64
};


// Both boards must use the same Wi-Fi channel
#define ESPNOW_CHANNEL 1

// ===================================
// DATA STRUCTURE
// ===================================

typedef struct {
  uint32_t counter;
  int ud;
  int lr;
  int yellow;
  int red;
  int green;
  int blue;
} TxData;

typedef struct {
  uint32_t counter;
  float temperature;
  bool ledState;
} SensorData;


SensorData outgoingData;
TxData incomingData;

uint32_t counter = 0;
unsigned long lastSend = 0;

// ===================================
// RECEIVE CALLBACK
// ===================================

#if ESP_IDF_VERSION_MAJOR >= 5
void onDataRecv(const esp_now_recv_info_t *info,
                const uint8_t *data, int len)
#else
void onDataRecv(const uint8_t *mac,
                const uint8_t *data, int len)
#endif
{
  if (len != sizeof(TxData)) {
    return;
  }

  // Copy received bytes into the structure
  memcpy(&incomingData, data, sizeof(incomingData));

  // Serial.println("----- DATA RECEIVED -----");
  // Serial.printf("Counter: %lu\n",
                // (unsigned long)incomingData.counter);
  
  // Serial.printf("UD: %d, ", incomingData.ud);
  // Serial.printf("LR: %d ,", incomingData.lr);
  // Serial.printf("Yellow: %d ,", incomingData.yellow);
  // Serial.printf("Red: %d ,", incomingData.red);
  // Serial.printf("Green: %d ,", incomingData.green);
  // Serial.printf("Blue: %d \n", incomingData.blue);
  ud = incomingData.ud;
  lr = incomingData.lr;
  yellow = incomingData.yellow;
  red = incomingData.red;
  green = incomingData.green;
  blue = incomingData.blue;

  // Serial.println();
}

// ===================================
// SETUP
// ===================================

void setup() {
  Serial.begin(115200);

  unsigned long start = millis();
  while (!Serial && millis() - start < 5000) {
    delay(10);
  }

  Serial.println();
  Serial.println("Starting ESP-NOW...");
  Serial.println(BOARD_NAME);

  // Initialize Wi-Fi in station mode
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  // Set Wi-Fi channel
  esp_err_t channelResult =
      esp_wifi_set_channel(
        ESPNOW_CHANNEL, WIFI_SECOND_CHAN_NONE);

  if (channelResult != ESP_OK) {
    Serial.println("Failed to set Wi-Fi channel");
    return;
  }

  Serial.print("Local MAC: ");
  Serial.println(WiFi.macAddress());

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization failed");
    return;
  }

  Serial.println("ESP-NOW initialized");

  // Register receive callback
  esp_now_register_recv_cb(onDataRecv);

  // Configure peer
  esp_now_peer_info_t peerInfo = {};

  memcpy(peerInfo.peer_addr, peerMAC, 6);
  peerInfo.channel = ESPNOW_CHANNEL;
  peerInfo.ifidx = WIFI_IF_STA;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

  Serial.println("Peer added successfully!");
  Serial.println("Ready to exchange data.");
  
  
  pinMode(1,OUTPUT);
  pinMode(2,OUTPUT);
  pinMode(3,OUTPUT);
  pinMode(4,OUTPUT);
  pinMode(21,OUTPUT);

  digitalWrite(1,LOW);
  digitalWrite(2,LOW);
  digitalWrite(3,LOW);
  digitalWrite(4,LOW);
  digitalWrite(21,LOW);

}

// ===================================
// MAIN LOOP
// ===================================

void loop() 
{
  // if (millis() - lastSend >= 1000) 
  // {
    lastSend = millis();

    counter++;

    outgoingData.counter = counter;
    outgoingData.temperature = 22.5 + counter * 0.01;
    outgoingData.ledState = (counter % 2 == 0);

    esp_err_t result = esp_now_send(
      peerMAC,
      (uint8_t *)&outgoingData,
      sizeof(outgoingData)
    );

    if (result == ESP_OK) 
    {
      // Serial.printf("[%s] Send queued: %lu\n",
      //               BOARD_NAME,
      //               (unsigned long)counter);
      Serial.printf("Sent...\n");
    } 
    else 
    {
      Serial.printf("Send error: %d\n", result);
    }
  // }

  // Serial.printf("UD: %d, LR: %d, Yellow: %d, Red: %d, Green: %d, Blue: %d \n", ud, lr, yellow, red, green, blue);

  if ((ud<=6000 && ud>=4000) || ((lr<=6000 && lr>=4000)))
  {
    digitalWrite(1,LOW);
    digitalWrite(2,LOW);

    digitalWrite(3,LOW);
    digitalWrite(4,LOW);    
  }

  if (ud>6000)
  {
    digitalWrite(1,HIGH);
    digitalWrite(4,HIGH);
  }

  if(ud<4000)
  {
    digitalWrite(2,HIGH);
    digitalWrite(3,HIGH);
  }


  if (lr>6000)
  {
    digitalWrite(1,HIGH);
    digitalWrite(3,HIGH);
  }

  if(lr<4000)
  {
    digitalWrite(2,HIGH);
    digitalWrite(4,HIGH);
  }

  if(yellow==1)
  {
    digitalWrite(21,HIGH);    
  }
  else
  {
    digitalWrite(21,LOW);
  }

  delay(1);
}
