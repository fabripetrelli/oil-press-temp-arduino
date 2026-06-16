#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "app_state.h"
#include "bitmaps.h"

bool initDisplay() {
  const uint8_t addresses[] = {0x3C, 0x3D};

  for (uint8_t i = 0; i < sizeof(addresses); i++) {
    if (display.begin(SSD1306_SWITCHCAPVCC, addresses[i])) {
      Serial.print(F("OLED initialized at I2C address 0x"));
      Serial.println(addresses[i], HEX);
      return true;
    }
  }

  Serial.println(F("OLED init failed at 0x3C and 0x3D"));
  return false;
}

void renderDisplay() {
  display.clearDisplay();
  display.drawRect(0, 0, 128, 18, WHITE);
  display.drawRect(0, 17, 128, 47, WHITE);
  display.drawLine(63, 17, 63, 63, WHITE);

  display.setTextColor(WHITE);

  display.setTextSize(1);
  display.setCursor(3, 6);
  display.print("TEMP");

  char tempBuf[8];
  dtostrf(dispValues[0], 0, 0, tempBuf);
  char *tempText = tempBuf;
  while (*tempText == ' ') {
    tempText++;
  }

  display.setTextSize(2);
  bool highlightTemp = (dispValues[0] > 120 || dispValues[0] < 90);
  int16_t tempX1, tempY1;
  uint16_t tempW, tempH;
  display.getTextBounds(tempText, 0, 0, &tempX1, &tempY1, &tempW, &tempH);
  int16_t tempX = (63 - tempW) / 2;
  display.setCursor(tempX, 30);
  if (highlightTemp) {
    display.setTextColor(BLACK);
    display.fillRect(0, 20, 63, 31, WHITE);
    display.print(tempText);
  } else {
    display.setTextColor(WHITE);
    display.print(tempText);
  }

  display.setTextColor(highlightTemp ? BLACK : WHITE);
  display.setTextSize(1);
  display.setCursor(48, 35);
  display.print((char)247);
  display.print("C");

  if (dispValues[0] > maxTemp) maxTemp = dispValues[0];
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(2, 54);
  display.print("max:");
  display.setCursor(26, 54);
  display.print(maxTemp, 0);

  display.setTextSize(1);
  display.setCursor(68, 6);
  display.print("PRESS");

  display.setTextSize(2);
  display.setCursor(69,30);
  if ((dispValues[1] - PresCorr) < 0.1) {
    display.print(0.0, 1);
  } else {
    display.print(dispValues[1] - PresCorr, 1);
  }

  display.setTextSize(1);
  display.setCursor(106, 34);
  display.print("Bar");

  if (dispValues[1] > maxPres) maxPres = dispValues[1];
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(65, 54);
  display.print("max:");
  display.setCursor(89, 54);
  display.print(maxPres - PresCorr, 1);
}
