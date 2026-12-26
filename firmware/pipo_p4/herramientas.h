// =====================================================================
//  HERRAMIENTAS: temporizador visual y avisos con el LED de la placa
// =====================================================================
#pragma once

// ------------------------- LED de aviso --------------------------------
uint32_t alertaHasta = 0;
uint8_t alertaR = 0, alertaG = 0, alertaB = 0;

// Hace titilar el LED de la placa con un color durante 'ms' milisegundos
void alertaLed(uint32_t ms, uint8_t r, uint8_t g, uint8_t b) {
  alertaHasta = millis() + ms;
  alertaR = r; alertaG = g; alertaB = b;
}

// ========================== TEMPORIZADOR ===============================
bool timerActivo = false, timerTerminado = false;
uint32_t timerFin = 0, timerDur = 0, timerTerminoEn = 0;
String timerEtiqueta = "";

void timerIniciar(long segundos, const String& etiqueta) {
  segundos = constrain(segundos, 1, 6L * 3600);          // de 1 segundo a 6 horas
  timerDur = (uint32_t)segundos * 1000UL;
  timerFin = millis() + timerDur;
  timerActivo = true;
  timerTerminado = false;
  timerEtiqueta = etiqueta.substring(0, 20);
  cambiarModo(MODO_TIMER, millis());
  Serial.printf("Timer: %ld s\n", segundos);
}

void timerCancelar() {
  timerActivo = false;
  timerTerminado = false;
  if (modo == MODO_TIMER) cambiarModo(MODO_MASCOTA, millis());
}

void timerActualizar(uint32_t ahora) {
  if (timerActivo && !timerTerminado && (int32_t)(ahora - timerFin) >= 0) {
    timerTerminado = true;
    timerTerminoEn = ahora;
    if (modo != MODO_TIMER) cambiarModo(MODO_TIMER, ahora);
    Serial.println("Timer: termino!");
  }
  if (timerTerminado && ahora - timerTerminoEn > 60000) timerCancelar();   // se apaga solo al minuto
}

// Dibuja un arco aunque pase por los 360°
void arco(int cx, int cy, int r0, int r1, float desde, float barrido, uint32_t c) {
  if (barrido <= 0) return;
  float hasta = desde + barrido;
  if (hasta <= 360) {
    spr.fillArc(cx, cy, r0, r1, desde, hasta, c);
  } else {
    spr.fillArc(cx, cy, r0, r1, desde, 360, c);
    spr.fillArc(cx, cy, r0, r1, 0, hasta - 360, c);
  }
}

// Lo que falta, como "04:59" (o "1:30" horas:minutos)
void timerTexto(char* b, size_t n, uint32_t ahora) {
  uint32_t s = timerFin - ahora > timerDur ? 0 : (timerFin - ahora + 999) / 1000;
  if (s >= 3600) snprintf(b, n, "%lu:%02lu", (unsigned long)(s / 3600), (unsigned long)((s / 60) % 60));
  else           snprintf(b, n, "%02lu:%02lu", (unsigned long)(s / 60), (unsigned long)(s % 60));
}

// El botón "Cancelar" del temporizador (x, y de la pantalla)
bool timerEnCancelar(int x, int y) { return x >= 130 && x < 350 && y >= 560 && y < 650; }

void timerDibujar(uint32_t ahora) {
  spr.fillScreen(COLOR_FONDO);
  uint32_t blanco = rgb(244, 246, 251), gris = rgb(139, 147, 167);
  if (!timerActivo) {
    estiloTexto(&fonts::FreeSans12pt7b, 1, gris);
    spr.drawString("Sin temporizador", ANCHO / 2, ALTO / 2);
    return;
  }

  if (timerTerminado) {                                   // ondas que salen del centro
    for (int i = 0; i < 3; i++) {
      float f = fmodf(ahora / 900.0f + i / 3.0f, 1.0f);
      spr.fillArc(120, 100, 40 + (int)(f * 38), 36 + (int)(f * 38), 0, 360, mezclar(COLOR_FONDO, COLOR_OJO, 1 - f));
    }
    spr.fillSmoothCircle(120, 100, 36, COLOR_OJO);
    spr.drawWideLine(104, 101, 115, 112, 4, COLOR_FONDO);     // tilde de "listo"
    spr.drawWideLine(115, 112, 137, 89, 4, COLOR_FONDO);
    estiloTexto(&fonts::FreeSansBold18pt7b, 1, blanco);
    spr.drawString("Tiempo!", ANCHO / 2, 196);
    estiloTexto(&fonts::FreeSans9pt7b, 1, gris);
    spr.drawString("Toca para apagar", ANCHO / 2, 224);
    return;
  }

  // anillo con las puntas redondas: lo que falta
  float queda = timerDur ? min(1.0f, (timerFin - ahora) / (float)timerDur) : 0;
  const int CX = 120, CY = 101, R = 92;
  arco(CX, CY, R, R - 11, 0, 360, mezclar(COLOR_FONDO, COLOR_OJO, 0.16f));
  arco(CX, CY, R, R - 11, 270, 360.0f * queda, COLOR_OJO);
  for (float a : { 270.0f, 270.0f + 360.0f * queda }) {
    float g = a * PI / 180, m = R - 5.5f;
    spr.fillSmoothCircle(CX + cosf(g) * m, CY + sinf(g) * m, 5.5f, COLOR_OJO);
  }

  char b[16];
  timerTexto(b, sizeof(b), ahora);
  dibujarNumero(b, CX, CY - 4, 40, 3.2f, blanco, blanco);
  if (timerEtiqueta.length()) {
    estiloTexto(&fonts::FreeSans9pt7b, 1, gris);
    spr.drawString(sinTildes(timerEtiqueta), CX, CY + 40);
  }
  spr.fillSmoothRoundRect(72, 204, 96, 32, 16, rgb(24, 28, 42));
  estiloTexto(&fonts::FreeSans9pt7b, 1, blanco);
  spr.drawString("Cancelar", ANCHO / 2, 220);
}

// ============================ GENERAL ==================================
void herramientasActualizar(uint32_t ahora) {
  timerActualizar(ahora);
  static uint32_t ultimaAlarma = 0;              // suena hasta que se toque (o al minuto)
  if (timerTerminado && ahora - ultimaAlarma >= 1200) { ultimaAlarma = ahora; sonar(SONIDO_ALARMA); }
}

// Devuelve true si el LED lo maneja un aviso (timer terminado, alerta)
bool herramientasLed(uint32_t ahora) {
  if (timerTerminado) {
    if ((ahora / 300) % 2) ledPoner(255, 0, 0); else ledPoner(255, 255, 255);
    return true;
  }
  if ((int32_t)(alertaHasta - ahora) > 0) {
    if ((ahora / 250) % 2) ledPoner(alertaR, alertaG, alertaB); else ledPoner(0, 0, 0);
    return true;
  }
  return false;
}
