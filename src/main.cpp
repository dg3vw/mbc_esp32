#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- Pin-Belegung ---
#define OLED_SDA 6
#define OLED_SCL 7

#define BTN1 1
#define BTN2 2
#define BTN3 11
#define BTN4 12
#define BTN5 13

#define LED_STATUS 5
#define LED_NETWORK 3

// --- OLED ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// --- Variablen ---
const uint8_t buttons[] = {BTN1, BTN2, BTN3, BTN4, BTN5};
const uint8_t NUM_BUTTONS = sizeof(buttons) / sizeof(buttons[0]);

unsigned long lastBlinkTime = 0;
bool ledState = false;

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("=== ESP32-S3 SuperMini Hardware-Test ===");

    // I2C auf GPIO6/7
    Wire.begin(OLED_SDA, OLED_SCL);

    // OLED initialisieren
    if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
        Serial.println("OLED init fehlgeschlagen!");
    } else {
        Serial.println("OLED OK");
        display.clearDisplay();
        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);
        display.setCursor(0, 0);
        display.println("Hardware-Test");
        display.println("Ready!");
        display.display();
    }

    // LEDs
    pinMode(LED_STATUS, OUTPUT);
    pinMode(LED_NETWORK, OUTPUT);
    digitalWrite(LED_STATUS, LOW);
    digitalWrite(LED_NETWORK, LOW);

    // Taster mit internem Pull-Up
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        pinMode(buttons[i], INPUT_PULLUP);
    }

    Serial.println("Setup abgeschlossen.");
}

void loop() {
    // Taster lesen (LOW = gedrückt bei INPUT_PULLUP)
    bool pressed[NUM_BUTTONS];
    bool anyPressed = false;

    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        pressed[i] = (digitalRead(buttons[i]) == LOW);
        if (pressed[i]) anyPressed = true;
    }

    // Serial-Ausgabe
    Serial.print("Taster: ");
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        Serial.printf("[%d:%s] ", i + 1, pressed[i] ? "ON" : "--");
    }
    Serial.println();

    // OLED aktualisieren
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("Hardware-Test");
    display.drawLine(0, 10, SCREEN_WIDTH, 10, SSD1306_WHITE);

    display.setCursor(0, 16);
    display.println("Taster:");
    for (uint8_t i = 0; i < NUM_BUTTONS; i++) {
        display.printf(" T%d: %s\n", i + 1, pressed[i] ? "GEDRUECKT" : "-");
    }

    display.setCursor(0, 56);
    display.printf("LED: %s  NET: %s", ledState ? "AN" : "AUS", anyPressed ? "AN" : "AUS");
    display.display();

    // Heartbeat LED (500ms Takt)
    unsigned long now = millis();
    if (now - lastBlinkTime >= 500) {
        lastBlinkTime = now;
        ledState = !ledState;
        digitalWrite(LED_STATUS, ledState);
    }

    // Network LED: an wenn beliebiger Taster gedrückt
    digitalWrite(LED_NETWORK, anyPressed ? HIGH : LOW);

    delay(50);
}
