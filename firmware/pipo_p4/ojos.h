// =====================================================================
//  MODO MASCOTA: los ojos de PIPO
// =====================================================================
#pragma once

enum Humor { NORMAL, FELIZ, ENOJADO, TRISTE, CANSADO, SORPRENDIDO, DURMIENDO, CONCENTRADO, PENSANDO, ESCUCHANDO, HABLANDO };
const char* NOMBRES_HUMOR[] = { "normal", "feliz", "enojado", "triste", "cansado", "sorprendido", "durmiendo", "concentrado", "pensando", "escuchando", "hablando" };

Humor humor = NORMAL;
bool modoAuto = true;

// Apariencia
const int OJO_W = 72, OJO_H = 84, OJO_R = 20, SEPARACION = 100, CENTRO_Y = 120;

// Tiempos
const uint32_t DORMIR_TRAS_MS     = 90000;   // se duerme tras 90 s sin interacción
const uint32_t DORMIR_DE_NOCHE_MS = 30000;   // de noche se duerme más rápido
const uint32_t PARPADEO_MS        = 170;
const uint32_t ANIM_CORAZON_MS    = 1300;

// Estado (los valores se acercan suavemente a los objetivos)
float lidFeliz = 0, lidEnojo = 0, lidTriste = 0, lidCansado = 0, sorpresa = 0, apertura = 1;
float mirarX = 0, mirarY = 0, objX = 0, objY = 0;
uint32_t proxParpadeo = 0, inicioParpadeo = 0, proxMirada = 0, proxHumor = 0, finHumorTemporal = 0;
uint32_t ultimaInteraccion = 0, animCorazonDesde = 0;
bool parpadeando = false, dobleParpadeo = false;
float subirOjos = 0, subirOjosObjetivo = 0;   // los ojos suben cuando hay un globito abajo

float acercar(float actual, float objetivo, float vel) { return actual + (objetivo - actual) * vel; }

void ponerHumorTemporal(Humor h, uint32_t duracionMs) {
  humor = h;
  finHumorTemporal = duracionMs ? millis() + duracionMs : 0;
  Serial.printf("Humor: %s\n", NOMBRES_HUMOR[h]);
}
void ponerHumor(Humor h) { ponerHumorTemporal(h, 0); }

bool esDeNoche() {
  struct tm t;
  if (!obtenerHora(t)) return false;
  return t.tm_hour >= 23 || t.tm_hour < 7;
}

// Lo que pasa cuando le das un toque al botón BOOT
void ojosTocar(uint32_t ahora) {
  ultimaInteraccion = ahora;
  if (humor == DURMIENDO) {
    ponerHumorTemporal(SORPRENDIDO, 900);      // se despierta sobresaltado
    apertura = 0.3f;
  } else {
    animCorazonDesde = ahora;                  // corazón latiendo
    ponerHumorTemporal(FELIZ, 3000 + ANIM_CORAZON_MS);
  }
}

// Tocaron algo que no es la cara (barra, menú, brillo): se despierta sin sobresalto
void despertar(uint32_t ahora) {
  ultimaInteraccion = ahora;
  if (humor == DURMIENDO) ponerHumor(NORMAL);
}

void ojosIniciar(uint32_t ahora) {
  ultimaInteraccion = ahora;
  proxParpadeo = ahora + 1500;
  proxHumor = ahora + 6000;
}

