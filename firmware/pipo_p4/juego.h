// =====================================================================
//  MODO JUEGO: "Flappy PIPO" — se juega tocando la pantalla (o BOOT)
// =====================================================================
#pragma once

struct Tubo { float x; int hueco; bool contado; };

const int   J_TUBOS = 3, J_DIST = 125, J_ANCHO_TUBO = 34, J_HUECO = 80;
const int   J_PX = 60, J_PR = 10, J_PISO = 225;
const float J_GRAVEDAD = 0.8f, J_SALTO = -7.6f, J_VEL = 2.9f;
// El juego va a 30 cuadros por segundo (uno cada dos refrescos, ver loop) y las velocidades
// están pensadas para cuadros de 55 ms
const float J_PASO = 33 / 55.0f;

enum EstadoJuego { J_LISTO, J_JUGANDO, J_PERDIO };

Tubo tubos[J_TUBOS];
float pajY = 110, pajVel = 0, velTubos = J_VEL;
int puntos = 0, record = 0;
EstadoJuego estadoJuego = J_LISTO;
uint32_t juegoPerdioEn = 0, juegoUltimoPunto = 0;
Preferences prefs;   // guarda el récord aunque se desenchufe

void juegoReiniciar() {
  pajY = 110; pajVel = 0; puntos = 0; velTubos = J_VEL;
  for (int i = 0; i < J_TUBOS; i++) {
    tubos[i].x = 220 + i * J_DIST;
    tubos[i].hueco = random(60, J_PISO - 60);
    tubos[i].contado = false;
  }
  estadoJuego = J_LISTO;
}

void juegoPerder(uint32_t ahora) {
  estadoJuego = J_PERDIO;
  juegoPerdioEn = ahora;
  if (puntos > record) {
    record = puntos;
    prefs.putInt("record", record);
  }
  Serial.printf("Juego: %d puntos (record %d)\n", puntos, record);
}

// Se llama al tocar la pantalla (o apretar BOOT)
void juegoAccion(uint32_t ahora) {
  switch (estadoJuego) {
    case J_LISTO:   estadoJuego = J_JUGANDO; pajVel = J_SALTO; break;
    case J_JUGANDO: pajVel = J_SALTO; break;
    case J_PERDIO:  if (ahora - juegoPerdioEn > 600) juegoReiniciar(); break;
  }
}

void juegoActualizar(uint32_t ahora) {
  if (estadoJuego == J_LISTO) {                 // flota esperando
    pajY = 110 + sinf(ahora / 250.0f) * 6;
    return;
  }
  if (estadoJuego == J_PERDIO) {                // cae al piso
    if (pajY < J_PISO - J_PR) {
      pajVel += 1.0f * J_PASO;
      pajY += pajVel * J_PASO;
      if (pajY > J_PISO - J_PR) pajY = J_PISO - J_PR;
    }
    return;
  }

  pajVel += J_GRAVEDAD * J_PASO;
  if (pajVel > 9) pajVel = 9;
  pajY += pajVel * J_PASO;

  for (int i = 0; i < J_TUBOS; i++) {
    Tubo& t = tubos[i];
    t.x -= velTubos * J_PASO;
    if (t.x < -J_ANCHO_TUBO - 4) {              // vuelve a aparecer a la derecha
      float maxX = 0;
      for (int j = 0; j < J_TUBOS; j++) if (tubos[j].x > maxX) maxX = tubos[j].x;
      t.x = maxX + J_DIST;
      t.hueco = random(60, J_PISO - 60);
      t.contado = false;
    }
    if (!t.contado && t.x + J_ANCHO_TUBO < J_PX - J_PR) {
      t.contado = true;
      puntos++;
      juegoUltimoPunto = ahora;
      velTubos = J_VEL + min(puntos, 20) * 0.08f;   // cada vez un poquito más rápido
    }
    bool enX = (J_PX + J_PR > t.x) && (J_PX - J_PR < t.x + J_ANCHO_TUBO);
    bool fueraDelHueco = (pajY - J_PR < t.hueco - J_HUECO / 2) || (pajY + J_PR > t.hueco + J_HUECO / 2);
    if (enX && fueraDelHueco) { juegoPerder(ahora); return; }
  }

  if (pajY - J_PR <= 0)       { pajY = J_PR; juegoPerder(ahora); }
  if (pajY + J_PR >= J_PISO)  { juegoPerder(ahora); }
}

// Cielo en degradé, luna y una ciudad que pasa de fondo
void juegoFondo(uint32_t ahora) {
  uint32_t alto = rgb(9, 12, 30), bajo = rgb(36, 42, 92);
  for (int y = 0; y < J_PISO; y += 3) spr.fillRect(0, y, ANCHO, 3, mezclar(alto, bajo, y / (float)J_PISO));
  for (int i = 0; i < 16; i++)
    spr.drawPixel((i * 53 + 17) % ANCHO, (i * 37 + 11) % 130, rgb(150, 150, 200));
  spr.fillSmoothCircle(208, 22, 12, rgb(230, 232, 250));
  spr.fillSmoothCircle(214, 17, 11, mezclar(alto, bajo, 0.1f));

  static const uint8_t EDIFICIOS[12] = { 30, 48, 22, 56, 36, 64, 28, 44, 58, 24, 40, 52 };
  uint32_t ciudad = rgb(26, 30, 66), luz = rgb(120, 110, 90);
  int corrido = (ahora / 70) % 240;
  for (int i = 0; i <= 12; i++) {
    int k = (i + corrido / 20) % 12, x = i * 20 - corrido % 20, h = EDIFICIOS[k];
    spr.fillRect(x, J_PISO - h, 18, h, ciudad);
    if (k % 2) spr.fillRect(x + 5, J_PISO - h + 8, 3, 4, luz);
  }
}

