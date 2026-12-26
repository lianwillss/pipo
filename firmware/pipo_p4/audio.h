// =====================================================================
//  SONIDO Y MICRÓFONO: códec ES8311 (comparte el I2C del táctil) y
//  amplificador del parlante. I2S a 16 kHz mono en los dos sentidos;
//  el micrófono lo usa voz.h.
//  Registros del códec según el controlador es8311 de Espressif (esp-bsp).
// =====================================================================
#pragma once
#include <ESP_I2S.h>
#include "esp_ldo_regulator.h"

const int AUDIO_HZ = 16000;
I2SClass i2s;
bool audioOk = false;
QueueHandle_t colaSonidos = nullptr;

enum Sonido : uint8_t { SONIDO_AVISO, SONIDO_ALARMA };

// false = el códec no responde
bool codecIniciar() {
  // {registro, valor}: reinicio, reloj (esclavo, MCLK = 256 x 16 kHz), datos de 16 bits,
  // micrófono analógico (30 + 12 dB) y salida a 0 dB
  static const uint8_t AJUSTES[][2] = {
    {0x00, 0x1F}, {0x00, 0x00}, {0x00, 0x80}, {0x01, 0x3F}, {0x02, 0x00}, {0x03, 0x10},
    {0x04, 0x10}, {0x05, 0x00}, {0x06, 0x03}, {0x07, 0x00}, {0x08, 0xFF}, {0x09, 0x0C},
    {0x0A, 0x0C}, {0x0D, 0x01}, {0x0E, 0x02}, {0x12, 0x00}, {0x13, 0x10}, {0x1C, 0x6A},
    {0x37, 0x08}, {0x17, 0xC8}, {0x14, 0x1A}, {0x16, 0x02}, {0x32, 0xBF}, {0x31, 0x00},
  };
  for (const auto& a : AJUSTES) {
    Wire.beginTransmission(0x18);
    Wire.write(a[0]);
    Wire.write(a[1]);
    if (Wire.endTransmission() != 0) return false;
    if (a[0] == 0x00 && a[1] == 0x1F) delay(20);          // tras el reinicio
  }
  return true;
}

// Una nota con entrada y salida de 5 ms para que no haga "clic" (hz = 0: silencio)
void tono(float hz, int ms, int volumen) {
  int16_t buf[160];                                        // 10 ms
  int total = AUDIO_HZ / 1000 * ms, rampa = AUDIO_HZ / 200;
  for (int i = 0, n = 0; i < total; i++) {
    int borde = min(rampa, min(i, total - 1 - i));
    buf[n++] = sinf(2 * PI * hz * i / AUDIO_HZ) * volumen * borde / rampa;
    if (n == 160 || i == total - 1) { i2s.write((const uint8_t*)buf, n * 2); n = 0; }
  }
}

void tareaSonido(void*) {
  uint8_t s;
  for (;;) {
    xQueueReceive(colaSonidos, &s, portMAX_DELAY);
    digitalWrite(PIN_AMPLI, HIGH);
    tono(0, 60, 0);                                        // el amplificador tarda en encender
    if (s == SONIDO_AVISO) { tono(1319, 90, 9000); tono(1760, 160, 9000); }
    else for (int k = 0; k < 3; k++) { tono(2100, 110, 16000); tono(0, 70, 0); }
    vTaskDelay(pdMS_TO_TICKS(120));                        // que salga lo que quedó en cola
    digitalWrite(PIN_AMPLI, LOW);
  }
}

void sonar(Sonido s) {
  if (colaSonidos) xQueueSend(colaSonidos, &s, 0);         // si ya hay uno esperando, se descarta
}

void audioIniciar() {                                      // después de tactilIniciar (arranca el I2C)
  pinMode(PIN_AMPLI, OUTPUT);
  digitalWrite(PIN_AMPLI, LOW);
  // El micrófono entra por GPIO48: los pines 39 a 48 del P4 pueden alimentarse del
  // LDO VO4 (el de la microSD), así que se enciende a 3,3 V.
  static esp_ldo_channel_handle_t ldo = nullptr;
  esp_ldo_channel_config_t cfg = {};
  cfg.chan_id = 4;
  cfg.voltage_mv = 3300;
  esp_ldo_acquire_channel(&cfg, &ldo);
  i2s.setPins(PIN_I2S_BCLK, PIN_I2S_LRCK, PIN_I2S_DOUT, PIN_I2S_DIN, PIN_I2S_MCLK);
  audioOk = i2s.begin(I2S_MODE_STD, AUDIO_HZ, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO) && codecIniciar();
  if (!audioOk) { Serial.println("Audio: no responde el codec ES8311"); return; }
  colaSonidos = xQueueCreate(1, sizeof(uint8_t));
  xTaskCreatePinnedToCore(tareaSonido, "sonido", 4096, nullptr, 2, nullptr, 0);
}
