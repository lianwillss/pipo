// =====================================================================
//  BARRA DE ARRIBA Y MENÚ DE ABAJO, en la resolución de la pantalla.
//  El dibujo de PIPO ocupa de y=160 a 640; esto usa las dos franjas libres
//  y solo se vuelve a dibujar cuando algo cambia.
// =====================================================================
#pragma once

LGFX_Sprite franja(&lcd);              // 480x160: se arma acá y se copia entera
uint32_t interfazFirma = 0;            // 0 = hay que dibujar todo
bool pedirWifi = false, pedirMas = false;

constexpr uint32_t UI_TARJETA = 0x141722, UI_TEXTO = 0xF4F6FB, UI_GRIS = 0x8B93A7, UI_VERDE = 0x30D158;

const char* const DOCK_NOMBRES[5] = { "Cara", "Reloj", "Juego", "Fotos", "Mas" };
const Modo DOCK_MODOS[4] = { MODO_MASCOTA, MODO_RELOJ, MODO_JUEGO, MODO_IMAGEN };
enum Zona { Z_CARA, Z_RELOJ, Z_JUEGO, Z_FOTOS, Z_MAS, Z_WIFI, Z_CLIMA, Z_TIMER, Z_NADA };

bool enContenido(int y) { return y >= 160 && y < 650; }

// Qué botón de la barra o del menú hay en (x, y) de la pantalla
Zona zonaInterfaz(int x, int y) {
  if (y >= 650) return (Zona)constrain((x - 10) / 92, 0, 4);
  if (y >= 106) return timerActivo && modo != MODO_TIMER && x >= 150 && x < 330 ? Z_TIMER : Z_NADA;
  if (x >= 388) return Z_WIFI;
  if (x >= 240 && modo != MODO_RELOJ) return Z_CLIMA;
  return Z_NADA;
}

void interfazTocar(Zona z, uint32_t ahora) {
  if (z <= Z_FOTOS) cambiarModo(DOCK_MODOS[z], ahora);
  else if (z == Z_MAS)   pedirMas = true;
  else if (z == Z_WIFI)  pedirWifi = true;
  else if (z == Z_CLIMA) cambiarModo(MODO_RELOJ, ahora);
  else if (z == Z_TIMER) cambiarModo(MODO_TIMER, ahora);
}

void uiTexto(const char* texto, int x, int y, uint32_t color, const lgfx::IFont* fuente,
             textdatum_t posicion = textdatum_t::middle_left) {
  franja.setFont(fuente);
  franja.setTextSize(1);
  franja.setTextDatum(posicion);
  franja.setTextColor(color);
  franja.drawString(texto, x, y);
}

// Ícono chico del clima (código de Open-Meteo)
void uiClima(int cx, int cy, int c, bool dia, uint32_t fondo) {
  uint32_t sol = 0xFFC400, nube = 0xB9BED0, agua = 0x4C9BFF;
  if (c <= 1) {
    if (dia) {
      franja.fillSmoothCircle(cx, cy, 9, sol);
      for (int i = 0; i < 8; i++) {
        float a = i * PI / 4;
        franja.drawWideLine(cx + cosf(a) * 13, cy + sinf(a) * 13, cx + cosf(a) * 16, cy + sinf(a) * 16, 1.3f, sol);
      }
    } else {
      franja.fillSmoothCircle(cx, cy, 12, nube);
      franja.fillSmoothCircle(cx + 6, cy - 4, 10, fondo);
    }
    return;
  }
  franja.fillSmoothCircle(cx - 7, cy + 1, 7, nube);
  franja.fillSmoothCircle(cx + 2, cy - 4, 10, nube);
  franja.fillSmoothCircle(cx + 10, cy + 2, 6, nube);
  franja.fillRect(cx - 7, cy + 1, 17, 8, nube);
  if (!esNublado(c) && !esNiebla(c))
    for (int i = -1; i <= 1; i++) franja.drawWideLine(cx + i * 7 + 1, cy + 12, cx + i * 7 - 2, cy + 18, 1.3f, agua);
}