// ----------------------------- dibujo ---------------------------------
void dibujarOjo(float cx, float cy, bool esIzquierdo) {
  float escala = 1.0f + 0.18f * sorpresa;
  float w = OJO_W * escala;
  float h = OJO_H * escala * apertura;
  if (h < 6) h = 6;
  float r = OJO_R * escala;
  if (r > h / 2) r = h / 2;

  float x = cx - w / 2, y = cy - h / 2;
  float izq = x, der = x + w, arriba = y, abajo = y + h;

  // halo suave alrededor y el ojo encima; los párpados tapan también el halo (7 px)
  spr.fillSmoothRoundRect((int)x - 6, (int)y - 6, (int)w + 12, (int)h + 12, (int)r + 6, mezclar(COLOR_FONDO, COLOR_OJO, 0.13f));
  spr.fillSmoothRoundRect((int)x - 3, (int)y - 3, (int)w + 6, (int)h + 6, (int)r + 3, mezclar(COLOR_FONDO, COLOR_OJO, 0.32f));
  spr.fillSmoothRoundRect((int)x, (int)y, (int)w, (int)h, (int)r, COLOR_OJO);

  int li = (int)izq - 7, ld = (int)der + 7;
  if (lidCansado > 0.01f)   // párpado recto
    spr.fillRect(li, (int)arriba - 7, ld - li, (int)(h * 0.5f * lidCansado + 7 * min(1.0f, lidCansado * 3)), COLOR_FONDO);

  if (lidEnojo > 0.01f) {   // cejas hacia el centro
    float caida = h * 0.55f * lidEnojo;
    int techo = (int)(arriba - 7 * min(1.0f, lidEnojo * 3));
    if (esIzquierdo) spr.fillTriangle(li, techo, ld, techo, ld, (int)(arriba + caida), COLOR_FONDO);
    else             spr.fillTriangle(li, techo, ld, techo, li, (int)(arriba + caida), COLOR_FONDO);
  }
  if (lidTriste > 0.01f) {  // cejas hacia afuera
    float caida = h * 0.55f * lidTriste;
    int techo = (int)(arriba - 7 * min(1.0f, lidTriste * 3));
    if (esIzquierdo) spr.fillTriangle(li, techo, ld, techo, li, (int)(arriba + caida), COLOR_FONDO);
    else             spr.fillTriangle(li, techo, ld, techo, ld, (int)(arriba + caida), COLOR_FONDO);
  }
  if (lidFeliz > 0.01f) {   // medialuna
    float ry = h * 0.6f, rx = w * 0.75f;
    float cyElipse = abajo + ry * (1.0f - 0.9f * lidFeliz) + 8 * max(0.0f, 1 - lidFeliz * 4);   // apagándose no muerde el halo
    spr.fillEllipse((int)cx, (int)cyElipse, (int)rx, (int)ry, COLOR_FONDO);
  }
}

void dibujarZetas(uint32_t ahora) {
  for (int i = 0; i < 3; i++) {
    float fase = fmodf((ahora / 1800.0f) + i / 3.0f, 1.0f);
    estiloTexto(&fonts::Font2, 1.0f + fase * 1.5f, COLOR_OJO);
    spr.drawString("z", 175 + (int)(fase * 35), 70 - (int)(fase * 55));
  }
}

// Corazón que late, dibujado a mano para que se vea suave (antes eran 4 imágenes a 9 por segundo)
void dibujarCorazon(uint32_t t) {
  float entrada = min(1.0f, t / 140.0f);
  float r = 24 * (0.45f + 0.55f * entrada) * (1 + 0.12f * fabsf(sinf(t / 130.0f)));
  int cx = ANCHO / 2, cy = ALTO / 2;
  auto forma = [cx, cy](float r, uint32_t color) {
    spr.fillSmoothCircle(cx - r * 0.93f, cy - r * 0.45f, r, color);
    spr.fillSmoothCircle(cx + r * 0.93f, cy - r * 0.45f, r, color);
    spr.fillTriangle(cx - r * 1.59f, cy + r * 0.3f, cx + r * 1.59f, cy + r * 0.3f, cx, cy + r * 1.7f, color);
    spr.fillTriangle(cx - r * 1.59f, cy + r * 0.3f, cx + r * 1.59f, cy + r * 0.3f, cx, cy - r * 0.45f, color);
  };
  uint32_t rosa = rgb(255, 75, 130);
  forma(r * 1.22f, mezclar(COLOR_FONDO, rosa, 0.22f));
  forma(r, rosa);
}

