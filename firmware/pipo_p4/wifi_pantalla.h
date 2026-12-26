// =====================================================================
//  WIFI DESDE LA PANTALLA: se elige la red y se escribe la clave en un
//  teclado táctil. Queda guardada en PIPO, no hace falta tocar config.h.
// =====================================================================
#pragma once

// Colores (son uint32_t: LovyanGFX los toma como RGB de 24 bits)
constexpr uint32_t W_FONDO = 0x000000, W_TECLA = 0x202020, W_PULSADA = 0x5A5A5A, W_TEXTO = 0xF5F5F5,
                   W_GRIS  = 0x8C8C8C, W_VERDE = 0x30D158, W_AVISO   = 0xFF9F0A;

LGFX_Sprite lienzo(&lcd);              // la pantalla se arma acá y se copia entera: no parpadea

// El dibujo de PIPO ocupa de y=160 a 640: el botón va en la franja de arriba
bool enBotonWifi(int x, int y) { return x >= 150 && x < 330 && y >= 30 && y < 130; }

int wifiBotonDibujado = -1;            // -1 = hay que dibujarlo

void dibujarBotonWifi() {
  int conectado = WiFi.status() == WL_CONNECTED;
  if (conectado == wifiBotonDibujado) return;
  wifiBotonDibujado = conectado;
  lcd.fillSmoothRoundRect(176, 52, 128, 56, 28, W_TECLA);
  lcd.fillSmoothCircle(205, 80, 6, conectado ? W_VERDE : W_GRIS);
  lcd.setFont(&fonts::FreeSans12pt7b);
  lcd.setTextSize(1);
  lcd.setTextDatum(textdatum_t::middle_left);
  lcd.setTextColor(W_TEXTO);
  lcd.drawString("WiFi", 223, 80);
}

void wifiTexto(const char* texto, int x, int y, uint32_t color = W_TEXTO,
               const lgfx::IFont* fuente = &fonts::FreeSans18pt7b,
               textdatum_t posicion = textdatum_t::middle_center) {
  lienzo.setFont(fuente);
  lienzo.setTextSize(1);
  lienzo.setTextDatum(posicion);
  lienzo.setTextColor(color);
  lienzo.drawString(texto, x, y);
}

// Recorta un texto hasta que entre en 'ancho' píxeles (por el final o por el principio)
String wifiRecortar(String s, int ancho, bool verElFinal) {
  lienzo.setFont(&fonts::FreeSans18pt7b);
  lienzo.setTextSize(1);
  while (s.length() && lienzo.textWidth(s.c_str()) > ancho)
    s = verElFinal ? s.substring(1) : s.substring(0, s.length() - 1);
  return s;
}

// Íconos: líneas suaves que unen puntos (x, y relativos al centro)
const int8_t ICONO_MAYUS[]  = { 0,-14, 14,0, 7,0, 7,13, -7,13, -7,0, -14,0, 0,-14 };
const int8_t ICONO_BORRAR[] = { -21,0, -9,-13, 19,-13, 19,13, -9,13, -21,0 };
const int8_t ICONO_CRUZ_A[] = { -2,-6, 10,6 };
const int8_t ICONO_CRUZ_B[] = { 10,-6, -2,6 };
const int8_t ICONO_ATRAS[]  = { 5,-10, -5,0, 5,10 };
const int8_t ICONO_LISTO[]  = { -22,2, -7,17, 23,-14 };

void wifiTrazo(int cx, int cy, const int8_t* p, int puntos, uint32_t color, float grosor = 1.4f) {
  for (int i = 1; i < puntos; i++, p += 2)
    lienzo.drawWideLine(cx + p[0], cy + p[1], cx + p[2], cy + p[3], grosor, color);
}

