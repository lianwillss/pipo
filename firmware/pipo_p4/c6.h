// =====================================================================
//  EL CHIP WIFI (ESP32-C6) tiene su propio programa. Si es más viejo que
//  el que PIPO trae adentro (c6_firmware.h), se lo graba: sin internet.
// =====================================================================
#pragma once
#include "esp32-hal-hosted.h"
#include "esp_hosted_transport_config.h"
#include "c6_firmware.h"

extern Preferences prefs;                          // está en juego.h

// El enlace con el C6 va a 20 MHz: a 40 (lo normal) no es fiable en todas las pantallas.
// Funciona porque se compila con -Wl,--wrap=esp_hosted_sdio_set_config (ver AGENTS.md).
extern "C" esp_err_t __real_esp_hosted_sdio_set_config(struct esp_hosted_sdio_config* conf);
extern "C" esp_err_t __wrap_esp_hosted_sdio_set_config(struct esp_hosted_sdio_config* conf) {
  conf->clock_freq_khz = 20000;
  return __real_esp_hosted_sdio_set_config(conf);
}

void avisoC6(int porcentaje) {
  char avance[8];
  snprintf(avance, sizeof(avance), "%d%%", porcentaje);
  spr.fillScreen(COLOR_FONDO);
  estiloTexto(&fonts::Font4, 1, COLOR_OJO);
  spr.drawString("Actualizando WiFi", ANCHO / 2, 90);
  spr.drawString(avance, ANCHO / 2, 130);
  estiloTexto(&fonts::Font2, 1, rgb(200, 200, 210));
  spr.drawString("No me desenchufes", ANCHO / 2, 175);
  mostrar();
}

// true = quedó grabado (hay que reiniciar)
bool grabarC6() {
  static uint8_t trozo[2048];
  if (!hostedBeginUpdate()) return false;
  int avisado = -1;
  for (uint32_t p = 0; p < sizeof(C6_FIRMWARE); p += sizeof(trozo)) {
    uint32_t n = sizeof(C6_FIRMWARE) - p;
    if (n > sizeof(trozo)) n = sizeof(trozo);
    int porcentaje = p * 100 / sizeof(C6_FIRMWARE);
    if (porcentaje / 5 != avisado) { avisado = porcentaje / 5; avisoC6(porcentaje); }
    memcpy(trozo, C6_FIRMWARE + p, n);
    if (!hostedWriteUpdate(trozo, n)) return false;
  }
  return hostedEndUpdate() && hostedActivateUpdate();
}

void actualizarC6() {
  if (!hostedIsInitialized()) { Serial.println("El ESP32-C6 (WiFi) no responde."); return; }
  uint32_t mayor, menor, parche;
  hostedGetSlaveVersion(&mayor, &menor, &parche);
  if ((mayor << 16 | menor << 8 | parche) >= C6_VERSION) {            // ya está al día
    if (prefs.isKey("c6")) prefs.remove("c6");
    return;
  }
  int intentos = prefs.getInt("c6", 0);
  if (intentos >= 2) return;                       // ya falló dos veces: arrancar igual
  prefs.putInt("c6", intentos + 1);
  if (grabarC6()) ESP.restart();
  Serial.println("No se pudo actualizar el ESP32-C6. Sigo con el que tiene.");
}