// Batería como la de iOS 27: píldora rellena hasta el nivel, borne redondo y el número adentro
void uiBateria() {
  if (bateriaPct < 0) return;
  const int x = 399, y = 4, w = 57, h = 30, r = 10, cy = y + h / 2;
  const uint32_t resto = 0x737A8C, nivel = bateriaPct <= 20 ? 0xFF453A : UI_TEXTO;
  franja.fillSmoothRoundRect(x, y, w, h, r, resto);
  if (bateriaPct > 0) {
    franja.setClipRect(x, y, std::max(8, w * bateriaPct / 100), h);
    franja.fillSmoothRoundRect(x, y, w, h, r, nivel);
  }
  franja.setClipRect(x + w + 3, cy - 5, 4, 11);           // el borne: media cápsula
  franja.fillSmoothRoundRect(x + w - 1, cy - 5, 8, 11, 4, bateriaPct == 100 ? nivel : resto);
  franja.clearClipRect();
  char n[4];
  snprintf(n, sizeof(n), "%d", bateriaPct);
  uiTexto(n, x + w / 2, cy + 1, 0x000000, &fonts::FreeSansBold12pt7b, textdatum_t::middle_center);
}

void dibujarBarra() {
  franja.fillScreen(0);
  struct tm t;
  bool hayHora = obtenerHora(t);
  if (modo == MODO_RELOJ || !hayHora) {              // la marca: el reloj ya muestra la hora grande
    franja.fillSmoothRoundRect(28, 57, 13, 22, 5, COLOR_OJO);
    franja.fillSmoothRoundRect(47, 57, 13, 22, 5, COLOR_OJO);
    uiTexto("PIPO", 72, 69, UI_TEXTO, &fonts::FreeSansBold18pt7b);
  } else {
    char hora[8], fecha[20];
    snprintf(hora, sizeof(hora), "%02d:%02d", t.tm_hour, t.tm_min);
    snprintf(fecha, sizeof(fecha), "%s %d %s", DIAS[t.tm_wday], t.tm_mday, MESES[t.tm_mon]);
    uiTexto(hora, 26, 62, UI_TEXTO, &fonts::FreeSansBold24pt7b);
    uiTexto(fecha, 28, 100, UI_GRIS, &fonts::FreeSans12pt7b);
  }

  if (climaOk && modo != MODO_RELOJ) {                // temperatura: tocarla lleva al reloj
    franja.fillSmoothRoundRect(256, 44, 122, 56, 28, UI_TARJETA);
    uiClima(290, 71, climaCodigo, climaEsDia, UI_TARJETA);
    char temp[8];
    snprintf(temp, sizeof(temp), "%d", (int)lroundf(climaTemp));
    uiTexto(temp, 314, 73, UI_TEXTO, &fonts::FreeSansBold12pt7b);
    franja.drawCircle(319 + franja.textWidth(temp), 64, 3, UI_TEXTO);
  }

  bool wifi = WiFi.status() == WL_CONNECTED;          // botón WiFi
  uint32_t ondas = wifi ? UI_TEXTO : UI_GRIS;
  franja.fillSmoothCircle(430, 72, 30, UI_TARJETA);
  franja.fillArc(430, 83, 24, 20, 228, 312, ondas);
  franja.fillArc(430, 83, 15, 11, 228, 312, ondas);
  franja.fillSmoothCircle(430, 81, 4, ondas);
  franja.fillSmoothCircle(452, 52, 7, 0);
  franja.fillSmoothCircle(452, 52, 5, wifi ? UI_VERDE : 0xFF9F0A);

  if (timerActivo && modo != MODO_TIMER) {            // temporizador andando: tocar para verlo
    char falta[16];
    timerTexto(falta, sizeof(falta), millis());
    franja.fillSmoothRoundRect(168, 118, 144, 38, 19, mezclar(0, COLOR_OJO, 0.2f));
    franja.fillSmoothCircle(192, 137, 8, COLOR_OJO);
    franja.fillSmoothCircle(192, 137, 5, mezclar(0, COLOR_OJO, 0.2f));
    franja.drawWideLine(192, 137, 192, 133, 1, COLOR_OJO);
    uiTexto(falta, 210, 138, UI_TEXTO, &fonts::FreeSans12pt7b);
  }
  uiBateria();
  franja.pushSprite(0, 0);
}