// Espera el próximo toque. Devuelve false si se apretó BOOT (salida de emergencia).
bool wifiEsperarToque(int& x, int& y) {
  while (tactilApretado()) delay(10);              // que se levante el dedo anterior
  while (!tactilApretado()) {
    if (digitalRead(PIN_BOTON) == LOW) return false;
    delay(10);
  }
  x = tactilX;
  y = tactilY;
  return true;
}

// Prueba conectar (hasta 20 s). Si anda, guarda la red.
bool wifiProbar(const String& red, const String& clave) {
  WiFi.disconnect(false, false, 1000);             // esperar a que suelte la red anterior
  WiFi.begin(red.c_str(), clave.c_str());
  uint32_t inicio = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - inicio > 20000) return false;
    delay(200);
  }
  prefs.putString("ssid", red);
  prefs.putString("clave", clave);
  wifiConfigurado = true;

  lienzo.fillScreen(W_FONDO);
  lienzo.fillSmoothCircle(240, 260, 54, W_VERDE);
  wifiTrazo(240, 260, ICONO_LISTO, 3, W_FONDO, 4);
  wifiTexto("Conectado", 240, 372, W_TEXTO, &fonts::FreeSans24pt7b);
  wifiTexto("Panel web:", 240, 460, W_GRIS);
  wifiTexto("http://" NOMBRE_RED ".local", 240, 510);
  wifiTexto(WiFi.localIP().toString().c_str(), 240, 560, W_GRIS);
  lienzo.pushSprite(0, 0);
  delay(4000);
  return true;
}

// Lista de redes. Devuelve la elegida ("" = volver).
String wifiElegirRed(bool& sinClave) {
  String redes[8];
  bool libres[8];
  for (;;) {
    lienzo.fillScreen(W_FONDO);
    wifiTexto("Elige tu red", 24, 52, W_TEXTO, &fonts::FreeSans24pt7b, textdatum_t::middle_left);
    wifiTexto("Buscando...", 240, 390, W_GRIS);
    lienzo.pushSprite(0, 0);
    if (WiFi.status() != WL_CONNECTED) WiFi.disconnect();   // si está reintentando no deja buscar
    int encontradas = WiFi.scanNetworks();
    int total = 0;
    lienzo.fillRect(0, 100, 480, 700, W_FONDO);
    for (int i = 0; i < encontradas && total < 8; i++) {
      String red = WiFi.SSID(i);
      bool repetida = red.length() == 0;
      for (int k = 0; k < total; k++) repetida = repetida || redes[k] == red;
      if (repetida) continue;
      redes[total] = red;
      libres[total] = WiFi.encryptionType(i) == WIFI_AUTH_OPEN;
      int y = 100 + total * 72;
      wifiTexto(wifiRecortar(red, 320, false).c_str(), 24, y + 36, W_TEXTO, &fonts::FreeSans18pt7b,
                textdatum_t::middle_left);
      if (libres[total])
        wifiTexto("abierta", 456, y + 36, W_GRIS, &fonts::FreeSans12pt7b, textdatum_t::middle_right);
      lienzo.drawFastHLine(24, y + 71, 432, W_TECLA);
      total++;
    }
    WiFi.scanDelete();
    if (total == 0) wifiTexto("No encontre redes", 240, 390, W_GRIS);
    lienzo.fillSmoothRoundRect(16, 696, 216, 68, 34, W_TECLA);
    lienzo.fillSmoothRoundRect(248, 696, 216, 68, 34, W_TECLA);
    wifiTexto("Volver", 124, 730);
    wifiTexto("Buscar", 356, 730);

    uint32_t mayor, menor, parche;                 // ayuda a diagnosticar a distancia
    hostedGetSlaveVersion(&mayor, &menor, &parche);
    char pie[64];
    snprintf(pie, sizeof(pie), "Chip WiFi (C6): v%lu.%lu.%lu   Cuadro: %lu ms",
             (unsigned long)mayor, (unsigned long)menor, (unsigned long)parche, (unsigned long)msCuadro);
    wifiTexto(pie, 240, 786, W_GRIS, &fonts::FreeSans9pt7b);
    if (WiFi.status() == WL_CONNECTED)             // la dirección para abrir el panel desde el celular
      wifiTexto(("Panel: http://" + WiFi.localIP().toString()).c_str(), 24, 88, W_GRIS,
                &fonts::FreeSans9pt7b, textdatum_t::middle_left);
    lienzo.pushSprite(0, 0);

    int x, y;
    for (;;) {
      if (!wifiEsperarToque(x, y)) return "";
      if (y >= 690 && y < 772) {
        if (x < 240) return "";
        break;                                     // buscar de nuevo
      }
      int i = (y - 100) / 72;
      if (y >= 100 && i < total) {
        sinClave = libres[i];
        return redes[i];
      }
    }
  }
}

