#include <SPI.h>
#include <MFRC522.h>

constexpr uint8_t RST_PIN = 22;
constexpr uint8_t SS_PIN = 21;
MFRC522 mfrc522(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;

// Define blocks for both name and regId - using safer blocks
int nameBlock = 4;        // Changed to block 4 (safer)
int regIdBlock = 5;       // Changed to block 5 (safer)

// Data to be written to the card
byte nameData[16];
byte regIdData[16];

byte bufferLen = 18;
byte readBlockData[18];
MFRC522::StatusCode status;

bool dataEntered = false;
String inputName = "";
String inputRegId = "";

void setup() {
  Serial.begin(9600);
  while (!Serial); // Wait for serial to initialize
  SPI.begin();
  mfrc522.PCD_Init();
  
  // Show reader details
  Serial.println("RFID Reader Initialized");
  mfrc522.PCD_DumpVersionToSerial();
  
  // Initialize arrays with spaces
  memset(nameData, ' ', 16);
  memset(regIdData, ' ', 16);
  
  // Initialize key
  for (byte i = 0; i < 6; i++) {
    key.keyByte[i] = 0xFF;
  }
  
  Serial.println("\n=== RFID Card Writer ===");
  Serial.println("Enter: NAME:YourName");
  Serial.println("Enter: ID:YourID");
  Serial.println("Then scan RFID card");
  Serial.println("========================");
}

void loop() {
  handleSerialInput();
  
  // Reset the loop if no new card present
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }

  // Select one of the cards
  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }
  
  // Show card details
  Serial.print("\n**Card Detected**");
  Serial.print("\nUID: ");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(mfrc522.uid.uidByte[i], HEX);
  }
  Serial.println();
  
  // Check card type
  MFRC522::PICC_Type piccType = mfrc522.PICC_GetType(mfrc522.uid.sak);
  Serial.print("PICC type: ");
  Serial.println(mfrc522.PICC_GetTypeName(piccType));
  
  // Check if it's a MIFARE Classic card
  if (piccType != MFRC522::PICC_TYPE_MIFARE_MINI &&  
      piccType != MFRC522::PICC_TYPE_MIFARE_1K &&
      piccType != MFRC522::PICC_TYPE_MIFARE_4K) {
    Serial.println("This sample only works with MIFARE Classic cards.");
    return;
  }
  
  if (dataEntered) {
    writeToCard();
  } else {
    Serial.println("No data entered! Enter NAME and ID first.");
  }
  
  // Halt PICC and stop crypto
  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
  
  delay(2000);
}

void handleSerialInput() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    
    if (input.startsWith("NAME:")) {
      inputName = input.substring(5);
      inputName.trim();
      updateCardData(inputName, inputRegId);
      Serial.println("Name set to: " + inputName);
    }
    else if (input.startsWith("ID:")) {
      inputRegId = input.substring(3);
      inputRegId.trim();
      updateCardData(inputName, inputRegId);
      Serial.println("ID set to: " + inputRegId);
    }
    else if (input.equals("WRITE")) {
      if (dataEntered) {
        Serial.println("Data ready - scan card to write");
      } else {
        Serial.println("Enter NAME and ID first!");
      }
    }
    else if (input.equals("CLEAR")) {
      inputName = "";
      inputRegId = "";
      dataEntered = false;
      memset(nameData, ' ', 16);
      memset(regIdData, ' ', 16);
      Serial.println("Data cleared");
    }
    else if (input.equals("STATUS")) {
      showStatus();
    }
    else if (input.equals("HELP")) {
      showHelp();
    }
    else if (input.equals("TEST")) {
      testCard();
    }
    else if (input.length() > 0) {
      Serial.println("Unknown command. Use: NAME:, ID:, WRITE, CLEAR, STATUS, HELP, TEST");
    }
  }
}

void writeToCard() {
  Serial.println("\nStarting write process...");
  
  // Write Name to Block
  Serial.println("Writing Name...");
  if (!WriteDataToBlock(nameBlock, nameData)) {
    Serial.println("Failed to write name!");
    return;
  }
  
  // Write ID to Block
  Serial.println("Writing ID...");
  if (!WriteDataToBlock(regIdBlock, regIdData)) {
    Serial.println("Failed to write ID!");
    return;
  }
  
  Serial.println("\n Write completed - verifying data...");
  
  // Verify written data
  bool success = verifyWrittenData();
  
  if (success) {
    Serial.println("\n Card configuration completed successfully!");
    Serial.println("==========================================");
  } else {
    Serial.println("\n Card verification failed!");
  }
}

