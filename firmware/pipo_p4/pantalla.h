// =====================================================================
//  PANTALLA 4.3" 480x800 MIPI-DSI (ST7701S) · Guition JC4880P443C
//  PIPO sigue dibujando en 240x240 y se amplía x2 en el centro.
// =====================================================================
#pragma once

#include <lgfx/v1/platforms/esp32p4/Panel_DSI.hpp>

// Secuencia de arranque del panel (la que trae Arduino_GFX para esta pantalla).
// Formato: largo (comando + datos), comando, datos...  Un 0 termina la lista.
class Panel_JC4880 : public lgfx::Panel_DSI {
protected:
  const uint8_t* getInitParams(size_t listno) const override {
    static constexpr uint8_t pausa[] = { 0 };          // el panel sale del reset
    static constexpr uint8_t ajustes[] = {
      6, 0xFF, 0x77, 0x01, 0x00, 0x00, 0x13,
      2, 0xEF, 0x08,
      6, 0xFF, 0x77, 0x01, 0x00, 0x00, 0x10,
      3, 0xC0, 0x63, 0x00,
      3, 0xC1, 0x0D, 0x02,
      3, 0xC2, 0x10, 0x08,
      2, 0xCC, 0x10,
      17, 0xB0, 0x80, 0x09, 0x53, 0x0C, 0xD0, 0x07, 0x0C, 0x09, 0x09, 0x28, 0x06, 0xD4, 0x13, 0x69, 0x2B, 0x71,
      17, 0xB1, 0x80, 0x94, 0x5A, 0x10, 0xD3, 0x06, 0x0A, 0x08, 0x08, 0x25, 0x03, 0xD3, 0x12, 0x66, 0x6A, 0x0D,
      6, 0xFF, 0x77, 0x01, 0x00, 0x00, 0x11,
      2, 0xB0, 0x5D,
      2, 0xB1, 0x58,
      2, 0xB2, 0x87,
      2, 0xB3, 0x80,
      2, 0xB5, 0x4E,
      2, 0xB7, 0x85,
      2, 0xB8, 0x21,
      3, 0xB9, 0x10, 0x1F,
      2, 0xBB, 0x03,
      2, 0xBC, 0x00,
      2, 0xC1, 0x78,
      2, 0xC2, 0x78,
      2, 0xD0, 0x88,
      4, 0xE0, 0x00, 0x3A, 0x02,
      12, 0xE1, 0x04, 0xA0, 0x00, 0xA0, 0x05, 0xA0, 0x00, 0xA0, 0x00, 0x40, 0x40,
      14, 0xE2, 0x30, 0x00, 0x40, 0x40, 0x32, 0xA0, 0x00, 0xA0, 0x00, 0xA0, 0x00, 0xA0, 0x00,
      5, 0xE3, 0x00, 0x00, 0x33, 0x33,
      3, 0xE4, 0x44, 0x44,
      17, 0xE5, 0x09, 0x2E, 0xA0, 0xA0, 0x0B, 0x30, 0xA0, 0xA0, 0x05, 0x2A, 0xA0, 0xA0, 0x07, 0x2C, 0xA0, 0xA0,
      5, 0xE6, 0x00, 0x00, 0x33, 0x33,
      3, 0xE7, 0x44, 0x44,
      17, 0xE8, 0x08, 0x2D, 0xA0, 0xA0, 0x0A, 0x2F, 0xA0, 0xA0, 0x04, 0x29, 0xA0, 0xA0, 0x06, 0x2B, 0xA0, 0xA0,
      8, 0xEB, 0x00, 0x00, 0x4E, 0x4E, 0x00, 0x00, 0x00,
      3, 0xEC, 0x08, 0x01,
      17, 0xED, 0xB0, 0x2B, 0x98, 0xA4, 0x56, 0x7F, 0xFF, 0xFF, 0xFF, 0xFF, 0xF7, 0x65, 0x4A, 0x89, 0xB2, 0x0B,
      7, 0xEF, 0x08, 0x08, 0x08, 0x45, 0x3F, 0x54,
      6, 0xFF, 0x77, 0x01, 0x00, 0x00, 0x00,
      2, 0x11, 0x00,                                    // salir de reposo
      0 };
    static constexpr uint8_t encender[] = { 2, 0x29, 0x00, 0 };
    switch (listno) {
      case 0: return pausa;
      case 1: return ajustes;
      case 2: return encender;
      default: return nullptr;
    }
  }
  size_t getInitDelay(size_t listno) const override { return listno == 2 ? 20 : 120; }
public:
  uint8_t* linea(int y) { return _lines_buffer[y]; }    // la memoria que se ve en la pantalla
  esp_lcd_panel_handle_t manija() const { return _disp_panel_handle; }
};

