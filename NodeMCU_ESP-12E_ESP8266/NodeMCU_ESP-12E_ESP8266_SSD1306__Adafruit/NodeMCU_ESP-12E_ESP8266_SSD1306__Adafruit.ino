#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
// Include Wire library for I2C communication
#include <Wire.h>

// Board included I/O
#define ONBOARD_BUTTON D3
#define ONBOARD_LED_REV D4
// Create instance of Adafruit SSD1306 library
#define SERIAL_BAUD 115200     // Baud rate
#define OLED_RESET -1          // Reset pin (or -1 if sharing Arduino reset pin)
#define SDA_PIN 12             // SDA pin
#define SCL_PIN 14             // SCL pin
#define OLED_I2C_ADDRESS 0x3C  // I2C address
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// *** INIT ***

void setup() {
  // Initialize I2C communication
  Serial.begin(SERIAL_BAUD);
  Wire.begin(SDA_PIN, SCL_PIN);
  // Initialize I/O
  pinMode(ONBOARD_BUTTON, INPUT_PULLUP);
  pinMode(ONBOARD_LED_REV, OUTPUT);
  // Initialize OLED display with I2C address
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDRESS)) {
    Serial.println(F("\n"));
    Serial.println(F("ESP8266 SSD1306 allocation FAILED"));
    for (;;)
      ;
  } else {
    Serial.println(F("\n"));
    Serial.println(F("ESP8266 SSD1306 allocation OK"));
    Serial.println(F("\n"));
    displayOnStart();
    delay(750);
  }
}

void displayOnStart() {
  display.clearDisplay();
  display.display();
  delay(250);
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setFont(NULL);
  display.setTextWrap(0);
  display.setCursor(34, 0);
  display.println("RDZsystems");
  display.display();
  delay(500);
  display.setTextWrap(0);
  display.setCursor(1, 24);
  display.println("ESP8266 SSD1306 OK");
  display.display();
}

// *** LOOP ***

void loop() {
  // TODO ...
}
