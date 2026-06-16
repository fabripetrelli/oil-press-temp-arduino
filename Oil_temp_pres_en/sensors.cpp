#include <Arduino.h>

#include "app_state.h"

ISR(PCINT0_vect) {
  timer[0] = micros();

  if (last_channel[0] == 0 && PINB & B00000001) {
    last_channel[0] = 1;
    ch[pulse] = timer[0] - timer[1];
    timer[1] = timer[0];
    if (ch[pulse] < 3000) {
      pulse = 0;
    } else {
      pulse++;
    }
  } else if (last_channel[0] == 1 && !(PINB & B00000001)) {
    last_channel[0] = 0;
    input[pulse] = timer[0] - timer[1];
    if (pulse == 0) {
      dispValues[0] = ((4096.0 / ch[0]) * input[0] - 128) / 19.2 - 40;
    } else if (pulse == 1) {
      dispValues[1] = (((4096.0 / ch[1]) * input[1]) - 128) / 384.0 + 0.5;
    } else if (pulse == 2) {
      dispValues[2] = (1024.0 / ch[2]) * input[2];
      if (dispValues[2] >= 231.00 && dispValues[2] <= 281.00) {
        dispValues[2] = 1;
      }
    }
  }
}