class LGFX : public lgfx::LGFX_Device {
  Panel_JC4880    _panel;
  lgfx::Bus_DSI   _bus;
  lgfx::Light_PWM _light;
public:
  LGFX() {
    {
      auto cfg = _bus.config();
      cfg.lane_num       = 2;
      cfg.lane_mbps      = 500;
      cfg.ldo_chan_id    = 3;           // alimenta la salida MIPI del P4
      cfg.ldo_voltage_mv = 2500;
      _bus.config(cfg);
      _panel.setBus(&_bus);
    }
    {
      auto cfg = _panel.config();
      cfg.memory_width  = cfg.panel_width  = 480;
      cfg.memory_height = cfg.panel_height = 800;
      cfg.pin_rst       = PIN_LCD_RST;
      cfg.rgb_order     = true;         // si el rojo y el azul salen cambiados, poné false
      _panel.config(cfg);
    }
    {
      auto det = _panel.config_detail();
      det.dpi_freq_mhz      = 34;
      det.hsync_pulse_width = 12;
      det.hsync_back_porch  = 42;
      det.hsync_front_porch = 42;
      det.vsync_pulse_width = 2;
      det.vsync_back_porch  = 8;
      det.vsync_front_porch = 166;
      _panel.config_detail(det);
    }
    {
      auto cfg = _light.config();
      cfg.pin_bl      = PIN_LCD_BL;
      cfg.invert      = false;
      cfg.freq        = 5000;
      cfg.pwm_channel = 7;
      _light.config(cfg);
      _panel.setLight(&_light);
    }
    setPanel(&_panel);
  }
  uint8_t* linea(int y) { return _panel.linea(y); }
  esp_lcd_panel_handle_t manija() const { return _panel.manija(); }
};

LGFX lcd;
LGFX_Sprite spr(&lcd);   // se dibuja en memoria y se manda entero (sin parpadeo)

const int ANCHO = 240, ALTO = 240;
uint32_t msCuadro = 0;   // lo que tardó el último cuadro (se ve en la pantalla de WiFi)
uint32_t COLOR_OJO;
uint32_t COLOR_FONDO;

// La pantalla avisa cada vez que termina un refresco (60 por segundo). Si se copia justo ahí,
// nunca se ve medio cuadro viejo y medio nuevo, y la animación queda pareja.
SemaphoreHandle_t finDeRefresco;

bool IRAM_ATTR alTerminarRefresco(esp_lcd_panel_handle_t, esp_lcd_dpi_panel_event_data_t*, void*) {
  BaseType_t despertar = pdFALSE;
  xSemaphoreGiveFromISR(finDeRefresco, &despertar);
  return despertar == pdTRUE;
}

void sincronizarPantalla() {                          // después de lcd.init()
  finDeRefresco = xSemaphoreCreateBinary();
  esp_lcd_dpi_panel_event_callbacks_t avisos = {};
  avisos.on_frame_buf_complete = alTerminarRefresco;
  esp_lcd_dpi_panel_register_event_callbacks(lcd.manija(), &avisos, NULL);
}

inline void esperarRefresco() {
  xSemaphoreTake(finDeRefresco, 0);                   // uno viejo no sirve
  xSemaphoreTake(finDeRefresco, pdMS_TO_TICKS(20));   // si no llegara el aviso, sigue igual
}

uint32_t msCopia = 0;                                 // lo que tarda en copiarse a la pantalla

// Manda el dibujo a la pantalla: ampliado x2 (480x480) y centrado. Escribe directo en la
// memoria de la pantalla (cada píxel, cuatro veces): pushRotateZoom calculaba los 230.400
// de a uno. 'spr' tiene que estar en su mismo formato (RGB565 sin invertir bytes).
// refrescos = cada cuántos de la pantalla sale un cuadro (1 = 60 por segundo, 2 = 30).
inline void mostrar(int refrescos = 1) {
  const uint16_t* dibujo = (const uint16_t*)spr.getBuffer();
  if (!dibujo) return;
  while (refrescos--) esperarRefresco();
  if (lcd.getRotation()) { spr.pushRotateZoom(&lcd, lcd.width() / 2, lcd.height() / 2, 0, 2.0f, 2.0f); return; }
  uint32_t inicio = millis();
  for (int y = 0; y < ALTO; y++, dibujo += ANCHO) {
    uint32_t* arriba = (uint32_t*)lcd.linea(160 + 2 * y);     // cada elemento son dos píxeles
    uint32_t* abajo  = (uint32_t*)lcd.linea(161 + 2 * y);
    for (int x = 0; x < ANCHO; x++) arriba[x] = abajo[x] = dibujo[x] * 0x10001u;
  }
  lcd.display(0, 160, 2 * ANCHO, 2 * ALTO);           // vacía la caché para que se vea
  msCopia = millis() - inicio;
}

inline uint32_t rgb(uint8_t r, uint8_t g, uint8_t b) { return lcd.color888(r, g, b); }

// Atajo para elegir letra, tamaño, color y alineación de un texto
void estiloTexto(const lgfx::IFont* fuente, float tam, uint32_t color,
                 textdatum_t alineacion = textdatum_t::middle_center) {
  spr.setFont(fuente);
  spr.setTextSize(tam);
  spr.setTextColor(color);
  spr.setTextDatum(alineacion);
}

// Dibuja una imagen (de imagenes.h) centrada en (cx, cy)
void dibujarImagen(const Imagen& im, int cx, int cy) {
  spr.drawPng(im.datos, im.largo, cx - im.ancho / 2, cy - im.alto / 2);
}