// ---------- teclado: 3 páginas de letras y signos + fila de abajo ----------
const char* const WIFI_TECLAS[3][3] = {
  { "qwertyuiop", "asdfghjkl",   "zxcvbnm" },
  { "1234567890", "-/:;()$&@\"", ".,?!'#%" },
  { "[]{}#%^*+=", "_\\|~<>`",    ".,?!'@&" },
};
// Teclas especiales (las demás valen por su propio carácter)
enum { T_NADA = 0, T_ATRAS = 1, T_MODO = 2, T_MAYUS = 3, T_BORRAR = 8, T_LISTO = 13 };
const int W_Y = 400, W_H = 96;                     // dónde empieza el teclado y alto de cada fila

int wifiInicioFila(int fila, int n) { return fila == 2 ? 72 : (480 - n * 48) / 2; }

// Qué tecla hay debajo del dedo. Los huecos y los bordes cuentan para la más cercana.
int wifiTeclaEn(int x, int y, int pagina) {
  if (y < 90 && x < 200) return T_ATRAS;
  if (y < W_Y) return T_NADA;
  int fila = min((y - W_Y) / W_H, 3);
  if (fila == 3) return x < 100 ? T_MODO : x < 300 ? ' ' : T_LISTO;
  if (fila == 2 && x < 72) return T_MAYUS;
  if (fila == 2 && x >= 408) return T_BORRAR;
  const char* letras = WIFI_TECLAS[pagina][fila];
  int n = strlen(letras);
  return letras[constrain((x - wifiInicioFila(fila, n)) / 48, 0, n - 1)];
}

void wifiTecla(int x, int fila, int ancho, const char* texto, uint32_t fondo, uint32_t color = W_TEXTO) {
  int y = W_Y + fila * W_H;
  if (fondo != W_FONDO) lienzo.fillSmoothRoundRect(x + 3, y + 5, ancho - 6, W_H - 10, 10, fondo);
  wifiTexto(texto, x + ancho / 2, y + W_H / 2, color);
}