bool WriteDataToBlock(int blockNum, byte blockData[]) {
  // Authenticate
  status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, blockNum, &key, &(mfrc522.uid));
  if (status != MFRC522::STATUS_OK) {
    Serial.print(" Auth failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return false;
  }
  
  // Write data
  status = mfrc522.MIFARE_Write(blockNum, blockData, 16);
  if (status != MFRC522::STATUS_OK) {
    Serial.print(" Write failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return false;
  }
  
  Serial.println(" Write successful");
  return true;
}

bool ReadDataFromBlock(int blockNum, byte readBlockData[]) {
  // Authenticate
  status = mfrc522.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, blockNum, &key, &(mfrc522.uid));
  if (status != MFRC522::STATUS_OK) {
    Serial.print(" Read auth failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return false;
  }
  
  // Read data
  byte size = bufferLen;
  status = mfrc522.MIFARE_Read(blockNum, readBlockData, &size);
  if (status != MFRC522::STATUS_OK) {
    Serial.print(" Read failed: ");
    Serial.println(mfrc522.GetStatusCodeName(status));
    return false;
  }
  
  Serial.println(" Read successful");
  return true;
}

bool verifyWrittenData() {
  bool nameOK = false;
  bool idOK = false;
  
  // Verify name
  Serial.println("Verifying name...");
  if (ReadDataFromBlock(nameBlock, readBlockData)) {
    nameOK = true;
    Serial.print("Name: ");
    for (int j = 0; j < 16; j++) {
      Serial.write(readBlockData[j]);
    }
    Serial.println();
  }
  
  // Verify ID
  Serial.println("Verifying ID...");
  if (ReadDataFromBlock(regIdBlock, readBlockData)) {
    idOK = true;
    Serial.print("ID: ");
    for (int j = 0; j < 16; j++) {
      Serial.write(readBlockData[j]);
    }
    Serial.println();
  }
  
  return (nameOK && idOK);
}

void testCard() {
  Serial.println("\n=== Testing Card Communication ===");
  
  // Test reading a known block (block 1 is usually safe)
  Serial.println("Testing read from block 1...");
  if (ReadDataFromBlock(1, readBlockData)) {
    Serial.println("✓ Basic communication OK");
    Serial.print("Block 1 data: ");
    for (int j = 0; j < 16; j++) {
      if (readBlockData[j] < 0x10) Serial.print("0");
      Serial.print(readBlockData[j], HEX);
      Serial.print(" ");
    }
    Serial.println();
  } else {
    Serial.println(" Basic communication failed");
  }
  Serial.println("=================================\n");
}

void updateCardData(String newName, String newRegId) {
  // Clear existing data
  memset(nameData, ' ', 16);
  memset(regIdData, ' ', 16);
  
  // Copy new name (max 16 characters)
  int nameLen = min((int)newName.length(), 16);
  for (int i = 0; i < nameLen; i++) {
    nameData[i] = newName[i];
  }
  
  // Copy new regId (max 16 characters)
  int regIdLen = min((int)newRegId.length(), 16);
  for (int i = 0; i < regIdLen; i++) {
    regIdData[i] = newRegId[i];
  }
  
  // Check if both fields are filled
  dataEntered = (!newName.equals("") && !newRegId.equals(""));
  
  if (dataEntered) {
    Serial.println("✓ Data ready for writing!");
    Serial.println("Name: " + newName);
    Serial.println("ID: " + newRegId);
  }
}

void showStatus() {
  Serial.println("\n=== Current Status ===");
  Serial.println("Name: " + (inputName.length() > 0 ? inputName : "[Not set]"));
  Serial.println("ID: " + (inputRegId.length() > 0 ? inputRegId : "[Not set]"));
  Serial.println("Data ready: " + String(dataEntered ? "YES" : "NO"));
  Serial.println("=====================\n");
}

void showHelp() {
  Serial.println("\n=== Commands ===");
  Serial.println("NAME:John Doe  - Set name");
  Serial.println("ID:EMP001      - Set ID"); 
  Serial.println("WRITE          - Confirm ready");
  Serial.println("CLEAR          - Clear data");
  Serial.println("STATUS         - Show status");
  Serial.println("TEST           - Test card comms");
  Serial.println("HELP           - This help");
  Serial.println("================\n");
}
