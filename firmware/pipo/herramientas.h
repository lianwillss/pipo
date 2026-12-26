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

void timerDibujar(uint32_t ahora) {
  bool parpadeo = timerTerminado && ((ahora / 400) % 2 == 0);
  uint32_t fondo = parpadeo ? COLOR_OJO : COLOR_FONDO;
  uint32_t fg    = parpadeo ? COLOR_FONDO : COLOR_OJO;
  spr.fillScreen(fondo);
  if (!timerActivo) {
    estiloTexto(&fonts::Font4, 1, fg);
    spr.drawString("Sin timer", ANCHO / 2, ALTO / 2);
    return;
  }
  uint32_t rest = timerTerminado ? 0 : timerFin - ahora;
  float prog = timerDur ? 1.0f - rest / (float)timerDur : 1.0f;

  arco(120, 108, 92, 82, 0, 360, parpadeo ? fondo : rgb(40, 45, 60));
  arco(120, 108, 92, 82, 270, 360.0f * (1.0f - prog), fg);       // lo que falta

  char b[16];
  if (timerTerminado) {
    estiloTexto(&fonts::Font4, 1.2f, fg);
    spr.drawString("TIEMPO!", 120, 108);
  } else {
    uint32_t s = (rest + 999) / 1000;
    if (s >= 3600) snprintf(b, sizeof(b), "%lu:%02lu", (unsigned long)(s / 3600), (unsigned long)((s / 60) % 60));
    else           snprintf(b, sizeof(b), "%02lu:%02lu", (unsigned long)(s / 60), (unsigned long)(s % 60));
    estiloTexto(&fonts::Font7, 0.85f, fg);
    spr.drawString(b, 120, 108);
  }
  if (timerEtiqueta.length()) {
    estiloTexto(&fonts::Font4, 1, fg);
    spr.drawString(timerEtiqueta, ANCHO / 2, 222);
  }
}

// ============================ GENERAL ==================================
void herramientasActualizar(uint32_t ahora) {
  timerActualizar(ahora);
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
