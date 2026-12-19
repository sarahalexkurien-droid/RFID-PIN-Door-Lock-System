🔐 RFID + PIN Based Smart Door Lock System

Two-Factor Authentication | Arduino Uno | Embedded Systems

Your security, doubled! 🔒

🚀 Project Overview

A smart door-locking system that combines RFID authentication and PIN verification to provide an additional layer of security.

The user must first scan a registered RFID card and then enter the correct PIN through a 4×4 keypad. Only after successful verification of both credentials does the servo motor unlock the door.

An LCD displays instructions, while LEDs and a buzzer provide access status.

✨ Key Features

- 🔑 Two-factor authentication using RFID and PIN.
- 📡 RFID card identification using RC522.
- 🔢 Masked PIN entry using a 4×4 keypad.
- 🚪 Servo-controlled automatic door locking.
- 📟 LCD display for real-time instructions.
- 🟢 Green LED indication for successful access.
- 🔴 Red LED and buzzer for denied access.
- ⚡ 74HC595 shift register for efficient LCD interfacing.
- 🛠️ Custom keypad scanning without an external keypad library.

🧰 Hardware Components

Component| Quantity
Arduino Uno| 1
RC522 RFID Module| 1
RFID Card / Key Tag| 1
4×4 Membrane Keypad| 1
16×2 LCD| 1
74HC595 Shift Register| 1
SG90 Servo Motor| 1
Green and Red LEDs| 1 each
Buzzer| 1
S8050 NPN Transistor| 1
Resistors and Potentiometer| As required
Breadboard and Jumper Wires| As required

🔌 Pin Connections

RFID RC522

RFID Pin| Arduino Pin
SDA| D10
SCK| D13
MOSI| D11
MISO| D12
RST| D9
3.3V| 3.3V
GND| GND

4×4 Keypad

Keypad Pin| Arduino Pin
R1–R4| D8, D7, D6, D5
C1–C3| D4, D3, D2

Other Connections

Component| Arduino Pin
74HC595 Data| A0
74HC595 Clock| A1
74HC595 Latch| A2
Servo Signal| A3
Green LED| A4
Red LED| A5

⚙️ Working Principle

1. The LCD prompts the user to scan an RFID card.
2. The RC522 module verifies the card's unique ID.
3. If the card is registered, the user is prompted to enter a PIN.
4. The entered PIN is masked on the LCD using asterisks.
5. If both credentials are correct, the green LED turns ON and the servo rotates 90° to unlock the door.
6. After 5 seconds, the servo returns to its original position.
7. Invalid credentials trigger the red LED and buzzer.

💻 Software and Technologies

- Microcontroller: Arduino Uno
- Programming Language: Embedded C / Arduino C++
- IDE: Arduino IDE
- Communication Protocol: SPI
- RFID Library: MFRC522
- Servo Library: Servo
- Display Interfacing: 74HC595 Shift Register

🌱 Future Improvements

- Multiple user registration using EEPROM.
- Temporary lockout after three incorrect PIN attempts.
- Wi-Fi connectivity for remote monitoring.
- Access logging and notification system.
- Integration with a solenoid door lock.

🎯 Conclusion

This project demonstrates the practical implementation of a two-factor authentication system by integrating RFID technology, keypad interfacing, LCD communication and servo motor control.

It provides hands-on experience in embedded systems development and hardware interfacing while exploring the fundamentals of smart access control.

---

👩‍💻 Developer

SARAH ALEX KURIEN

Electronics and Communication Engineering | Embedded Systems Enthusiast

⭐ Feel free to explore the repository!
