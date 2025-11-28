#include <SPI.h>
#include <MFRC522.h>
#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>

#define RST_PIN 22
#define SS_PIN 21
#define BUZZER 15

MFRC522 mfrc522(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;
MFRC522::StatusCode status;

// Define blocks for both name and regId - MUST MATCH CARD CONFIG CODE
int nameBlock = 4;        // Block for reading name 
int regIdBlock = 5;       // Block for reading regId 

byte bufferLen = 18;
byte readBlockData[18];

// Your Google Apps Script URL
const String sheet_url = "Your Google Apps Script URL";

// Replace with your WiFi credentials
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASSWORD "YOUR_WIFI_PASSWORD"

bool wifiConnected = false;
unsigned long lastCardRead = 0;
const unsigned long CARD_READ_INTERVAL = 3000; // 3 seconds between reads

void setup() {
  Serial.begin(9600);
  
  // Initialize SPI and RFID
  SPI.begin();
  mfrc522.PCD_Init();
  
  // Initialize buzzer
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, HIGH);
  
  // Initialize key
  for (byte i = 0; i < 6; i++) {
    key.keyByte[i] = 0xFF;
  }
  
  Serial.println();
  Serial.println("=== RFID Attendance System ===");
  Serial.println("Reading from blocks 4 (name) and 5 (ID)");
  
  // Connect to WiFi
  connectToWiFi();
  
  Serial.println("System Ready - Scan your card");
  beep(1); // Short beep to indicate ready
}

void loop() {
  // Maintain WiFi connection
  if (WiFi.status() != WL_CONNECTED) {
    wifiConnected = false;
    Serial.println("WiFi disconnected - attempting to reconnect...");
    connectToWiFi();
  }
  
  // Check for new cards (with debouncing)
  if (millis() - lastCardRead < CARD_READ_INTERVAL) {
    delay(100);
    return;
  }
  
  if (!mfrc522.PICC_IsNewCardPresent()) {
    delay(50);
    return;
  }
  
  if (!mfrc522.PICC_ReadCardSerial()) {
    delay(50);
    return;
  }
  
  lastCardRead = millis();
  
  Serial.println();
  Serial.println("** Card Detected **");
  
  // Read name from block 4
  String name = readBlock(nameBlock);
  if (name.length() == 0) {
    Serial.println("Failed to read name from card");
    beep(3); // Error beep
    resetRFID();
    return;
  }
  
  // Read regId from block 5
  String regId = readBlock(regIdBlock);
  if (regId.length() == 0) {
    Serial.println("Failed to read RegId from card");
    beep(3); // Error beep
    resetRFID();
    return;
  }
  
  // Trim spaces from both
  name.trim();
  regId.trim();
  
  Serial.println();
  Serial.println("=== Card Data ===");
  Serial.print("Name: ");
  Serial.println(name);
  Serial.print("ID: ");
  Serial.println(regId);
  Serial.println("==================");
  
  // Success beep
  beep(2);
  
  // Send data to Google Apps Script
  if (wifiConnected) {
    sendToGoogleApps(name, regId);
  } else {
    Serial.println("WiFi not connected - data not sent");
    beep(3); // Error beep for no WiFi
  }
  
  resetRFID();
}

String readBlock(int blockNum) {
  String result = "";
  
  // Authenticate
  status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, blockNum, &key, &(mfrc522.uid));
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Authentication failed for Block ");
    Serial.print(blockNum);
    Serial.print(": ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return result;
  }
  
  // Read block
  status = mfrc522.MIFARE_Read(blockNum, readBlockData, &bufferLen);
  if (status != MFRC522::STATUS_OK) {
    Serial.print("Reading failed for Block ");
    Serial.print(blockNum);
    Serial.print(": ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return result;
  }
  
  // Convert byte array to string (only printable characters)
  for (int j = 0; j < 16; j++) {
    if (readBlockData[j] >= 32 && readBlockData[j] <= 126) { // Printable ASCII
      result += (char)readBlockData[j];
    } else if (readBlockData[j] != 0) {
      // If it's not null and not printable, replace with space
      result += ' ';
    }
  }
  
  return result;
}

void sendToGoogleApps(String name, String regId) {
  if (!wifiConnected) {
    Serial.println("Cannot send - WiFi not connected");
    return;
  }
  
  WiFiClientSecure client;
  client.setInsecure(); // For testing - consider proper cert for production
  client.setTimeout(10000); // 10 second timeout
  
  HTTPClient https;
  
  // Construct URL with parameters
  String url = sheet_url + "?name=" + urlEncode(name) + "&regId=" + urlEncode(regId);
  
  Serial.println();
  Serial.println("Sending to Google Sheets...");
  Serial.println("URL: " + url);
  
  if (https.begin(client, url)) {
    https.setTimeout(10000);
    int httpCode = https.GET();
    
    if (httpCode > 0) {
      String response = https.getString();
      response.trim();
      
      Serial.println("HTTP Response Code: " + String(httpCode));
      Serial.println("Server Response: " + response);
      
      // Buzzer feedback based on response
      if (response.indexOf("SUCCESS") >= 0 || response.indexOf("success") >= 0) {
        Serial.println("Data sent successfully!");
      } else if (response.indexOf("REJECTED") >= 0 || response.indexOf("error") >= 0) {
        Serial.println("Server rejected the data");
      } else {
        Serial.println("Unknown server response");
      }
    } else {
      Serial.println("Error in HTTP request: " + String(httpCode));
      Serial.println("Error: " + https.errorToString(httpCode));
      beep(3); // Error beep
    }
    
    https.end();
  } else {
    Serial.println("Unable to connect to server");
    beep(3); // Error beep
  }
}

String urlEncode(String str) {
  String encodedString = "";
  char c;
  char code0;
  char code1;
  
  for (int i = 0; i < str.length(); i++) {
    c = str.charAt(i);
    if (c == ' ') {
      encodedString += '+';
    } else if (isalnum(c)) {
      encodedString += c;
    } else {
      code1 = (c & 0xf) + '0';
      if ((c & 0xf) > 9) {
        code1 = (c & 0xf) - 10 + 'A';
      }
      c = (c >> 4) & 0xf;
      code0 = c + '0';
      if (c > 9) {
        code0 = c - 10 + 'A';
      }
      encodedString += '%';
      encodedString += code0;
      encodedString += code1;
    }
  }
  
  return encodedString;
}

void connectToWiFi() {
  Serial.println();
  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);
  
  WiFi.disconnect();
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    Serial.println();
    Serial.println("WiFi connected!");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
  } else {
    wifiConnected = false;
    Serial.println();
    Serial.println("Failed to connect to WiFi");
  }
}

void beep(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(BUZZER, LOW);
    delay(100);
    digitalWrite(BUZZER, HIGH);
    delay(100);
  }
}

void resetRFID() {
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
  delay(100); // Small delay before next read
}