/*
 * Simple RFID + PIN door lock
 *
 * 1. Scan your card.
 * 2. If the card is correct, type the 4-digit PIN and press #.
 * 3. Correct PIN  -> servo opens the lock for 5 seconds (green LED).
 *    Wrong card or PIN -> red LED and buzzer.
 *
 * Libraries: only MFRC522 (Keypad is read without a library).
 *
 * To find your card's ID: open Tools > Serial Monitor (9600 baud)
 * and scan the card. Copy the 4 numbers into myCard[] below.
 */

#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

// ----- Change these -----
byte myCard[4] = {0x57, 0xA, 0x38, 0x6};   // your card ID
String myPin = "2007";                       // your PIN

// ----- Pins -----
#define GREEN_LED A4
#define RED_LED   A5      // red LED + buzzer
#define SERVO_PIN A3

#define DATA_PIN  A0      // 74HC595 pin 14
#define CLOCK_PIN A1      // 74HC595 pin 11
#define LATCH_PIN A2      // 74HC595 pin 12

MFRC522 rfid(10, 9);      // SDA (SS) = D10, RST = D9
Servo lockServo;

// ----- Keypad (only 3 columns used, no library needed) -----
char keys[4][3] = {
  {'1', '2', '3'},
  {'4', '5', '6'},
  {'7', '8', '9'},
  {'*', '0', '#'}
};
byte rowPins[4] = {8, 7, 6, 5};
byte colPins[3] = {4, 3, 2};

// Check every key once. Returns the key pressed, or 0 if none.
char getKey() {
  for (int r = 0; r < 4; r++) {
    digitalWrite(rowPins[r], LOW);           // switch on one row
    for (int c = 0; c < 3; c++) {
      if (digitalRead(colPins[c]) == LOW) {  // key in this row is pressed
        char key = keys[r][c];
        while (digitalRead(colPins[c]) == LOW) { }   // wait for release
        delay(50);                           // ignore button bounce
        digitalWrite(rowPins[r], HIGH);
        return key;
      }
    }
    digitalWrite(rowPins[r], HIGH);          // switch the row off again
  }
  return 0;
}


// ===================== LCD (through 74HC595) =====================
// 595 outputs: Q1 = RS, Q3 = E, Q4-Q7 = D4-D7

void sendToLCD(byte half, bool isText) {
  byte data = half << 4;            // put the 4 data bits on Q4-Q7
  if (isText) data = data | 0x02;   // RS on Q1

  digitalWrite(LATCH_PIN, LOW);
  shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, data | 0x08);   // E high (Q3)
  digitalWrite(LATCH_PIN, HIGH);

  digitalWrite(LATCH_PIN, LOW);
  shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, data);          // E low
  digitalWrite(LATCH_PIN, HIGH);
  delay(1);
}

void lcdByte(byte value, bool isText) {
  sendToLCD(value >> 4, isText);    // first half
  sendToLCD(value & 0x0F, isText);  // second half
}

void lcdStart() {
  delay(50);
  sendToLCD(0x03, false); delay(5);
  sendToLCD(0x03, false); delay(1);
  sendToLCD(0x03, false);
  sendToLCD(0x02, false);   // 4-bit mode
  lcdByte(0x28, false);     // 2 lines
  lcdByte(0x0C, false);     // display on
  lcdByte(0x01, false);     // clear
  delay(2);
}

// Show two lines of text on the LCD
void lcdShow(String line1, String line2) {
  lcdByte(0x01, false);     // clear screen
  delay(2);
  for (int i = 0; i < line1.length(); i++) lcdByte(line1[i], true);
  lcdByte(0xC0, false);     // go to second line
  for (int i = 0; i < line2.length(); i++) lcdByte(line2[i], true);
}


// ===================== Helpers =====================

void accessGranted() {
  lcdShow("Access granted", "Door open");
  digitalWrite(GREEN_LED, HIGH);
  lockServo.write(90);      // unlock
  delay(5000);
  lockServo.write(0);       // lock again
  digitalWrite(GREEN_LED, LOW);
}

void accessDenied(String reason) {
  lcdShow("Access denied", reason);
  digitalWrite(RED_LED, HIGH);   // red LED + buzzer on
  delay(2000);
  digitalWrite(RED_LED, LOW);
}

// Returns true if the scanned card matches myCard
bool isMyCard() {
  for (int i = 0; i < 4; i++) {
    if (rfid.uid.uidByte[i] != myCard[i]) return false;
  }
  return true;
}

// Wait for the user to type a PIN and press #
String readPin() {
  String pin = "";
  lcdShow("Enter PIN:", "");
  while (true) {
    char key = getKey();
    if (key == '#') return pin;           // done
    if (key == '*') {                     // clear
      pin = "";
      lcdShow("Enter PIN:", "");
    } else if (key) {                     // a digit
      pin = pin + key;
      lcdByte('*', true);                 // show * for each digit
    }
  }
}


// ===================== Main program =====================

void setup() {
  Serial.begin(9600);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(DATA_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);

  for (int r = 0; r < 4; r++) {        // keypad rows: outputs, off (HIGH)
    pinMode(rowPins[r], OUTPUT);
    digitalWrite(rowPins[r], HIGH);
  }
  for (int c = 0; c < 3; c++) {        // keypad columns: inputs with pull-ups
    pinMode(colPins[c], INPUT_PULLUP);
  }

  SPI.begin();
  rfid.PCD_Init();
  lockServo.attach(SERVO_PIN);
  lockServo.write(0);       // start locked
  lcdStart();
}

void loop() {
  lcdShow("Door locked", "Scan your card");

  // Wait until a card is scanned
  while (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) { }

  // Print the card ID (use this to set myCard)
  Serial.print("Card ID: ");
  for (int i = 0; i < 4; i++) {
    Serial.print("0x");
    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");
  }
  Serial.println();

  bool cardOk = isMyCard();
  rfid.PICC_HaltA();

  if (!cardOk) {
    accessDenied("Wrong card");
    return;
  }

  String pin = readPin();
  if (pin == myPin) {
    accessGranted();
  } else {
    accessDenied("Wrong PIN");
  }
}