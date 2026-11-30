#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Keypad.h>
// This public copy is an isolated input and indicator bench demo.
void showDefaultScreen();

// --- Pin Definitions ---
const int ledPin = 15;
const int buzzerPin = 2;
#define RST_PIN 4
#define SS_PIN 5
MFRC522 rfid(SS_PIN, RST_PIN);

LiquidCrystal_I2C lcd(0x27, 16, 2); 

const byte ROWS = 4; 
const byte COLS = 3; 
char keys[ROWS][COLS] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};
byte rowPins[ROWS] = {13, 12, 14, 27}; 
byte colPins[COLS] = {26, 25, 33}; 
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

const String demoTagUID = "";   // Optional isolated test tag only.
const String demoPIN = "";      // Optional four-character lab test value.
String enteredPIN = "";
bool isEnteringPIN = false;


void setup() {
  Serial.begin(115200);      
  
  Serial.println("\n=========================================");
  Serial.println("[BOOT] Initializing SMB Robotics System...");
  
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  digitalWrite(buzzerPin, LOW);


  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0); lcd.print("Connecting WiFi");
  lcd.setCursor(0, 1); lcd.print("Please wait...");
  
  SPI.begin();
  rfid.PCD_Init();
  Serial.println("[OK] RFID RC522 active.");

  
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("Security System");
  lcd.setCursor(0, 1); lcd.print("Activated");
  delay(1500);
  
  Serial.println("[BOOT] System Boot Complete. Entering Idle Mode.");
  Serial.println("=========================================\n");
  showDefaultScreen();
}

void showDefaultScreen() {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print("Scan Card or");
  lcd.setCursor(0, 1); lcd.print("Enter Password");
  enteredPIN = "";
  isEnteringPIN = false;
}


void triggerAccessGranted(String method) {
  Serial.println("\n[RESULT] ---> ACCESS GRANTED (" + method + ")");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Authorized!");
  
  digitalWrite(buzzerPin, HIGH);
  delay(200);
  digitalWrite(buzzerPin, LOW);
  
  digitalWrite(ledPin, HIGH);
  delay(800);
  digitalWrite(ledPin, LOW);
  
  showDefaultScreen();
}

void triggerAccessDenied(String method) {
  Serial.println("\n[RESULT] ---> ACCESS DENIED (" + method + ")");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Unauthorized!");
  
  Serial.println("Bench alert event recorded locally.");
  
  Serial.println("[ACTION] Executing Penalty Alarm Sequence...");
  for(int j=0; j<5; j++) {
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(ledPin, HIGH);
    delay(150);
    digitalWrite(buzzerPin, LOW);
    digitalWrite(ledPin, LOW);
    delay(150);
  }
  
  delay(1500); 
  showDefaultScreen();
}

void loop() {
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    String scannedUID = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
      scannedUID += (rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
      scannedUID += String(rfid.uid.uidByte[i], HEX);
    }
    scannedUID.trim(); scannedUID.toUpperCase();
    rfid.PICC_HaltA(); 

    const bool isAuthorized = !demoTagUID.isEmpty() && scannedUID == demoTagUID;

    if (isAuthorized) triggerAccessGranted("RFID");
    else triggerAccessDenied("RFID");
  }

  char key = keypad.getKey();
  if (key) {
    if (!isEnteringPIN) {
      isEnteringPIN = true;
      lcd.clear();
      lcd.setCursor(0, 0); lcd.print("Enter Password:");
      lcd.setCursor(0, 1);
    }
    
    lcd.print("*"); 
    enteredPIN += key;

    if (enteredPIN.length() == 4) {
      Serial.println("\n[EVENT] PIN Entered.");
      delay(300); 
      
      if (!demoPIN.isEmpty() && enteredPIN == demoPIN) triggerAccessGranted("keypad");
      else triggerAccessDenied("KEYPAD");
    }
  }
}
