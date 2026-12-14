/*

Runs on Adafruit Feather ESP32-S2 Reverse TFT board
(https://learn.adafruit.com/esp32-s2-reverse-tft-feather/pinouts)

240x135 color TFT display

This is the Transmitter
Uses ESP-NOW protocol

Up/Down is read by A0
Left/Right is read by A1

Pushbuttons:
Yellow - D5
Red - D6
Green - D9
Blue - D10

Author: Ajay Sonar
Date: 10-22-2026

*/

#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <esp_idf_version.h>
#include <string.h>
#include <Adafruit_GFX.h>    // Core graphics library
#include <Adafruit_ST7789.h> // Hardware-specific library for ST7789
#include <SPI.h>

// ===================================
// CHANGE THESE SETTINGS FOR EACH BOARD
// ===================================

// XIAO_A - Board with camera
// XIAO_B - Board with display
#define BOARD_NAME "ESP32S2"

// Use dedicated hardware SPI pins
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);


// Replace with the OTHER board's Wi-Fi STA MAC address
// With camera: 8C:BF:EA:19:58:F8
uint8_t peerMAC[] = {
  0x8C, 0xBF, 0xEA, 0x19, 0x58, 0xF8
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
} robotData;

TxData outgoingData;
robotData incomingData;

uint32_t counter = 0;
unsigned long lastSend = 0;

// Store which pushbutton is pressed.
int pb=0;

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
  if (len != sizeof(robotData)) {
    return;
  }

  // Copy received bytes into the structure
  memcpy(&incomingData, data, sizeof(incomingData));

  Serial.println("----- DATA RECEIVED -----");
  Serial.printf("Counter: %lu\n",
                (unsigned long)incomingData.counter);
  Serial.printf("Temperature: %.2f C\n",
                incomingData.temperature);
  Serial.printf("LED State: %s\n",
                incomingData.ledState ? "ON" : "OFF");
  Serial.println();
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

  pinMode(5, INPUT);
  pinMode(6, INPUT);
  pinMode(9, INPUT);
  pinMode(10, INPUT);
  pinMode(13, OUTPUT);

  // turn on backlite
  pinMode(TFT_BACKLITE, OUTPUT);
  digitalWrite(TFT_BACKLITE, HIGH);

  // turn on the TFT / I2C power supply
  pinMode(TFT_I2C_POWER, OUTPUT);
  digitalWrite(TFT_I2C_POWER, HIGH);
  delay(10);

  // initialize TFT
  tft.init(135, 240); // Init ST7789 240x135
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);

  // tftPrintTest();
  home_screen();
}

// ===================================
// MAIN LOOP
// ===================================

void loop() 
{  

  digitalWrite(13,HIGH);
  
  lastSend = millis();

  counter++;

  int ud = analogRead(A0);
  int lr = analogRead(A1);

  int uc=0;
  int dc=0;
  int lc=0;
  int rc=0;

  if (ud>6000)
  {
    uc=1;
  }

  if (ud<4000)
  {
    dc=1;
  }

  if (lr>6000)
  {
    lc=1;
  }

  if (lr<4000)
  {
    rc=1;
  }

  upArrow(uc);
  downArrow(dc);
  leftArrow(lc);
  rightArrow(rc);

  int yellow = digitalRead(5);
  int red = digitalRead(10);
  int green = digitalRead(9);
  int blue = digitalRead(6);

  pb=0;
  if(yellow==1)
  {
    pb=1;
  }
  if(red==1)
  {
    pb=2;
  }
  if(green==1)
  {
    pb=3;
  }
  if(blue==1)
  {
    pb=4;
  }
  button(pb);


  Serial.print(ud); Serial.print(", ");
  Serial.print(lr); Serial.print(", ");
  Serial.print(yellow); Serial.print(", ");
  Serial.print(red); Serial.print(", ");
  Serial.print(green); Serial.print(", ");
  Serial.print(blue); Serial.println(", ");

  // Serial.println(ud, lr, yellow, red, green, blue);

  outgoingData.counter = counter;
  outgoingData.ud = ud;
  outgoingData.lr = lr;
  outgoingData.yellow = yellow;
  outgoingData.red = red;
  outgoingData.green = green;
  outgoingData.blue = blue;


  esp_err_t result = esp_now_send(
    peerMAC,
    (uint8_t *)&outgoingData,
    sizeof(outgoingData)
  );
  
  if (result == ESP_OK) 
  {
    Serial.printf("[%s] Send queued: %lu\n",
                  BOARD_NAME,
                  (unsigned long)counter);
  } 
  else 
  {
    Serial.printf("Send error: %d\n", result);
  }


  delay(1);
}


