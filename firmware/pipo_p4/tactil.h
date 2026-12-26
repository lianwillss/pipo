// =====================================================================
//  TÁCTIL GT911 (I2C). Tocar la pantalla hace lo mismo que el botón BOOT.
// =====================================================================
#pragma once
#include <Wire.h>

uint8_t tactilDir = 0;          // dirección I2C (0 = no se encontró)
bool tactilDedo = false;
int tactilX = 0, tactilY = 0;   // dónde está el dedo (0 a 479, 0 a 799)

bool tactilLeer(uint16_t reg, uint8_t* datos, size_t n) {
  Wire.beginTransmission(tactilDir);
  Wire.write(reg >> 8);
  Wire.write(reg & 0xFF);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(tactilDir, n) != n) return false;
  return Wire.readBytes(datos, n) == n;
}

void tactilIniciar() {
  pinMode(PIN_TOUCH_RST, OUTPUT);
  digitalWrite(PIN_TOUCH_RST, LOW);
  delay(10);
  digitalWrite(PIN_TOUCH_RST, HIGH);
  delay(50);
  Wire.begin(PIN_TOUCH_SDA, PIN_TOUCH_SCL, 100000);  // 100 kHz: lo que usa el fabricante
  for (int intento = 0; intento < 10 && !tactilDir; intento++) {
    for (uint8_t dir : {0x5D, 0x14}) {
      Wire.beginTransmission(dir);
      if (Wire.endTransmission() == 0) { tactilDir = dir; break; }
    }
    if (!tactilDir) delay(30);                       // recién reiniciado puede tardar en contestar
  }
  if (tactilDir) Serial.printf("Tactil GT911 en 0x%02X\n", tactilDir);
  else           Serial.println("No responde el tactil GT911 (revisa los pines en config.h)");
}

// true mientras hay un dedo apoyado en la pantalla
bool tactilApretado() {
  uint8_t estado;
  if (!tactilDir || !tactilLeer(0x814E, &estado, 1) || !(estado & 0x80)) return tactilDedo;  // sin datos nuevos
  bool dedo = (estado & 0x0F) > 0;
  uint8_t p[4];
  if (dedo && tactilLeer(0x8150, p, 4)) {
    tactilX = p[0] | p[1] << 8;
    tactilY = p[2] | p[3] << 8;
    if (!tactilDedo) Serial.printf("Toque en x=%d y=%d\n", tactilX, tactilY);
  }
  tactilDedo = dedo;
  Wire.beginTransmission(tactilDir);             // avisar al GT911 que ya se leyó
  Wire.write(0x81);
  Wire.write(0x4E);
  Wire.write((uint8_t)0);
  Wire.endTransmission();
  return tactilDedo;
}
