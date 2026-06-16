#pragma once

#include <Arduino.h>
#include <Adafruit_SSD1306.h>

constexpr int SCREEN_WIDTH = 128;
constexpr int SCREEN_HEIGHT = 64;

extern unsigned long timer[5];
extern unsigned long ch[3];
extern unsigned long ch2[3];
extern unsigned long faktor[1];
extern byte last_channel[1];
extern int input[3];
extern int pulse;
extern double dispValues[3];
extern float maxTemp;
extern float maxPres;
extern float PresCorr;
extern Adafruit_SSD1306 display;

bool initDisplay();
void renderDisplay();