void wifiPintarTeclado(const String& titulo, const String& texto, const char* estado, uint32_t colorEstado,
                       int pagina, bool mayus, int tecla, const char* volver, const char* aceptar) {
  auto fondo = [tecla](int t, uint32_t normal) { return tecla == t ? W_PULSADA : normal; };
  lienzo.fillScreen(W_FONDO);
  uint32_t atras = tecla == T_ATRAS ? W_TEXTO : W_GRIS;
  wifiTrazo(28, 44, ICONO_ATRAS, 3, atras);
  wifiTexto(volver, 46, 44, atras, &fonts::FreeSans12pt7b, textdatum_t::middle_left);
  wifiTexto(wifiRecortar(titulo, 440, false).c_str(), 240, 128);

  lienzo.fillSmoothRoundRect(16, 176, 448, 76, 16, W_TECLA);       // lo escrito, con su cursor
  String visible = wifiRecortar(texto, 400, true);
  wifiTexto(visible.c_str(), 36, 214, W_TEXTO, &fonts::FreeSans18pt7b, textdatum_t::middle_left);
  lienzo.fillRect(38 + lienzo.textWidth(visible.c_str()), 196, 3, 36, W_VERDE);
  wifiTexto(estado, 240, 296, colorEstado, &fonts::FreeSans12pt7b);

  int bx = -1, by = 0;                             // dónde está la letra que se está tocando
  char t[2] = { 0, 0 };
  for (int f = 0; f < 3; f++) {
    const char* letras = WIFI_TECLAS[pagina][f];
    int n = strlen(letras);
    for (int i = 0; i < n; i++) {
      t[0] = mayus ? toupper(letras[i]) : letras[i];
      int x = wifiInicioFila(f, n) + i * 48;
      wifiTecla(x, f, 48, t, fondo(letras[i], W_TECLA));
      if (letras[i] == tecla) { bx = x; by = W_Y + f * W_H; }
    }
  }

  int medio = W_Y + 2 * W_H + W_H / 2;             // centro de la tercera fila
  if (pagina == 0) {
    wifiTecla(0, 2, 72, "", mayus ? W_TEXTO : fondo(T_MAYUS, W_FONDO));
    wifiTrazo(36, medio, ICONO_MAYUS, 8, mayus ? W_FONDO : W_TEXTO);
  } else {
    wifiTecla(0, 2, 72, pagina == 1 ? "#+=" : "123", fondo(T_MAYUS, W_FONDO), W_GRIS);
  }
  wifiTecla(408, 2, 72, "", fondo(T_BORRAR, W_FONDO));
  wifiTrazo(444, medio, ICONO_BORRAR, 6, W_TEXTO);
  wifiTrazo(444, medio, ICONO_CRUZ_A, 2, W_TEXTO);
  wifiTrazo(444, medio, ICONO_CRUZ_B, 2, W_TEXTO);
  wifiTecla(0, 3, 100, pagina == 0 ? "123" : "abc", fondo(T_MODO, W_FONDO), W_GRIS);
  wifiTecla(100, 3, 200, "espacio", fondo(' ', W_TECLA), W_GRIS);
  wifiTecla(300, 3, 180, aceptar, tecla == T_LISTO ? W_GRIS : W_TEXTO, W_FONDO);

  if (bx >= 0) {                                   // burbuja con la letra, arriba del dedo
    int x = constrain(bx - 16, 2, 398);
    lienzo.fillSmoothRoundRect(x, by - 104, 80, 100, 18, W_PULSADA);
    t[0] = mayus ? toupper(tecla) : tecla;
    wifiTexto(t, x + 40, by - 54, W_TEXTO, &fonts::FreeSans24pt7b);
  }
  esperarRefresco();
  lienzo.pushSprite(0, 0);
}

