
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// LCD configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Servo configuration
Servo myservo;

const int SERVO_PIN = 9;
const int GATE_OPEN = 0;
const int GATE_CLOSED = 100;

// Gate timing
bool gateIsOpen = false;
unsigned long gateOpenTime = 0;
const unsigned long gateDuration = 2000;

// Events shared with Person 1
extern int Slot;
extern bool entryAccepted;
extern bool exitDetected;

void initializeDisplayAndGate() {
    lcd.init();
    lcd.backlight();

    myservo.attach(SERVO_PIN);
    myservo.write(GATE_CLOSED);

    lcd.setCursor(0, 0);
    lcd.print("ARDUINO PARKING");

    lcd.setCursor(0, 1);
    lcd.print("SYSTEM READY");

    delay(2000);
    lcd.clear();
}

void openGate() {
    myservo.write(GATE_OPEN);
    gateIsOpen = true;
    gateOpenTime = millis();
}

void closeGate() {
    myservo.write(GATE_CLOSED);
    gateIsOpen = false;
}

void updateLCD() {
    lcd.setCursor(0, 0);

    if (Slot == 0) {
        lcd.print("PARKING FULL    ");
        lcd.setCursor(0, 1);
        lcd.print("Slots Left: 0   ");
    } else {
        lcd.print("WELCOME!        ");
        lcd.setCursor(0, 1);
        lcd.print("Slots Left: ");
        lcd.print(Slot);
        lcd.print("   ");
    }
}

void controlParkingSystem() {

    // Open gate for an accepted entry or exit
    if (entryAccepted || exitDetected) {
        openGate();

        entryAccepted = false;
        exitDetected = false;
    }

    // Close gate after 2 seconds
    if (gateIsOpen &&
        millis() - gateOpenTime >= gateDuration) {
        closeGate();
    }

    // Update parking information
    updateLCD();
}
