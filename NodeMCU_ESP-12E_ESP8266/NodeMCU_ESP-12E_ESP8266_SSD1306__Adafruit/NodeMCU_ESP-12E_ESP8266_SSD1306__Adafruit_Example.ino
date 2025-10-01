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
// External I/O
#define PIN_IR_SENSOR D1

// *** INIT ***

void setup() {
  // Initialize I2C communication
  Serial.begin(SERIAL_BAUD);
  Wire.begin(SDA_PIN, SCL_PIN);
  // Initialize I/O
  pinMode(ONBOARD_BUTTON, INPUT_PULLUP);
  pinMode(ONBOARD_LED_REV, OUTPUT);
  pinMode(PIN_IR_SENSOR, INPUT);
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
  menu();
}

// *** FUNC ***

// ** menu@ *
int menuOptionDefault = 1;
int menuOption = menuOptionDefault;
int menuOptionLimit = 2;

void menu() {
  switch (menuSelectedOption()) {
    case 1:
      animation();
      delay(250);
      break;
    case 2:
      irSensor();
      delay(32);
      break;
    default:
      delay(64);
      break;
  }
}

int menuSelectedOption() {
  if (isPressedOnboardButton() == 1) {
    menuOption < menuOptionLimit ? menuOption++ : menuOption = menuOptionDefault;
    delay(128);
  }
  return menuOption;
}

int isPressedOnboardButton() {
  if (digitalRead(ONBOARD_BUTTON) == LOW) {
    Serial.println("ONBOARD_BUTTON => LOW (Pressed)");
    return 1;
  } else {
    return 0;
  }
}
// * menu@ **

// ** menu@animation() *
int animationCount = 0;
bool value = true;
bool value1 = value;
bool value2 = value;
bool value3 = value;
bool value4 = value;

void animation() {
  if (animationCount >= 30 || animationCount < 0) {
    animationCount = 0;
  }
  if (animationCount < 10) {
    value1 = value;
    value2 = !value;
    value3 = !value;
    value4 = value;
  } else if (animationCount < 20) {
    value1 = !value;
    value2 = value;
    value3 = !value;
    value4 = !value;
  } else if (animationCount < 30) {
    value1 = !value;
    value2 = value;
    value3 = !value;
    value4 = value;
  }
  display.clearDisplay();
  display.fillRect(0, 0, 128, 16, 1);
  display.fillRect(1, 1, 31, 14, value1);
  display.fillRect(32, 1, 32, 14, value2);
  display.fillRect(64, 1, 32, 14, value3);
  display.fillRect(96, 1, 31, 14, value4);
  display.display();
  value = !value;
  animationCount++;
}
// * menu@animation() **

// ** menu@irSensor() *
void irSensor() {
  display.clearDisplay();
  display.fillRect(20, 20, 20, 20, 1);
  display.fillRect(21, 21, 18, 18, digitalRead(PIN_IR_SENSOR));
  display.display();
}
// * menu@irSensor() **
