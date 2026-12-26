// =====================================================================
//  TÁCTIL GT911 (I2C). Qué hace cada toque: ver leerToques() en pipo_p4.ino.
//  Una tarea aparte lo lee cada 8 ms y anota en una cola cada vez que se apoya
//  o se levanta el dedo: no se pierde un toque mientras la pantalla se dibuja.
// =====================================================================
#pragma once
#include <Wire.h>

uint8_t tactilDir = 0;          // dirección I2C (0 = no se encontró)
bool tactilDedo = false;        // lo que ya se le entregó al programa
int tactilX = 0, tactilY = 0;   // dónde está el dedo (0 a 479, 0 a 799)

struct CambioTactil { bool dedo; int16_t x, y; uint32_t ms; };
QueueHandle_t colaTactil = nullptr;
volatile bool gtDedo = false;                // lo último que leyó la tarea
volatile int gtX = 0, gtY = 0;
int gtAncho = 480, gtAlto = 800;             // resolución en la que contesta el GT911
uint32_t gtVisto = 0;                        // cuándo llegó el último dato con dedo

bool tactilLeer(uint16_t reg, uint8_t* datos, size_t n) {
  Wire.beginTransmission(tactilDir);
  Wire.write(reg >> 8);
  Wire.write(reg & 0xFF);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(tactilDir, n) != n) return false;
  return Wire.readBytes(datos, n) == n;
}

void tactilCambio(bool dedo) {
  gtDedo = dedo;
  CambioTactil c = { dedo, (int16_t)gtX, (int16_t)gtY, millis() };
  xQueueSend(colaTactil, &c, 0);
}

// Una lectura del GT911
void tactilMuestrear() {
  uint8_t estado, p[4];
  if (!tactilLeer(0x814E, &estado, 1) || !(estado & 0x80)) {     // sin datos nuevos
    if (gtDedo && millis() - gtVisto > 150) tactilCambio(false); // se perdió el aviso de que soltó
    return;
  }
  if (!(estado & 0x0F)) {
    if (gtDedo) tactilCambio(false);
  } else if (tactilLeer(0x8150, p, 4)) {
    gtX = constrain((p[0] | p[1] << 8) * 480 / gtAncho, 0, 479);
    gtY = constrain((p[2] | p[3] << 8) * 800 / gtAlto, 0, 799);
    gtVisto = millis();
    if (!gtDedo) tactilCambio(true);
  }
  Wire.beginTransmission(tactilDir);             // avisar al GT911 que ya se leyó
  Wire.write(0x81);
  Wire.write(0x4E);
  Wire.write((uint8_t)0);
  Wire.endTransmission();
}

void tareaTactil(void*) {
  for (;;) {
    tactilMuestrear();
    vTaskDelay(pdMS_TO_TICKS(8));
  }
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
  if (!tactilDir) {
    Serial.println("No responde el tactil GT911 (revisa los pines en config.h)");
    return;
  }
  uint8_t r[4];                                      // por si no contesta en 480x800
  if (tactilLeer(0x8048, r, 4) && (r[0] | r[1]) && (r[2] | r[3])) {
    gtAncho = r[0] | r[1] << 8;
    gtAlto  = r[2] | r[3] << 8;
  }
  Serial.printf("Tactil GT911 en 0x%02X (%dx%d)\n", tactilDir, gtAncho, gtAlto);
  colaTactil = xQueueCreate(8, sizeof(CambioTactil));
  xTaskCreatePinnedToCore(tareaTactil, "tactil", 4096, NULL, 2, NULL, 0);
}

// true mientras hay un dedo apoyado. Entrega los apoyos y levantadas de a uno y en orden.
bool tactilApretado() {
  CambioTactil c;
  while (colaTactil && xQueueReceive(colaTactil, &c, 0) == pdTRUE) {
    if (millis() - c.ms > 1000) {                    // se tocó mientras el programa estaba ocupado
      tactilDedo = c.dedo && gtDedo;
      continue;
    }
    tactilDedo = c.dedo;
    tactilX = c.x;
    tactilY = c.y;
    if (c.dedo) Serial.printf("Toque en x=%d y=%d\n", tactilX, tactilY);
    return tactilDedo;
  }
  if (!gtDedo) tactilDedo = false;                   // por si la cola se llenó y perdió el aviso
  if (tactilDedo) { tactilX = gtX; tactilY = gtY; }  // el dedo se está moviendo
  return tactilDedo;
}
