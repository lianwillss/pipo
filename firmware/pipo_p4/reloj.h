// =====================================================================
//  MODO RELOJ: hora, fecha y clima de tu ciudad
// =====================================================================
#pragma once

const char* DIAS[]  = { "Dom", "Lun", "Mar", "Mie", "Jue", "Vie", "Sab" };
const char* MESES[] = { "ene", "feb", "mar", "abr", "may", "jun", "jul", "ago", "sep", "oct", "nov", "dic" };

void dibujarNube(int cx, int cy, uint32_t color) {
  spr.fillCircle(cx - 14, cy + 4, 12, color);
  spr.fillCircle(cx + 2,  cy - 4, 16, color);
  spr.fillCircle(cx + 16, cy + 5, 11, color);
  spr.fillRect(cx - 14, cy + 4, 30, 12, color);
}

void dibujarIconoClima(int cx, int cy, int c, bool dia) {
  uint32_t amarillo = rgb(255, 200, 0), gris = rgb(170, 170, 185);
  uint32_t azul = rgb(60, 140, 255), blanco = rgb(230, 230, 240);
  if (c < 0) return;

  if (c <= 1) {                                // despejado
    if (dia) {
      spr.fillCircle(cx, cy, 14, amarillo);
      for (int i = 0; i < 8; i++) {
        float a = i * PI / 4;
        spr.drawLine(cx + cosf(a) * 19, cy + sinf(a) * 19, cx + cosf(a) * 26, cy + sinf(a) * 26, amarillo);
      }
    } else {                                   // luna
      spr.fillCircle(cx, cy, 15, blanco);
      spr.fillCircle(cx + 7, cy - 5, 13, COLOR_FONDO);
    }
    return;
  }
  if (esNublado(c)) {
    if (c == 2) {                              // asoma el sol (o la luna)
      if (dia) spr.fillCircle(cx + 12, cy - 12, 10, amarillo);
      else {
        spr.fillCircle(cx + 15, cy - 15, 11, blanco);
        spr.fillCircle(cx + 10, cy - 19, 10, COLOR_FONDO);
      }
    }
    dibujarNube(cx, cy, gris);
    return;
  }
  if (esNiebla(c)) {
    for (int i = 0; i < 4; i++) spr.fillRoundRect(cx - 24, cy - 12 + i * 9, 48, 4, 2, gris);
    return;
  }
  dibujarNube(cx, cy - 8, gris);
  if (esNieve(c)) {
    for (int i = 0; i < 3; i++) spr.fillCircle(cx - 12 + i * 12, cy + 18, 3, blanco);
    return;
  }
  for (int i = 0; i < 3; i++) {                // gotas
    int x = cx - 12 + i * 12;
    spr.drawLine(x, cy + 12, x - 4, cy + 22, azul);
    spr.drawLine(x + 1, cy + 12, x - 3, cy + 22, azul);
  }
  if (esTormenta(c)) {                          // rayo
    spr.fillTriangle(cx + 2, cy + 6, cx - 6, cy + 20, cx + 2, cy + 18, amarillo);
    spr.fillTriangle(cx + 2, cy + 16, cx + 8, cy + 16, cx - 2, cy + 30, amarillo);
  }
}

// Tocar el nombre de la ciudad (o cerca) abre la pantalla para cambiarla. y = de la pantalla
bool relojEnCiudad(int y) { return y >= 310 && y < 400; }

// Ancho de un texto seguido del "°" (las letras de la pantalla no lo traen)
int anchoGrados(const String& texto, int radio) { return spr.textWidth(texto) + 2 * radio + 2 + (radio > 2 ? 2 : 0); }

// Lo dibuja desde 'x', centrado en alto en 'y' (usar con alineación middle_left)
void dibujarGrados(const String& texto, int x, int y, int radio, uint32_t color) {
  spr.drawString(texto, x, y);
  int cx = x + spr.textWidth(texto) + radio + 1;
  int cy = y - spr.fontHeight() * 3 / 10 + radio;
  spr.drawCircle(cx, cy, radio, color);
  if (radio > 2) spr.drawCircle(cx, cy, radio - 1, color);   // el de la temperatura grande, más grueso
}

void dibujarGota(int x, int y, uint32_t color) {
  spr.fillCircle(x, y + 2, 3, color);
  spr.fillTriangle(x - 3, y + 1, x + 3, y + 1, x, y - 5, color);
}

// Gota y porcentaje de lluvia, centrados en 'cx'
void dibujarLluvia(int cx, int y, int porciento) {
  uint32_t color = porciento >= 30 ? rgb(90, 160, 255) : rgb(120, 125, 140);
  String texto = String(porciento) + "%";
  estiloTexto(&fonts::Font2, 1, color, textdatum_t::middle_left);
  int x = cx - (spr.textWidth(texto) + 11) / 2;
  dibujarGota(x + 3, y, color);
  spr.drawString(texto, x + 11, y);
}

