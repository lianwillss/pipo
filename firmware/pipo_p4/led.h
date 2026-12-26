// =====================================================================
//  LED RGB DE LA PLACA
// =====================================================================
#pragma once

uint8_t ledR = 0, ledG = 0, ledB = 0;
uint32_t ledUltimo = 0;
bool ledIniciado = false;

void ledPoner(uint8_t r, uint8_t g, uint8_t b) {
  if (PIN_LED_RGB < 0) return;          // placa sin LED RGB
  r = (uint16_t)r * BRILLO_LED / 255;
  g = (uint16_t)g * BRILLO_LED / 255;
  b = (uint16_t)b * BRILLO_LED / 255;
  if (ledIniciado && r == ledR && g == ledG && b == ledB) return;
  uint32_t ahora = millis();
  if (ledIniciado && ahora - ledUltimo < 30) return;   // como mucho ~30 cambios por segundo
  ledUltimo = ahora;
  ledR = r; ledG = g; ledB = b;
  ledIniciado = true;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  rgbLedWrite(PIN_LED_RGB, r, g, b);
#else
  neopixelWrite(PIN_LED_RGB, r, g, b);
#endif
}

// Color del arco iris: h va de 0 a 1
void ledArcoiris(float h) {
  h = h - floorf(h);
  float x = h * 6;
  int i = (int)x;
  uint8_t sube = (uint8_t)((x - i) * 255);
  uint8_t baja = 255 - sube;
  switch (i % 6) {
    case 0: ledPoner(255, sube, 0);   break;
    case 1: ledPoner(baja, 255, 0);   break;
    case 2: ledPoner(0, 255, sube);   break;
    case 3: ledPoner(0, baja, 255);   break;
    case 4: ledPoner(sube, 0, 255);   break;
    default: ledPoner(255, 0, baja);  break;
  }
}