// Teclado en pantalla para escribir en 'texto'. Al tocar 'aceptar' muestra 'ocupado' y devuelve 1;
// 0 = tocaron 'volver'; -1 = botón BOOT (salir).
// La tecla vale al levantar el dedo: si caíste en la de al lado, deslizá antes de soltar.
int wifiTeclear(const String& titulo, String& texto, const char* estado, uint32_t colorEstado,
                const char* volver, const char* aceptar, const char* ocupado) {
  int pagina = 0, tecla = T_NADA;
  bool mayus = false;
  uint32_t borradoEn = 0, espera = 0;              // para repetir el borrado
  int apoyoX = 0, apoyoY = 0;                      // dónde se eligió la tecla

  while (tactilApretado()) delay(10);              // el dedo que abrió el teclado
  wifiPintarTeclado(titulo, texto, estado, colorEstado, pagina, mayus, tecla, volver, aceptar);
  while (digitalRead(PIN_BOTON) != LOW) {
    delay(10);
    if (tactilApretado()) {
      if (tecla != T_NADA && tecla != T_BORRAR &&  // al levantar el dedo tiembla: no cambiar de tecla
          abs(tactilX - apoyoX) < 14 && abs(tactilY - apoyoY) < 14) continue;
      int nueva = wifiTeclaEn(tactilX, tactilY, pagina);
      if (nueva == T_BORRAR && (tecla != T_BORRAR || millis() - borradoEn >= espera)) {
        espera = tecla == T_BORRAR ? 90 : 500;     // borra al tocar y sigue si se deja apretado
        borradoEn = millis();
        if (texto.length()) texto = texto.substring(0, texto.length() - 1);
      } else if (nueva == tecla) continue;
      tecla = nueva;
      apoyoX = tactilX;
      apoyoY = tactilY;
    } else if (tecla != T_NADA) {
      if (tecla == T_ATRAS) return 0;
      if (tecla == T_MODO) { pagina = pagina ? 0 : 1; mayus = false; }
      else if (tecla == T_MAYUS) { if (pagina) pagina = 3 - pagina; else mayus = !mayus; }
      else if (tecla == T_LISTO) {
        wifiPintarTeclado(titulo, texto, ocupado, W_GRIS, pagina, mayus, T_NADA, volver, aceptar);
        return 1;
      } else if (tecla != T_BORRAR && texto.length() < 63) {
        texto += (char)(mayus ? toupper(tecla) : tecla);
        mayus = false;                             // mayúscula de una sola letra, como en el celular
      }
      tecla = T_NADA;
    } else continue;
    wifiPintarTeclado(titulo, texto, estado, colorEstado, pagina, mayus, tecla, volver, aceptar);
  }
  return -1;
}

// Pide la clave. true = terminar (conectó o se apretó BOOT); false = volver a la lista.
bool wifiPedirClave(const String& red) {
  String clave;
  const char* estado = "Escribe la clave y toca Conectar";
  uint32_t colorEstado = W_GRIS;
  for (;;) {
    int r = wifiTeclear(red, clave, estado, colorEstado, "Redes", "Conectar", "Conectando...");
    if (r <= 0) return r < 0;
    if (wifiProbar(red, clave)) return true;
    estado = "No pude conectar. Revisa la clave.";
    colorEstado = W_AVISO;
  }
}

// Las pantallas completas (WiFi y ciudad) se arman en 'lienzo' y mientras tanto PIPO espera
bool wifiAbrirPantalla() {
  lienzo.setColorDepth(lgfx::color_depth_t::rgb565_nonswapped);   // así pushSprite copia sin convertir
  lienzo.setPsram(true);
  if (!lienzo.createSprite(480, 800)) { Serial.println("Sin memoria para la pantalla completa"); return false; }
  disableLoopWDT();
  return true;
}

void wifiCerrarPantalla() {
  while (tactilApretado() || digitalRead(PIN_BOTON) == LOW) delay(10);
  lienzo.deleteSprite();
  lcd.fillScreen(0);
  wifiBotonDibujado = -1;
  enableLoopWDT();
}

// Pantalla completa de WiFi. Vuelve cuando conecta o cuando se toca "Volver".
void pantallaWifi() {
  if (!hostedIsInitialized()) {                    // insistir con un chip que no responde puede reiniciar
    spr.fillScreen(COLOR_FONDO);
    estiloTexto(&fonts::Font2, 1, rgb(200, 200, 210));
    spr.drawString("El chip WiFi no responde", ANCHO / 2, 110);
    spr.drawString("Apaga y vuelve a encender", ANCHO / 2, 135);
    mostrar();
    delay(3000);
    return;
  }
  if (!wifiAbrirPantalla()) return;
  for (;;) {
    bool sinClave = false;
    String red = wifiElegirRed(sinClave);
    if (!red.length()) break;
    if (sinClave ? wifiProbar(red, "") : wifiPedirClave(red)) break;
  }
  if (WiFi.status() != WL_CONNECTED) wifiConfigurado = wifiConectarGuardada();   // la de antes
  wifiCerrarPantalla();
}