// Un tubo: cuerpo con brillo y la boca más ancha del lado del hueco
void juegoTubo(int x, int desde, int hasta, bool bocaAbajo) {
  uint32_t cuerpo = rgb(45, 200, 140), brillo = rgb(140, 240, 195), boca = rgb(28, 165, 115);
  spr.fillRect(x, desde, J_ANCHO_TUBO, hasta - desde, cuerpo);
  spr.fillRect(x + 5, desde, 4, hasta - desde, brillo);
  int y = bocaAbajo ? hasta - 13 : desde;
  spr.fillSmoothRoundRect(x - 4, y, J_ANCHO_TUBO + 8, 13, 5, boca);
  spr.fillRect(x + 1, y + 3, 4, 7, brillo);
}

void juegoDibujar(uint32_t ahora) {
  uint32_t blanco = rgb(244, 246, 251), gris = rgb(150, 156, 184), tarjeta = rgb(22, 26, 44);
  juegoFondo(ahora);

  for (int i = 0; i < J_TUBOS; i++) {
    int x = (int)tubos[i].x;
    if (x > ANCHO + 4) continue;
    juegoTubo(x, 0, tubos[i].hueco - J_HUECO / 2, true);
    juegoTubo(x, tubos[i].hueco + J_HUECO / 2, J_PISO, false);
  }

  spr.fillRect(0, J_PISO, ANCHO, ALTO - J_PISO, rgb(17, 20, 38));
  spr.fillRect(0, J_PISO, ANCHO, 2, rgb(45, 200, 140));
  int paso = estadoJuego == J_PERDIO ? 0 : (ahora / 18) % 16;
  for (int x = -paso; x < ANCHO; x += 16) spr.fillRect(x, J_PISO + 6, 8, 3, rgb(52, 60, 100));

  // El "pajarito" es un ojo de PIPO
  int py = (int)pajY;
  if (estadoJuego == J_PERDIO) {
    spr.fillSmoothRoundRect(J_PX - 11, py - 3, 22, 6, 3, COLOR_OJO);       // ojo cerrado
  } else {
    spr.fillSmoothRoundRect(J_PX - 14, py - 15, 28, 30, 10, mezclar(rgb(20, 24, 56), COLOR_OJO, 0.35f));
    spr.fillSmoothRoundRect(J_PX - 11, py - 12, 22, 24, 7, COLOR_OJO);
  }

  char buf[24];
  if (estadoJuego == J_JUGANDO) {
    snprintf(buf, sizeof(buf), "%d", puntos);
    dibujarNumero(buf, ANCHO / 2, 28, 28, 3, blanco, blanco);
  } else if (estadoJuego == J_LISTO) {
    estiloTexto(&fonts::FreeSansBold18pt7b, 1, blanco);
    spr.drawString("Flappy PIPO", ANCHO / 2, 62);
    spr.fillSmoothRoundRect(52, 152, 136, 30, 15, (ahora / 500) % 2 ? tarjeta : rgb(38, 44, 74));
    estiloTexto(&fonts::FreeSans9pt7b, 1, blanco);
    spr.drawString("Toca para volar", ANCHO / 2, 167);
    snprintf(buf, sizeof(buf), "Record: %d", record);
    estiloTexto(&fonts::FreeSans9pt7b, 1, gris);
    spr.drawString(buf, ANCHO / 2, 200);
  } else {
    spr.fillSmoothRoundRect(36, 36, 168, 170, 18, tarjeta);
    estiloTexto(&fonts::FreeSansBold12pt7b, 1, rgb(255, 110, 120));
    spr.drawString("Perdiste", ANCHO / 2, 60);
    snprintf(buf, sizeof(buf), "%d", puntos);
    dibujarNumero(buf, ANCHO / 2, 102, 40, 3.4f, blanco, blanco);
    snprintf(buf, sizeof(buf), "Record: %d", record);
    estiloTexto(&fonts::FreeSans9pt7b, 1, gris);
    spr.drawString(buf, ANCHO / 2, 142);
    if (ahora - juegoPerdioEn > 600) {
      spr.fillSmoothRoundRect(62, 162, 116, 30, 15, COLOR_OJO);
      estiloTexto(&fonts::FreeSansBold9pt7b, 1, rgb(10, 14, 28));
      spr.drawString("Reintentar", ANCHO / 2, 177);
    }
  }
}

void juegoLed(uint32_t ahora) {
  if (estadoJuego == J_PERDIO)                  ledPoner(255, 0, 0);
  else if (ahora - juegoUltimoPunto < 150)      ledPoner(255, 220, 0);   // destello al sumar punto
  else if (estadoJuego == J_JUGANDO)            ledPoner(0, 200, 60);
  else {
    float k = 0.2f + 0.8f * (sinf(ahora / 500.0f) + 1) * 0.5f;
    ledPoner(0, 200 * k, 60 * k);
  }
}