// ---------- mientras duerme ----------
void dibujarSueno(uint32_t ahora) { dibujarZetas(ahora); }     // mientras duerme: zetas

void dibujarLluvia(uint32_t ahora) {
  uint32_t azul = rgb(60, 140, 255);
  for (int i = 0; i < 10; i++) {
    int x = (i * 47 + 13) % ANCHO;
    int y = (int)((ahora / 6 + i * 31) % 70);
    spr.drawLine(x, y, x - 2, y + 7, azul);
  }
}

void ojosDibujar(uint32_t ahora) {
  spr.fillScreen(COLOR_FONDO);

  if (lloviendo() && humor != DURMIENDO) dibujarLluvia(ahora);

  if (animCorazonDesde && ahora - animCorazonDesde < ANIM_CORAZON_MS) {
    dibujarCorazon(ahora - animCorazonDesde);
    return;
  }

  float rebote  = sinf(ahora / 110.0f) * 4.0f * lidFeliz;
  float respira = (humor == DURMIENDO) ? sinf(ahora / 700.0f) * 3.0f : 0;
  float cx = ANCHO / 2 + mirarX;
  subirOjos = acercar(subirOjos, subirOjosObjetivo, 0.18f);
  float cy = CENTRO_Y + mirarY + rebote + respira - subirOjos;

  dibujarOjo(cx - SEPARACION / 2, cy, true);
  dibujarOjo(cx + SEPARACION / 2, cy, false);

  if (humor == DURMIENDO) {
    dibujarSueno(ahora);
    struct tm t;
    if (obtenerHora(t)) {   // mientras duerme muestra la hora chiquita
      char buf[8];
      snprintf(buf, sizeof(buf), "%02d:%02d", t.tm_hour, t.tm_min);
      estiloTexto(&fonts::Font4, 1, rgb(40, 80, 100));
      spr.drawString(buf, ANCHO / 2, 205);
    }
  }
}

