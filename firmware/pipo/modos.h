// =====================================================================
//  MODOS, IMÁGENES SUBIDAS Y MENSAJES EN PANTALLA
// =====================================================================
#pragma once

enum Modo { MODO_MASCOTA, MODO_RELOJ, MODO_JUEGO, MODO_IMAGEN, MODO_TIMER };
const int CANT_MODOS = 4;          // los que se recorren con BOOT (Timer queda aparte)
const char* NOMBRES_MODO[] = { "Mascota", "Reloj", "Juego", "Imagen", "Timer" };
const char* CLAVES_MODO[]  = { "mascota", "reloj", "juego", "imagen", "timer" };

Modo modo = MODO_MASCOTA;
uint32_t mostrarModoHasta = 0;
uint8_t brillo = 200;
bool fsOk = false;                 // memoria para guardar imágenes (LittleFS)

// ---------------------------- color de ojos ----------------------------
uint32_t colorOjosHex = 0x00E6FF;  // celeste

void aplicarColorOjos(uint32_t hex) {
  hex &= 0xFFFFFF;
  uint8_t r = hex >> 16, g = (hex >> 8) & 0xFF, b = hex & 0xFF;
  if (r < 40 && g < 40 && b < 40) { r = g = b = 60; hex = 0x3C3C3C; }   // que no queden invisibles
  colorOjosHex = hex;
  COLOR_OJO = rgb(r, g, b);
}

// ----------------------------- imágenes --------------------------------
LGFX_Sprite imgSpr(&lcd);          // la imagen elegida, ya dibujada
bool imgLista = false;
String imagenActual = "logo";

bool imagenPreparar() {
  if (!imgLista) {
    imgSpr.setColorDepth(16);
    imgSpr.setPsram(psramFound());
    imgLista = imgSpr.createSprite(ANCHO, ALTO);
  }
  return imgLista;
}

// Dibuja una imagen guardada (o "logo") en imgSpr
bool cargarImagen(const String& nombre) {
  if (!imagenPreparar()) return false;
  imgSpr.fillScreen(COLOR_FONDO);
  if (nombre == "logo" || !fsOk) {
    imgSpr.drawPng(img_logo_pipo.datos, img_logo_pipo.largo,
                   (ANCHO - img_logo_pipo.ancho) / 2, 70);
    imgSpr.setFont(&fonts::Font2);
    imgSpr.setTextSize(1);
    imgSpr.setTextColor(rgb(200, 200, 210));
    imgSpr.setTextDatum(textdatum_t::middle_center);
    imgSpr.drawString("Pienso ideas, pongo onda", ANCHO / 2, 165);
    imagenActual = "logo";
    return true;
  }
  File f = LittleFS.open("/img/" + nombre, "r");
  if (!f) return false;
  size_t n = f.size();
  uint8_t* buf = (uint8_t*)(psramFound() ? ps_malloc(n) : malloc(n));
  if (!buf) { f.close(); return false; }
  f.read(buf, n);
  f.close();
  imgSpr.drawPng(buf, n, 0, 0);
  free(buf);
  imagenActual = nombre;
  Serial.printf("Imagen: %s\n", nombre.c_str());
  return true;
}

// ------------------------- mensajes en globito -------------------------
// Globito blanco grande abajo, con borde del color de los ojos y colita
// apuntando a la cara. Entra deslizándose y los ojos suben para hacerle lugar.
String mensajeTexto = "";
uint32_t mensajeHasta = 0, mensajeDesde = 0;

void mostrarMensaje(const String& texto, uint32_t ms) {
  mensajeTexto = texto.substring(0, 60);
  mensajeTexto.trim();
  mensajeDesde = millis();
  mensajeHasta = mensajeDesde + ms;
  Serial.printf("Mensaje: %s\n", mensajeTexto.c_str());
}

// Corta el texto en renglones que entren en 'ancho' píxeles con la fuente actual
int cortarRenglones(const String& texto, int ancho, String* lineas, int maxLineas) {
  int n = 0;
  String actual = "";
  int k = 0;
  while (k <= (int)texto.length() && n < maxLineas) {
    int esp = texto.indexOf(' ', k);
    if (esp < 0) esp = texto.length();
    String palabra = texto.substring(k, esp);
    k = esp + 1;
    if (palabra.length() == 0) continue;
    String prueba = actual.length() ? String(actual + " " + palabra) : palabra;
    if (spr.textWidth(prueba) <= ancho || actual.length() == 0) actual = prueba;
    else { lineas[n++] = actual; actual = palabra; }
  }
  if (actual.length() && n < maxLineas) lineas[n++] = actual;
  return n;
}

