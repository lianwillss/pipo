// =====================================================================
//  PANTALLA 4.3" 480x800 MIPI-DSI (ST7701S) · Guition JC4880P443C
//  PIPO sigue dibujando en 240x240 y se amplía x2 en el centro; las franjas de
//  arriba y abajo son la barra y el menú (interfaz.h).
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
bool repintarTodo = true;                             // algo pisó la zona del dibujo: copiar todo

// Resumen de una fila del dibujo: si es igual al de la vez anterior, la fila no se copia
inline uint32_t huella(const uint32_t* fila) {
  uint32_t h = 2166136261u;
  for (int i = 0; i < ANCHO / 2; i++) { h = (h ^ fila[i]) * 16777619u; h ^= h >> 15; }
  return h;
}

// Manda el dibujo a la pantalla: ampliado x2 (480x480) y centrado. Escribe directo en la
// memoria de la pantalla (cada píxel, cuatro veces): pushRotateZoom calculaba los 230.400
// de a uno. 'spr' tiene que estar en su mismo formato (RGB565 sin invertir bytes).
// Solo se copian las filas que cambiaron desde el cuadro anterior.
// refrescos = cada cuántos de la pantalla sale un cuadro (1 = 60 por segundo, 2 = 30).
inline void mostrar(int refrescos = 1) {
  const uint16_t* dibujo = (const uint16_t*)spr.getBuffer();
  if (!dibujo) return;
  while (refrescos--) esperarRefresco();
  if (lcd.getRotation()) { spr.pushRotateZoom(&lcd, lcd.width() / 2, lcd.height() / 2, 0, 2.0f, 2.0f); return; }
  uint32_t inicio = millis();
  static uint32_t huellas[ALTO];
  int primera = ALTO, ultima = -1;                    // filas que cambiaron
  for (int y = 0; y < ALTO; y++, dibujo += ANCHO) {
    uint32_t h = huella((const uint32_t*)dibujo);
    if (h == huellas[y] && !repintarTodo) continue;
    huellas[y] = h;
    uint32_t* arriba = (uint32_t*)lcd.linea(160 + 2 * y);     // cada elemento son dos píxeles
    uint32_t* abajo  = (uint32_t*)lcd.linea(161 + 2 * y);
    for (int x = 0; x < ANCHO; x++) arriba[x] = abajo[x] = dibujo[x] * 0x10001u;
    if (y < primera) primera = y;
    ultima = y;
  }
  repintarTodo = false;
  if (ultima >= primera)                              // vacía la caché para que se vea
    lcd.display(0, 160 + 2 * primera, 2 * ANCHO, 2 * (ultima - primera + 1));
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

// Mezcla dos colores (0xRRGGBB): t = 0 da 'a', t = 1 da 'b'
inline uint32_t mezclar(uint32_t a, uint32_t b, float t) {
  uint8_t c[3];
  for (int i = 0; i < 3; i++) {
    int x = a >> (16 - 8 * i) & 255, y = b >> (16 - 8 * i) & 255;
    c[i] = x + (y - x) * t;
  }
  return rgb(c[0], c[1], c[2]);
}

// Números de trazo redondeado (reloj, temporizador y puntos). Cada uno es una línea en una
// caja de 100x100: pares x, y; -1 empieza otro trazo y -2 termina.
const int8_t N0[] = { 0,30, 2,22, 7,15, 15,9, 25,4, 37,1, 50,0, 63,1, 75,4, 85,9, 93,15, 98,22,
  100,30, 100,70, 98,78, 93,85, 85,91, 75,96, 63,99, 50,100, 37,99, 25,96, 15,91, 7,85, 2,78, 0,70,
  0,30, -2 };
const int8_t N1[] = { 18,20, 62,0, 62,100, -2 };
const int8_t N2[] = { 3,22, 7,15, 14,9, 23,5, 35,1, 47,0, 60,1, 72,3, 83,7, 91,13, 96,19, 98,27,
  96,34, 92,40, 0,100, 100,100, -2 };
const int8_t N3[] = { 6,14, 12,9, 21,4, 32,1, 43,0, 55,1, 66,3, 76,6, 83,12, 88,18, 90,24, 89,31,
  85,37, 78,42, 68,47, 58,49, 46,50, -1, 46,46, 60,47, 72,50, 83,54, 92,60, 97,67, 98,74, 96,81,
  90,88, 81,93, 70,97, 56,99, 43,100, 29,99, 17,95, 6,90, 0,84, -2 };
const int8_t N4[] = { 76,100, 76,0, 0,70, 100,70, -2 };
const int8_t N5[] = { 92,0, 13,0, 7,48, 17,45, 28,40, 41,38, 55,38, 68,40, 79,45, 89,50, 95,57,
  99,65, 98,74, 95,81, 88,88, 78,94, 66,98, 53,100, 40,100, 27,97, 15,93, 6,87, -2 };
const int8_t N6[] = { 81,12, 69,4, 55,0, 42,1, 29,7, 18,18, 9,32, 4,48, 2,66, 2,70, -1, 98,70,
  96,78, 92,85, 84,91, 74,96, 62,99, 50,100, 38,99, 26,96, 16,91, 8,85, 4,78, 2,70, 4,62, 8,55,
  16,49, 26,44, 38,41, 50,40, 62,41, 74,44, 84,49, 92,55, 96,62, 98,70, -2 };
const int8_t N7[] = { 0,0, 100,0, 36,100, -2 };
const int8_t N8[] = { 91,25, 90,31, 86,38, 79,43, 70,47, 61,49, 50,50, 39,49, 30,47, 21,43, 14,38,
  10,31, 9,25, 10,19, 14,12, 21,7, 29,3, 39,1, 50,0, 61,1, 70,3, 79,7, 86,12, 90,19, 91,25, -1,
  100,73, 98,80, 93,86, 85,92, 75,96, 63,99, 50,100, 37,99, 25,96, 15,92, 7,86, 2,80, 0,73, 2,66,
  7,60, 15,54, 25,50, 37,47, 50,46, 63,47, 75,50, 85,54, 93,59, 98,66, 100,73, -2 };
const int8_t N9[] = { 19,88, 31,96, 45,100, 58,99, 71,93, 82,82, 91,68, 96,52, 98,34, 98,30, -1,
  2,30, 4,22, 8,15, 16,9, 26,4, 38,1, 50,0, 62,1, 74,4, 84,9, 92,15, 96,22, 98,30, 96,38, 92,45,
  84,51, 74,56, 62,59, 50,60, 38,59, 26,56, 16,51, 8,45, 4,38, 2,30, -2 };
const int8_t* const NUMEROS[10] = { N0, N1, N2, N3, N4, N5, N6, N7, N8, N9 };

// Escribe dígitos y ':' centrados en (cx, cy), de 'alto' píxeles y trazo de radio 'r'
void dibujarNumero(const char* texto, float cx, float cy, float alto, float r, uint32_t color,
                   uint32_t dosPuntos) {
  float ancho = alto * 0.56f, espacio = alto * 0.14f + 2 * r, total = -espacio;
  for (const char* c = texto; *c; c++) total += (*c == ':' ? 2 * r : ancho) + espacio;
  float x = cx - total / 2, y = cy - alto / 2;
  for (const char* c = texto; *c; c++) {
    if (*c == ':') {
      spr.fillSmoothCircle(x + r, y + alto * 0.3f, r * 1.15f, dosPuntos);
      spr.fillSmoothCircle(x + r, y + alto * 0.7f, r * 1.15f, dosPuntos);
      x += 2 * r + espacio;
      continue;
    }
    if (*c >= '0' && *c <= '9') {
      for (const int8_t* p = NUMEROS[*c - '0']; p[2] != -2; ) {
        if (p[2] == -1) { p += 3; continue; }
        spr.drawWideLine(x + p[0] * ancho / 100, y + p[1] * alto / 100,
                         x + p[2] * ancho / 100, y + p[3] * alto / 100, r, color);
        p += 2;
      }
    }
    x += ancho + espacio;
  }
}