// --------------------------- comportamiento ----------------------------
void ojosActualizar(uint32_t ahora) {
  if (finHumorTemporal && ahora > finHumorTemporal) {
    finHumorTemporal = 0;
    ponerHumor(NORMAL);
    proxHumor = ahora + random(6000, 12000);
  }

  uint32_t limiteSueno = esDeNoche() ? DORMIR_DE_NOCHE_MS : DORMIR_TRAS_MS;
  if (humor != DURMIENDO && !finHumorTemporal && ahora - ultimaInteraccion > limiteSueno) {
    ponerHumor(DURMIENDO);
  }

  if (modoAuto && humor != DURMIENDO && !finHumorTemporal && ahora > proxHumor) {
    // Solo de buen humor: normal o feliz. Triste, enojado o cansado
    // quedan para cuando hay un motivo (un aviso, un error, la PC exigida...).
    Humor nuevo = (random(100) < 55) ? NORMAL : FELIZ;
    if (nuevo == humor) nuevo = (humor == NORMAL) ? FELIZ : NORMAL;   // que se note el cambio
    ponerHumor(nuevo);
    proxHumor = ahora + random(5000, 12000);
  }

  float tFeliz = 0, tEnojo = 0, tTriste = 0, tCansado = 0, tSorpresa = 0, aperturaMax = 1;
  switch (humor) {
    case FELIZ:       tFeliz = 1;    break;
    case ENOJADO:     tEnojo = 1;    break;
    case TRISTE:      tTriste = 1;   break;
    case CANSADO:     tCansado = 1;  break;
    case SORPRENDIDO: tSorpresa = 1; break;
    case DURMIENDO:   aperturaMax = 0.05f; break;
    case CONCENTRADO: tCansado = 0.4f; tEnojo = 0.3f; break;   // cara seria
    case PENSANDO:    tCansado = 0.25f; break;                  // charla: pensando
    case ESCUCHANDO:  tSorpresa = 0.6f; break;                  // charla: escuchando atento
    case HABLANDO:    tFeliz = 0.55f; break;                    // charla: hablando (rebota)
    default: break;
  }

  if (ahora > proxMirada) {
    if (humor == DURMIENDO)    { objX = 0; objY = 10; }
    else if (random(100) < 35) { objX = 0; objY = 0; }
    else                       { objX = random(-30, 31); objY = random(-20, 21); }
    if (humor == TRISTE) objY = 15;
    proxMirada = ahora + random(800, 3500);
  }
  if (humor == PENSANDO)   { objX = 18; objY = -18; }   // mira para arriba al pensar
  if (humor == ESCUCHANDO) { objX = 0;  objY = 0; }     // te mira de frente

  float aperturaParpadeo = 1;
  if (humor != DURMIENDO) {
    if (!parpadeando && ahora > proxParpadeo) {
      parpadeando = true;
      inicioParpadeo = ahora;
    }
    if (parpadeando) {
      float t = (ahora - inicioParpadeo) / (float)PARPADEO_MS;
      if (t >= 1) {
        parpadeando = false;
        if (!dobleParpadeo && random(100) < 15) { dobleParpadeo = true;  proxParpadeo = ahora + 120; }
        else                                    { dobleParpadeo = false; proxParpadeo = ahora + random(2000, 6000); }
      } else {
        aperturaParpadeo = (t < 0.5f) ? 1 - 2 * t : 2 * t - 1;
      }
    }
  }

  const float v = 0.18f;
  lidFeliz   = acercar(lidFeliz,   tFeliz,    v);
  lidEnojo   = acercar(lidEnojo,   tEnojo,    v);
  lidTriste  = acercar(lidTriste,  tTriste,   v);
  lidCansado = acercar(lidCansado, tCansado,  v);
  sorpresa   = acercar(sorpresa,   tSorpresa, v);
  mirarX     = acercar(mirarX, objX, 0.22f);
  mirarY     = acercar(mirarY, objY, 0.22f);

  float aperturaObj = min(aperturaMax, aperturaParpadeo);
  apertura = parpadeando ? aperturaObj : acercar(apertura, aperturaObj, 0.12f);
}

// ------------------------------ LED ------------------------------------
void ojosLed(uint32_t ahora) {
  if (animCorazonDesde && ahora - animCorazonDesde < ANIM_CORAZON_MS) {
    float k = 0.4f + 0.6f * fabsf(sinf((ahora - animCorazonDesde) / 140.0f));
    ledPoner(255 * k, 40 * k, 120 * k);
    return;
  }
  switch (humor) {
    case FELIZ:       ledPoner(255, 60, 150); break;   // rosa
    case ENOJADO:     ledPoner(255, 0, 0);    break;   // rojo
    case TRISTE:      ledPoner(0, 40, 255);   break;   // azul
    case CANSADO:     ledPoner(180, 80, 0);   break;   // ámbar
    case SORPRENDIDO: ledPoner(255, 200, 0);  break;   // amarillo
    case DURMIENDO: {                                   // violeta que "respira"
      float k = 0.05f + 0.95f * (sinf(ahora / 900.0f) + 1) * 0.5f;
      ledPoner(120 * k, 0, 200 * k);
      break;
    }
    case CONCENTRADO: ledPoner(200, 40, 0);   break;   // naranja oscuro
    case PENSANDO: {                                    // violeta titilando suave
      float k = 0.3f + 0.7f * (sinf(ahora / 180.0f) + 1) * 0.5f;
      ledPoner(140 * k, 60 * k, 255 * k);
      break;
    }
    case ESCUCHANDO:  ledPoner(0, 200, 255);  break;   // celeste fuerte
    case HABLANDO: {                                    // verde que "late" al hablar
      float k = 0.4f + 0.6f * fabsf(sinf(ahora / 120.0f));
      ledPoner(40 * k, 255 * k, 120 * k);
      break;
    }
    default:          ledPoner(0, 120, 160);  break;   // celeste
  }
}