void home_screen()
{

  tft.setCursor(40, 5);
  tft.setTextColor(ST77XX_YELLOW);
  tft.setTextSize(2);
  tft.println("Remote-ESPNOW");

  // Up arrow
  tft.fillTriangle(50, 60, 70, 60, 60, 45, ST77XX_WHITE);

  // Down arrow
  tft.fillTriangle(50, 100, 70, 100, 60, 115, ST77XX_WHITE);

  // Left arrow
  tft.fillTriangle(40, 70, 40, 90, 25, 80, ST77XX_WHITE);

  // Right arrow
  tft.fillTriangle(80, 70, 80, 90, 95, 80, ST77XX_WHITE);

  // Center square
  tft.fillRoundRect(50, 70, 20, 20, 1, 0xFD20);

  // tft.setCursor(140,35);
  // tft.setTextColor(ST77XX_YELLOW);
  // tft.setTextSize(2);
  // tft.println("Button");s  

}


void tftPrintTest() 
{
  tft.setTextWrap(false);
  tft.fillScreen(ST77XX_BLACK);
  tft.setCursor(0, 30);
  tft.setTextColor(ST77XX_RED);
  tft.setTextSize(1);
  tft.println("Hello World!");
  tft.setTextColor(ST77XX_YELLOW);
  tft.setTextSize(2);
  tft.println("Hello World!");
  tft.setTextColor(ST77XX_GREEN);
  tft.setTextSize(3);
  tft.println("Hello World!");
  tft.setTextColor(ST77XX_BLUE);
  tft.setTextSize(4);
  tft.print(1234.567);
  delay(1500);
  tft.setCursor(0, 0);
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(0);
  tft.println("Hello World!");
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_GREEN);
  // tft.print(p, 6);
  tft.println(" Want pi?");
  tft.println(" ");
  tft.print(8675309, HEX); // print 8,675,309 out in HEX!
  tft.println(" Print HEX!");
  tft.println(" ");
  tft.setTextColor(ST77XX_WHITE);
  tft.println("Sketch has been");
  tft.println("running for: ");
  tft.setTextColor(ST77XX_MAGENTA);
  tft.print(millis() / 1000);
  tft.setTextColor(ST77XX_WHITE);
  tft.print(" seconds.");
}


void button(int b)
{
  
  switch (b)
  {
    case 1:
            // Push buttons
            tft.fillCircle(180, 80, 15, 0xFFE0); 
            break;
    
    case 2: 
            tft.fillCircle(180, 80, 15, 0xF800); 
            break;

    case 3: 
            tft.fillCircle(180, 80, 15, 0x07E0); 
            break;

    case 4: 
            tft.fillCircle(180, 80, 15, 0x001F); 
            break;

    default:
            // Push buttons
            tft.fillCircle(180, 80, 15, 0xFFFF);
            break;


  }
}



void upArrow(int f)
{  
  // Up arrow
  if (f==0)
  {
    tft.fillTriangle(50, 60, 70, 60, 60, 45, ST77XX_WHITE);
  }
  if (f==1)
  {
    tft.fillTriangle(50, 60, 70, 60, 60, 45, 0xFD20);
  }  
}


void downArrow(int f) 
{  
  if (f==0)
  {
    tft.fillTriangle(50, 100, 70, 100, 60, 115, ST77XX_WHITE);
  }
  if (f==1)
  {
    tft.fillTriangle(50, 100, 70, 100, 60, 115, 0xFD20);
  }  
}


void rightArrow(int f) 
{  
  if (f==0)
  {
    tft.fillTriangle(80, 70, 80, 90, 95, 80, ST77XX_WHITE);
  }
  if (f==1)
  {
    tft.fillTriangle(80, 70, 80, 90, 95, 80, 0xFD20);
  }  
}


void leftArrow(int f) 
{  
  if (f==0)
  {
    tft.fillTriangle(40, 70, 40, 90, 25, 80, ST77XX_WHITE);
  }
  if (f==1)
  {
    tft.fillTriangle(40, 70, 40, 90, 25, 80, 0xFD20);
  }  
}

// Down arrow
  

  // Left arrow
  

  // Right arrow
  