// =====================================================================
//  PANTALLA ST7789 1.3" 240x240 (7 pines, sin CS)
// =====================================================================
#pragma once

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_SPI      _bus;
  lgfx::Light_PWM    _light;
public:
  LGFX() {
    {
      auto cfg = _bus.config();
      cfg.spi_host    = SPI2_HOST;
      cfg.spi_mode    = 3;              // las pantallas sin CS usan modo 3
      cfg.freq_write  = VELOCIDAD_PANTALLA;
      cfg.freq_read   = 16000000;
      cfg.spi_3wire   = false;
      cfg.use_lock    = true;
      cfg.dma_channel = SPI_DMA_CH_AUTO;
      cfg.pin_sclk    = PIN_SCLK;
      cfg.pin_mosi    = PIN_MOSI;
      cfg.pin_miso    = -1;
      cfg.pin_dc      = PIN_DC;
      _bus.config(cfg);
      _panel.setBus(&_bus);
    }
    {
      auto cfg = _panel.config();
      cfg.pin_cs          = -1;
      cfg.pin_rst         = PIN_RST;
      cfg.pin_busy        = -1;
      cfg.panel_width     = 240;
      cfg.panel_height    = 240;
      cfg.memory_width    = 240;
      cfg.memory_height   = 320;
      cfg.offset_x        = 0;
      cfg.offset_y        = 0;
      cfg.offset_rotation = 0;
      cfg.readable        = false;
      cfg.invert          = true;       // si los colores salen al revés, poné false
      cfg.rgb_order       = true;       // esta pantalla tiene rojo y azul intercambiados
      cfg.dlen_16bit      = false;
      cfg.bus_shared      = false;
      _panel.config(cfg);
    }
    {
      auto cfg = _light.config();
      cfg.pin_bl      = PIN_BL;
      cfg.invert      = false;
      cfg.freq        = 44100;
      cfg.pwm_channel = 7;
      _light.config(cfg);
      _panel.setLight(&_light);
    }
    setPanel(&_panel);
  }
};

LGFX lcd;
LGFX_Sprite spr(&lcd);   // se dibuja en memoria y se manda entero (sin parpadeo)

const int ANCHO = 240, ALTO = 240;
uint32_t COLOR_OJO;
uint32_t COLOR_FONDO;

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