// Íconos del menú, centrados en (cx, cy)
void uiIcono(int i, int cx, int cy, uint32_t c, uint32_t fondo) {
  switch (i) {
    case 0:                                              // cara: los ojos
      franja.fillSmoothRoundRect(cx - 17, cy - 12, 13, 23, 5, c);
      franja.fillSmoothRoundRect(cx + 4, cy - 12, 13, 23, 5, c);
      break;
    case 1:                                              // reloj
      franja.fillSmoothCircle(cx, cy, 17, c);
      franja.fillSmoothCircle(cx, cy, 13, fondo);
      franja.drawWideLine(cx, cy - 8, cx, cy, 2, c);
      franja.drawWideLine(cx, cy, cx + 6, cy + 4, 2, c);
      break;
    case 2:                                              // control de juego
      franja.fillSmoothRoundRect(cx - 21, cy - 13, 42, 26, 12, c);
      franja.drawWideLine(cx - 14, cy, cx - 6, cy, 2, fondo);
      franja.drawWideLine(cx - 10, cy - 4, cx - 10, cy + 4, 2, fondo);
      franja.fillSmoothCircle(cx + 7, cy + 3, 3, fondo);
      franja.fillSmoothCircle(cx + 13, cy - 3, 3, fondo);
      break;
    case 3:                                              // foto
      franja.fillSmoothRoundRect(cx - 19, cy - 16, 38, 32, 8, c);
      franja.fillSmoothRoundRect(cx - 15, cy - 12, 30, 24, 4, fondo);
      franja.fillTriangle(cx - 13, cy + 10, cx - 4, cy - 2, cx + 5, cy + 10, c);
      franja.fillTriangle(cx + 1, cy + 10, cx + 7, cy + 3, cx + 13, cy + 10, c);
      franja.fillSmoothCircle(cx + 7, cy - 5, 3, c);
      break;
    default:                                             // más
      for (int k = 0; k < 4; k++)
        franja.fillSmoothRoundRect(cx - 16 + (k % 2) * 18, cy - 16 + (k / 2) * 18, 14, 14, 4, c);
  }
}

void dibujarDock() {
  franja.fillScreen(0);
  franja.fillSmoothRoundRect(10, 14, 460, 128, 34, UI_TARJETA);
  for (int i = 0; i < 5; i++) {
    int cx = 56 + 92 * i;
    bool activo = i < 4 && modo == DOCK_MODOS[i];
    uint32_t fondo = UI_TARJETA, color = activo ? COLOR_OJO : UI_GRIS;
    if (activo) {
      fondo = mezclar(UI_TARJETA, COLOR_OJO, 0.18f);
      franja.fillSmoothRoundRect(cx - 36, 28, 72, 58, 22, fondo);
    }
    uiIcono(i, cx, 57, color, fondo);
    uiTexto(DOCK_NOMBRES[i], cx, 112, activo ? UI_TEXTO : UI_GRIS, &fonts::FreeSans12pt7b, textdatum_t::middle_center);
  }
  franja.pushSprite(0, 640);
}

// Se llama en cada vuelta: dibuja solo si cambió algo de lo que muestra
void interfazDibujar() {
  uint32_t firma = 17;
  auto suma = [&firma](uint32_t v) { firma = firma * 31 + v; };
  suma(modo);
  suma(WiFi.status() == WL_CONNECTED);
  suma(time(nullptr) / 60);      // cambia cada minuto y cuando llega la hora (sin esperar)
  suma(climaOk ? (int)lroundf(climaTemp) * 512 + climaCodigo * 2 + climaEsDia : -1);
  suma(COLOR_OJO);
  suma(bateriaPct);
  suma(timerActivo && modo != MODO_TIMER && !timerTerminado ? (timerFin - millis() + 999) / 1000 : -1);
  firma |= 1;                                            // nunca 0
  if (firma == interfazFirma) return;
  interfazFirma = firma;
  if (!franja.getBuffer()) {
    franja.setColorDepth(lgfx::color_depth_t::rgb565_nonswapped);
    franja.setPsram(true);
    if (!franja.createSprite(480, 160)) return;
  }
  dibujarBarra();
  dibujarDock();
}
