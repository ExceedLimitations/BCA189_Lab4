#include <SPI.h>
#include <MFRC522.h>
#include <MD_MAX72xx.h>

// --- SPI Pin Definitions ---
#define SCK_PIN   18
#define MISO_PIN  19
#define MOSI_PIN  23

// RFID CS and Reset
#define RFID_CS   5
#define RFID_RST  22
MFRC522 mfrc522(RFID_CS, RFID_RST);

// MAX7219 CS
#define MAX_CS    4 
#define MAX_DEVICES 1
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW 

// Initialize Matrix using the shared SPI bus
MD_MAX72XX mx = MD_MAX72XX(HARDWARE_TYPE, MAX_CS, MAX_DEVICES);

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  // Set CS pins as outputs
  pinMode(RFID_CS, OUTPUT);
  pinMode(MAX_CS, OUTPUT);
  
  // Deselect both initially (High = Not Selected)
  digitalWrite(RFID_CS, HIGH);
  digitalWrite(MAX_CS, HIGH);

  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN);

  // --- Initialize RFID ---
  digitalWrite(RFID_CS, LOW); // Select RFID
  mfrc522.PCD_Init();
  mfrc522.PCD_SetAntennaGain(mfrc522.RxGain_max); // Boost signal strength
  digitalWrite(RFID_CS, HIGH); // Deselect RFID
  Serial.println("SPI Device 1: RC522 Initialized (Gain Max)");

  // --- Initialize MAX7219 ---
  mx.begin();
  mx.control(MD_MAX72XX::INTENSITY, 5); 
  mx.clear();
  Serial.println("SPI Device 2: MAX7219 Initialized");

  Serial.println("System Ready. Scan your RFID tag...");
}

void loop() {
  // Ensure RFID is selected for the check
  digitalWrite(RFID_CS, LOW);
  digitalWrite(MAX_CS, HIGH);

  // Check for new cards
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
    digitalWrite(RFID_CS, HIGH); // Release if no card
    return;
  }

  // Card Detected!
  Serial.print("Tag Detected: ");
  String uidString = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    uidString += (mfrc522.uid.uidByte[i] < 0x10 ? "0" : "");
    uidString += String(mfrc522.uid.uidByte[i], HEX);
    uidString += " ";
  }
  Serial.println(uidString);

  // Stop RFID comms to let the Matrix work
  mfrc522.PICC_HaltA();
  digitalWrite(RFID_CS, HIGH);

  // Trigger Matrix Visual
  showEffect();
}

void showEffect() {
  Serial.println("Action: Displaying pattern on MAX7219...");
  
  digitalWrite(MAX_CS, LOW); // Select Matrix
  mx.setColumn(0, 0b10000001);
  mx.setColumn(1, 0b01000010);
  mx.setColumn(2, 0b00100100);
  mx.setColumn(3, 0b00011000);
  mx.setColumn(4, 0b00011000);
  mx.setColumn(5, 0b00100100);
  mx.setColumn(6, 0b01000010);
  mx.setColumn(7, 0b10000001);
  digitalWrite(MAX_CS, HIGH); // Deselect Matrix
  
  delay(2000);
  mx.clear();
}