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
    if (c == 2 && dia) spr.fillCircle(cx + 12, cy - 12, 10, amarillo);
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

void relojDibujar(uint32_t ahora) {
  spr.fillScreen(COLOR_FONDO);
  uint32_t gris = rgb(150, 150, 165);

  struct tm t;
  if (obtenerHora(t)) {
    char hora[8], fecha[20];
    snprintf(hora, sizeof(hora), "%02d:%02d", t.tm_hour, t.tm_min);
    snprintf(fecha, sizeof(fecha), "%s %d %s", DIAS[t.tm_wday], t.tm_mday, MESES[t.tm_mon]);
    estiloTexto(&fonts::Font7, 1, COLOR_OJO);
    spr.drawString(hora, ANCHO / 2, 70);
    estiloTexto(&fonts::Font4, 1, gris);
    spr.drawString(fecha, ANCHO / 2, 122);
  } else {
    estiloTexto(&fonts::Font4, 1, COLOR_OJO);
    spr.drawString(wifiConfigurado ? "Buscando hora..." : "Sin WiFi", ANCHO / 2, 75);
    if (!wifiConfigurado) {
      estiloTexto(&fonts::Font2, 1, gris);
      spr.drawString("Completa WIFI_SSID en config.h", ANCHO / 2, 108);
    }
  }

  spr.drawFastHLine(30, 148, 180, rgb(40, 45, 60));

  if (climaOk) {
    dibujarIconoClima(70, 192, climaCodigo, climaEsDia);
    char temp[8];
    snprintf(temp, sizeof(temp), "%d", (int)lroundf(climaTemp));
    estiloTexto(&fonts::Font4, 1, rgb(255, 255, 255), textdatum_t::middle_left);
    spr.drawString(temp, 120, 180);
    int w = spr.textWidth(temp);
    spr.drawCircle(120 + w + 5, 172, 3, rgb(255, 255, 255));
    spr.drawString("C", 120 + w + 11, 180);
    estiloTexto(&fonts::Font2, 1, gris, textdatum_t::middle_left);
    spr.drawString(descripcionClima(climaCodigo), 120, 206);
  } else if (wifiConfigurado) {
    estiloTexto(&fonts::Font2, 1, gris);
    spr.drawString("Cargando clima...", ANCHO / 2, 192);
  }
}

void relojLed(uint32_t ahora) {
  if (!climaOk)                      ledPoner(0, 60, 80);
  else if (esLluvia(climaCodigo))    ledPoner(0, 40, 255);    // lluvia: azul
  else if (climaCodigo <= 1)         ledPoner(255, 160, 0);   // sol: amarillo
  else                               ledPoner(120, 120, 140); // nublado: blanco suave
}
