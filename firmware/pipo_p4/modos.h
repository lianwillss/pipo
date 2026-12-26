// =====================================================================
//  MODOS, IMÁGENES SUBIDAS Y MENSAJES EN PANTALLA
// =====================================================================
#pragma once

enum Modo { MODO_MASCOTA, MODO_RELOJ, MODO_JUEGO, MODO_IMAGEN, MODO_TIMER };
const int CANT_MODOS = 4;          // los que se recorren con BOOT (Timer queda aparte)
const char* NOMBRES_MODO[] = { "Mascota", "Reloj", "Juego", "Imagen", "Timer" };
const char* CLAVES_MODO[]  = { "mascota", "reloj", "juego", "imagen", "timer" };

Modo modo = MODO_MASCOTA;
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
// Tarjeta oscura abajo, con borde del color de los ojos y colita apuntando a la
// cara. Entra deslizándose y los ojos suben para hacerle lugar.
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
  String lineas[4], texto = sinTildes(mensajeTexto);     // la letra no trae tildes ni eñes
  int n;
  // letra grande; si no entra en 3 renglones, una más chica
  spr.setFont(&fonts::FreeSansBold12pt7b);
  spr.setTextSize(1);
  n = cortarRenglones(texto, ANCHO_MAX - 2 * PAD_X, lineas, 4);
  if (n > 3) {
    spr.setFont(&fonts::FreeSansBold9pt7b);
    n = cortarRenglones(texto, ANCHO_MAX - 2 * PAD_X, lineas, 4);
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

  uint32_t tarjeta = rgb(24, 28, 42), borde = mezclar(tarjeta, COLOR_OJO, 0.7f);
  int r = min(18, alto / 2);
  // borde + tarjeta oscura + colita hacia la cara
  spr.fillSmoothRoundRect(x - 2, y - 2, w + 4, alto + 4, r + 2, borde);
  spr.fillTriangle(ANCHO / 2 - 11, y - 1, ANCHO / 2 + 11, y - 1, ANCHO / 2, y - 13, borde);
  spr.fillSmoothRoundRect(x, y, w, alto, r, tarjeta);
  spr.fillTriangle(ANCHO / 2 - 8, y + 1, ANCHO / 2 + 8, y + 1, ANCHO / 2, y - 9, tarjeta);

  spr.setTextColor(rgb(244, 246, 251));
  spr.setTextDatum(textdatum_t::middle_center);
  for (int i = 0; i < n; i++) {
    spr.drawString(lineas[i], ANCHO / 2, y + PAD_Y + altoLinea * i + altoLinea / 2);
  }
}

// ------------------------------ modos ----------------------------------
void cambiarModo(Modo nuevo, uint32_t ahora) {
  modo = nuevo;
  if (modo == MODO_MASCOTA) ultimaInteraccion = ahora;
  if (modo == MODO_JUEGO) juegoReiniciar();
  if (modo == MODO_IMAGEN) cargarImagen(imagenActual);
  Serial.printf("Modo: %s\n", NOMBRES_MODO[modo]);
}

void siguienteModo(uint32_t ahora) {
  if (modo == MODO_TIMER) { cambiarModo(MODO_MASCOTA, ahora); return; }
  cambiarModo((Modo)((modo + 1) % CANT_MODOS), ahora);
}

// Toque en el modo imagen: la siguiente foto guardada (después de la última, el logo)
void siguienteImagen() {
  if (!fsOk) return;
  String siguiente = "";
  bool esta = imagenActual == "logo";                   // tras el logo va la primera
  File dir = LittleFS.open("/img");
  if (dir && dir.isDirectory()) {
    for (File f = dir.openNextFile(); f && !siguiente.length(); f = dir.openNextFile()) {
      if (f.isDirectory()) continue;
      String nombre = f.name();
      if (esta) siguiente = nombre;
      else esta = nombre == imagenActual;
    }
  }
  cargarImagen(siguiente.length() ? siguiente : String("logo"));
}

void imagenDibujar(uint32_t ahora) {
  if (!imgLista) { spr.fillScreen(COLOR_FONDO); return; }
  imgSpr.pushSprite(&spr, 0, 0);
  const int R = 22;                                     // esquinas redondeadas
  for (int y = 0; y < R; y++) {
    int x = R - (int)sqrtf((float)(R * R - (R - y) * (R - y)));
    for (int lado : {0, 1}) {
      int fila = lado ? ALTO - 1 - y : y;
      spr.drawFastHLine(0, fila, x, COLOR_FONDO);
      spr.drawFastHLine(ANCHO - x, fila, x, COLOR_FONDO);
    }
  }
}

void imagenLed(uint32_t ahora) {
  ledArcoiris(ahora / 8000.0f);
}
