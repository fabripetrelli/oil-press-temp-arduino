#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "app_state.h"
#include "bitmaps.h"

unsigned long timer[5], ch[3], ch2[3], faktor[1];
byte last_channel[1];
int input[3];
int pulse = 0;
double dispValues[3];
float maxTemp = -40;
float maxPres = 0;
float PresCorr = 0.88;

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  PCICR |= (1 << PCIE0); // D8 pin
  PCMSK0 |= (1 << PCINT0);

  Serial.begin(9600);
  Serial.println(F("Booting..."));
  Wire.begin();

  delay(2000);
  if (!initDisplay()) {
    Serial.println(F("Check OLED wiring, power, and I2C address"));
    for (;;) {
    }
  }

  display.clearDisplay();
  display.drawBitmap(0, 0, LOGO, 128, 64, WHITE);
  display.display();
  delay(2000);
}

void loop() {
  renderDisplay();
  display.display();
}
