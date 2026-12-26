// =====================================================================
//  MODO JUEGO: "Flappy PIPO" — se juega tocando la pantalla (o BOOT)
// =====================================================================
#pragma once

struct Tubo { float x; int hueco; bool contado; };

const int   J_TUBOS = 3, J_DIST = 110, J_ANCHO_TUBO = 34, J_HUECO = 80;
const int   J_PX = 60, J_PR = 10, J_PISO = 225;
const float J_GRAVEDAD = 0.35f, J_SALTO = -5.2f;
// El juego va a 30 cuadros por segundo (uno cada dos refrescos, ver loop) y las velocidades
// están pensadas para cuadros de 55 ms
const float J_PASO = 33 / 55.0f;

enum EstadoJuego { J_LISTO, J_JUGANDO, J_PERDIO };

Tubo tubos[J_TUBOS];
float pajY = 110, pajVel = 0, velTubos = 2.0f;
int puntos = 0, record = 0;
EstadoJuego estadoJuego = J_LISTO;
uint32_t juegoPerdioEn = 0, juegoUltimoPunto = 0;
Preferences prefs;   // guarda el récord aunque se desenchufe

void juegoReiniciar() {
  pajY = 110; pajVel = 0; puntos = 0; velTubos = 2.0f;
  for (int i = 0; i < J_TUBOS; i++) {
    tubos[i].x = 250 + i * J_DIST;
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

// Se llama al apretar BOOT
void juegoAccion(uint32_t ahora) {
  switch (estadoJuego) {
    case J_LISTO:   estadoJuego = J_JUGANDO; pajVel = J_SALTO; break;
    case J_JUGANDO: pajVel = J_SALTO; break;
    case J_PERDIO:  if (ahora - juegoPerdioEn > 700) juegoReiniciar(); break;
  }
}

void juegoActualizar(uint32_t ahora) {
  if (estadoJuego == J_LISTO) {                 // flota esperando
    pajY = 110 + sinf(ahora / 250.0f) * 6;
    return;
  }
  if (estadoJuego == J_PERDIO) {                // cae al piso
    if (pajY < J_PISO - J_PR) {
      pajVel += 0.5f * J_PASO;
      pajY += pajVel * J_PASO;
      if (pajY > J_PISO - J_PR) pajY = J_PISO - J_PR;
    }
    return;
  }

  pajVel += J_GRAVEDAD * J_PASO;
  if (pajVel > 7) pajVel = 7;
  pajY += pajVel * J_PASO;

  for (int i = 0; i < J_TUBOS; i++) {
    Tubo& t = tubos[i];
    t.x -= velTubos * J_PASO;
    if (t.x < -J_ANCHO_TUBO) {                  // vuelve a aparecer a la derecha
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
      velTubos = 2.0f + min(puntos, 20) * 0.08f;   // cada vez un poquito más rápido
    }
    bool enX = (J_PX + J_PR > t.x) && (J_PX - J_PR < t.x + J_ANCHO_TUBO);
    bool fueraDelHueco = (pajY - J_PR < t.hueco - J_HUECO / 2) || (pajY + J_PR > t.hueco + J_HUECO / 2);
    if (enX && fueraDelHueco) { juegoPerder(ahora); return; }
  }

  if (pajY - J_PR <= 0)       { pajY = J_PR; juegoPerder(ahora); }
  if (pajY + J_PR >= J_PISO)  { juegoPerder(ahora); }
}

void juegoDibujar(uint32_t ahora) {
  uint32_t cielo = rgb(10, 20, 45), verde = rgb(40, 190, 90), verdeOscuro = rgb(20, 120, 60);
  uint32_t tierra = rgb(90, 60, 30), pasto = rgb(60, 160, 60), blanco = rgb(255, 255, 255);

  spr.fillScreen(cielo);
  for (int i = 0; i < 14; i++)                  // estrellitas
    spr.drawPixel((i * 53 + 17) % ANCHO, (i * 37 + 11) % 150, rgb(120, 120, 170));

  for (int i = 0; i < J_TUBOS; i++) {
    int x = (int)tubos[i].x;
    int arriba = tubos[i].hueco - J_HUECO / 2;
    int abajo  = tubos[i].hueco + J_HUECO / 2;
    spr.fillRect(x, 0, J_ANCHO_TUBO, arriba, verde);
    spr.fillRect(x - 3, arriba - 12, J_ANCHO_TUBO + 6, 12, verdeOscuro);
    spr.fillRect(x, abajo, J_ANCHO_TUBO, J_PISO - abajo, verde);
    spr.fillRect(x - 3, abajo, J_ANCHO_TUBO + 6, 12, verdeOscuro);
  }

  spr.fillRect(0, J_PISO, ANCHO, ALTO - J_PISO, tierra);
  spr.fillRect(0, J_PISO, ANCHO, 3, pasto);

  // El "pajarito" es un ojo de PIPO
  int py = (int)pajY;
  if (estadoJuego == J_PERDIO) spr.fillRoundRect(J_PX - 11, py - 3, 22, 6, 3, COLOR_OJO);   // ojo cerrado
  else                         spr.fillRoundRect(J_PX - 11, py - 12, 22, 24, 7, COLOR_OJO);

  char buf[32];
  if (estadoJuego != J_LISTO) {
    snprintf(buf, sizeof(buf), "%d", puntos);
    estiloTexto(&fonts::Font4, 1.3f, blanco, textdatum_t::top_center);
    spr.drawString(buf, ANCHO / 2, 8);
  }

  if (estadoJuego == J_LISTO) {
    estiloTexto(&fonts::Font4, 1, COLOR_OJO);
    spr.drawString("Flappy PIPO", ANCHO / 2, 40);
    estiloTexto(&fonts::Font2, 1, blanco);
    spr.drawString("Toca para volar", ANCHO / 2, 165);
    snprintf(buf, sizeof(buf), "Record: %d", record);
    spr.drawString(buf, ANCHO / 2, 185);
  } else if (estadoJuego == J_PERDIO) {
    spr.fillRoundRect(30, 70, 180, 90, 12, rgb(20, 25, 40));
    spr.drawRoundRect(30, 70, 180, 90, 12, COLOR_OJO);
    estiloTexto(&fonts::Font4, 1, rgb(255, 90, 90));
    spr.drawString("Perdiste!", ANCHO / 2, 92);
    estiloTexto(&fonts::Font2, 1, blanco);
    snprintf(buf, sizeof(buf), "Puntos: %d   Record: %d", puntos, record);
    spr.drawString(buf, ANCHO / 2, 120);
    if (ahora - juegoPerdioEn > 700) spr.drawString("Toca para reintentar", ANCHO / 2, 142);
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
