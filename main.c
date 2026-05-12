#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"

// RFID Pins
#define SS_PIN    0   
#define RST_PIN   1   // Using TX pin for Reset (No Serial.print allowed!)

// OLED Pins (Your working stable pins)
#define SDA_PIN   13  
#define SCL_PIN   16  

MFRC522 rfid(SS_PIN, RST_PIN);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  // 1. Disable Brownout Detector
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0); 
  
  // 2. Ensure Flash LED (GPIO 4) is forced OFF
  pinMode(4, OUTPUT);
  digitalWrite(4, LOW);

  // 3. Initialize OLED
  Wire.begin(SDA_PIN, SCL_PIN);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  
  display.clearDisplay();
  display.setTextColor(WHITE);
  showReady();

  // 4. Initialize RFID
  // SPI Pins: SCK(14), MISO(2), MOSI(15), SS(0)
  SPI.begin(14, 2, 15, SS_PIN); 
  rfid.PCD_Init();
  
  // Lower gain to prevent power spikes
  rfid.PCD_SetAntennaGain(rfid.RxGain_33dB); 
}

void loop() {
  // Check for card presence
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }

  // Get the UID
  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    uid += String(rfid.uid.uidByte[i] < 0x10 ? "0" : "");
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();

  // --- OLED UPDATE ---
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 5);
  display.println("CARD DETECTED:");
  
  display.setCursor(0, 25);
  display.setTextSize(2);

  // Recognition Logic
  if (uid == "61B96E5D") {
    display.println("TOUFIQUE");
  } 
  else if (uid == "1A6B4906") {
    display.println("PRIYAM");
  } 
  else {
    display.setTextSize(1);
    display.println("UNKNOWN");
    display.setCursor(0, 45);
    display.print("ID: "); 
    display.print(uid);
  }
  
  display.display();

  // Wait 3 seconds then reset screen
  delay(3000);
  showReady();

  // Halt RFID to release pins
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

void showReady() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(20, 30);
  display.println("WAITING FOR SCAN");
  display.display();
}