void relojDibujar(uint32_t ahora) {
  spr.fillScreen(COLOR_FONDO);
  uint32_t gris = rgb(150, 150, 165), blanco = rgb(255, 255, 255), tarjeta = rgb(24, 28, 40);

  struct tm t;
  if (obtenerHora(t)) {
    char hora[8], fecha[20];
    snprintf(hora, sizeof(hora), "%02d:%02d", t.tm_hour, t.tm_min);
    snprintf(fecha, sizeof(fecha), "%s %d %s", DIAS[t.tm_wday], t.tm_mday, MESES[t.tm_mon]);
    dibujarNumero(hora, ANCHO / 2, 30, 44, 3.4f, COLOR_OJO,
                  t.tm_sec % 2 ? mezclar(COLOR_FONDO, COLOR_OJO, 0.3f) : COLOR_OJO);   // dos puntos que laten
    estiloTexto(&fonts::Font2, 1, gris);
    spr.drawString(fecha, ANCHO / 2, 66);
  } else {
    estiloTexto(&fonts::Font4, 1, COLOR_OJO);
    spr.drawString(wifiConfigurado ? "Buscando hora..." : "Sin WiFi", ANCHO / 2, 40);
    if (!wifiConfigurado) {
      estiloTexto(&fonts::Font2, 1, gris);
      spr.drawString("Toca el WiFi de arriba", ANCHO / 2, 110);
    }
  }
  if (!wifiConfigurado) return;

  // la ciudad, en una pastilla que se toca para cambiarla
  String ciudad = climaCiudad;
  estiloTexto(&fonts::FreeSans9pt7b, 1, rgb(225, 228, 240), textdatum_t::middle_left);
  if (spr.textWidth(ciudad) > 180) {
    while (spr.textWidth(ciudad + "..") > 180) ciudad.remove(ciudad.length() - 1);
    ciudad += "..";
  }
  int ancho = spr.textWidth(ciudad) + 40, x = (ANCHO - ancho) / 2;
  spr.fillRoundRect(x, 78, ancho, 24, 12, tarjeta);
  spr.fillCircle(x + 15, 87, 5, COLOR_OJO);                              // marcador de lugar
  spr.fillTriangle(x + 11, 90, x + 19, 90, x + 15, 97, COLOR_OJO);
  spr.fillCircle(x + 15, 87, 2, tarjeta);
  spr.drawString(ciudad, x + 27, 90);

  if (!climaOk) {
    estiloTexto(&fonts::Font2, 1, gris);
    spr.drawString("Cargando clima...", ANCHO / 2, 140);
    return;
  }

  // ahora mismo
  dibujarIconoClima(34, 128, climaCodigo, climaEsDia);
  estiloTexto(&fonts::FreeSansBold24pt7b, 1, blanco, textdatum_t::middle_left);
  dibujarGrados(String((int)lroundf(climaTemp)), 68, 130, 4, blanco);
  estiloTexto(&fonts::Font2, 1, blanco, textdatum_t::middle_right);
  spr.drawString(descripcionClima(climaCodigo), 236, 119);
  uint32_t minutos = (millis() - climaCuando) / 60000;
  if (minutos < 45) {
    estiloTexto(&fonts::Font2, 1, gris, textdatum_t::middle_left);
    String sensacion = "Se siente " + String((int)lroundf(climaSensacion));
    dibujarGrados(sensacion, 236 - anchoGrados(sensacion, 2), 138, 2, gris);
  } else {                                       // sin internet hace rato: que se note
    spr.setTextColor(rgb(255, 159, 10));
    spr.drawString("De hace " + String(max(1UL, (unsigned long)minutos / 60)) + " h", 236, 138);
  }

  // hoy
  if (pronOk) {
    estiloTexto(&fonts::Font2, 1, gris, textdatum_t::middle_left);
    String mx = "Max " + String((int)lroundf(pronMax)), mn = "Min " + String((int)lroundf(pronMin));
    dibujarGrados(mx, 44 - anchoGrados(mx, 2) / 2, 166, 2, gris);
    dibujarGrados(mn, 120 - anchoGrados(mn, 2) / 2, 166, 2, gris);
    dibujarLluvia(196, 166, (int)pronLluvia);
  }

  // las próximas tres horas
  for (int k = 1; k < horasOk && k <= 3; k++) {
    int cx = 44 + (k - 1) * 76;
    spr.fillRoundRect(cx - 36, 178, 72, 60, 10, tarjeta);
    estiloTexto(&fonts::Font2, 1, gris);
    spr.drawString(String(horaH[k]) + " h", cx, 188);
    estiloTexto(&fonts::FreeSans12pt7b, 1, blanco, textdatum_t::middle_left);
    String temp = isnan(horaTemp[k]) ? String("-") : String((int)lroundf(horaTemp[k]));
    dibujarGrados(temp, cx - anchoGrados(temp, 2) / 2, 208, 2, blanco);
    dibujarLluvia(cx, 227, (int)horaLluvia[k]);
  }
}

void relojLed(uint32_t ahora) {
  if (!climaOk)                      ledPoner(0, 60, 80);
  else if (esLluvia(climaCodigo))    ledPoner(0, 40, 255);    // lluvia: azul
  else if (climaCodigo <= 1)         ledPoner(255, 160, 0);   // sol: amarillo
  else                               ledPoner(120, 120, 140); // nublado: blanco suave
}