void dibujarMensaje(uint32_t ahora) {
  if ((int32_t)(mensajeHasta - ahora) <= 0 || mensajeTexto.length() == 0) { subirOjosObjetivo = 0; return; }

  const int MARGEN = 8, ANCHO_MAX = ANCHO - 2 * MARGEN, PAD_X = 14, PAD_Y = 10;
  String lineas[4];
  int n;
  // letra grande; si no entra en 3 renglones, una más chica
  spr.setFont(&fonts::FreeSansBold12pt7b);
  spr.setTextSize(1);
  n = cortarRenglones(mensajeTexto, ANCHO_MAX - 2 * PAD_X, lineas, 4);
  if (n > 3) {
    spr.setFont(&fonts::FreeSansBold9pt7b);
    n = cortarRenglones(mensajeTexto, ANCHO_MAX - 2 * PAD_X, lineas, 4);
  }
  int altoLinea = spr.fontHeight();
  int anchoTexto = 0;
  for (int i = 0; i < n; i++) anchoTexto = max(anchoTexto, (int)spr.textWidth(lineas[i]));
  int w = min(ANCHO_MAX, anchoTexto + 2 * PAD_X);
  if (w < 90) w = 90;
  int alto = n * altoLinea + 2 * PAD_Y;
  int x = (ANCHO - w) / 2;
  int yFinal = ALTO - MARGEN - alto;

  // animación: entra desde abajo y se va hacia abajo
  uint32_t desde = ahora - mensajeDesde, falta = mensajeHasta - ahora;
  float t = 1.0f;
  if (desde < 220) { float p = desde / 220.0f; t = 1 - (1 - p) * (1 - p) * (1 - p); }
  if (falta < 180) t = min(t, falta / 180.0f);
  int y = yFinal + (int)((1.0f - t) * (alto + MARGEN + 12));

  // los ojos suben para que el globito no los tape (solo en modo mascota)
  subirOjosObjetivo = (modo == MODO_MASCOTA) ? max(0, 120 - (yFinal - 58)) : 0;

  uint32_t blanco = rgb(250, 250, 252), tinta = rgb(22, 24, 34);
  int r = min(18, alto / 2);
  // borde del color de los ojos + globito blanco + colita hacia la cara
  spr.fillRoundRect(x - 3, y - 3, w + 6, alto + 6, r + 3, COLOR_OJO);
  spr.fillTriangle(ANCHO / 2 - 13, y - 1, ANCHO / 2 + 13, y - 1, ANCHO / 2, y - 16, COLOR_OJO);
  spr.fillRoundRect(x, y, w, alto, r, blanco);
  spr.fillTriangle(ANCHO / 2 - 9, y + 1, ANCHO / 2 + 9, y + 1, ANCHO / 2, y - 11, blanco);

  spr.setTextColor(tinta);
  spr.setTextDatum(textdatum_t::middle_center);
  for (int i = 0; i < n; i++) {
    spr.drawString(lineas[i], ANCHO / 2, y + PAD_Y + altoLinea * i + altoLinea / 2);
  }
}

// ------------------------------ modos ----------------------------------
void cambiarModo(Modo nuevo, uint32_t ahora) {
  modo = nuevo;
  mostrarModoHasta = ahora + 1200;
  if (modo == MODO_MASCOTA) ultimaInteraccion = ahora;
  if (modo == MODO_JUEGO) juegoReiniciar();
  if (modo == MODO_IMAGEN) cargarImagen(imagenActual);
  Serial.printf("Modo: %s\n", NOMBRES_MODO[modo]);
}

void siguienteModo(uint32_t ahora) {
  if (modo == MODO_TIMER) { cambiarModo(MODO_MASCOTA, ahora); return; }
  cambiarModo((Modo)((modo + 1) % CANT_MODOS), ahora);
}

void dibujarCartelModo(uint32_t ahora) {
  if (ahora >= mostrarModoHasta) return;
  spr.fillRoundRect(45, 95, 150, 50, 12, rgb(30, 35, 50));
  spr.drawRoundRect(45, 95, 150, 50, 12, COLOR_OJO);
  estiloTexto(&fonts::Font4, 1, rgb(255, 255, 255));
  spr.drawString(NOMBRES_MODO[modo], ANCHO / 2, 120);
}

void imagenDibujar(uint32_t ahora) {
  if (imgLista) imgSpr.pushSprite(&spr, 0, 0);
  else spr.fillScreen(COLOR_FONDO);
}

void imagenLed(uint32_t ahora) {
  ledArcoiris(ahora / 8000.0f);
}
