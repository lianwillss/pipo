// =====================================================================
//  PANTALLA "MAS": temporizador, color de ojos, brillo, clima, dólar,
//  listas y WiFi, todo con el dedo (antes solo estaba en el panel web).
// =====================================================================
#pragma once

const uint32_t COLORES_OJOS[8] = { 0x00E6FF, 0x3B82F6, 0xA855F7, 0xFF5FA2,
                                   0xFF5A5A, 0xFF9F0A, 0xFFD60A, 0x30D158 };
const int PRESETS_MIN[4] = { 1, 5, 10, 15 };
enum AccionMas { MAS_NADA, MAS_CERRAR, MAS_CIUDAD, MAS_DOLAR, MAS_WIFI, MAS_LISTA, MAS_TIMER };

void masTitulo(const char* texto) {
  lienzo.fillScreen(0);
  wifiTexto(texto, 28, 56, UI_TEXTO, &fonts::FreeSansBold24pt7b, textdatum_t::middle_left);
  lienzo.fillSmoothCircle(432, 56, 30, UI_TARJETA);              // cerrar
  lienzo.drawWideLine(421, 45, 443, 67, 2.4f, UI_TEXTO);
  lienzo.drawWideLine(443, 45, 421, 67, 2.4f, UI_TEXTO);
}

bool masEnCerrar(int x, int y) { return x >= 390 && y < 100; }

void masBoton(int x, int y, int w, int h, const char* titulo, const String& detalle) {
  lienzo.fillSmoothRoundRect(x, y, w, h, 24, UI_TARJETA);
  wifiTexto(titulo, x + 20, y + 34, UI_TEXTO, &fonts::FreeSansBold12pt7b, textdatum_t::middle_left);
  wifiTexto(detalle.c_str(), x + 20, y + 68, UI_GRIS, &fonts::FreeSans12pt7b, textdatum_t::middle_left);
}

void masDibujar() {
  masTitulo("Mas");
  uint32_t suave = mezclar(UI_TARJETA, COLOR_OJO, 0.18f);

  wifiTexto("Temporizador", 28, 128, UI_GRIS, &fonts::FreeSans12pt7b, textdatum_t::middle_left);
  for (int i = 0; i < 4; i++) {
    int x = 24 + i * 111;
    lienzo.fillSmoothRoundRect(x, 150, 99, 76, 24, UI_TARJETA);
    char b[8];
    snprintf(b, sizeof(b), "%d min", PRESETS_MIN[i]);
    wifiTexto(b, x + 50, 189, UI_TEXTO, &fonts::FreeSansBold12pt7b);
  }

  wifiTexto("Color de los ojos", 28, 262, UI_GRIS, &fonts::FreeSans12pt7b, textdatum_t::middle_left);
  for (int i = 0; i < 8; i++) {
    int cx = 51 + i * 54;
    if (colorOjosHex == COLORES_OJOS[i]) lienzo.fillSmoothCircle(cx, 310, 26, UI_TEXTO);
    lienzo.fillSmoothCircle(cx, 310, 22, 0);
    uint32_t c = COLORES_OJOS[i];
    lienzo.fillSmoothCircle(cx, 310, 19, rgb(c >> 16 & 255, c >> 8 & 255, c & 255));
  }

  wifiTexto("Brillo", 28, 372, UI_GRIS, &fonts::FreeSans12pt7b, textdatum_t::middle_left);
  lienzo.fillSmoothRoundRect(24, 394, 432, 56, 28, UI_TARJETA);
  int ancho = 56 + (brillo - 10) * 376 / 245;
  lienzo.fillSmoothRoundRect(24, 394, ancho, 56, 28, mezclar(UI_TARJETA, COLOR_OJO, 0.55f));
  lienzo.fillSmoothCircle(24 + ancho - 28, 422, 20, UI_TEXTO);

  String clima = sinTildes(String(climaCiudad));
  String dolar = dolarOk ? "$" + dinero(dolarVenta) : String("Sin datos");
  String compras = itemsCant[1] ? String(itemsCant[1]) + (itemsCant[1] == 1 ? " cosa" : " cosas") : String("Vacia");
  String notas = itemsCant[0] ? String(itemsCant[0]) + (itemsCant[0] == 1 ? " nota" : " notas") : String("Vacia");
  masBoton(24, 476, 210, 100, "Ciudad", wifiRecortar(clima, 170, false));
  masBoton(246, 476, 210, 100, "Dolar", dolar);
  masBoton(24, 588, 210, 100, "Compras", compras);
  masBoton(246, 588, 210, 100, "Notas", notas);
  bool wifi = WiFi.status() == WL_CONNECTED;
  lienzo.fillSmoothRoundRect(24, 700, 432, 80, 24, UI_TARJETA);
  wifiTexto("WiFi", 44, 740, UI_TEXTO, &fonts::FreeSansBold12pt7b, textdatum_t::middle_left);
  wifiTexto(wifi ? WiFi.localIP().toString().c_str() : "Sin conexion", 400, 740, UI_GRIS,
            &fonts::FreeSans12pt7b, textdatum_t::middle_right);
  lienzo.fillSmoothCircle(428, 740, 7, wifi ? UI_VERDE : 0xFF9F0A);
  lienzo.pushSprite(0, 0);
}

// Hay que volver a la cara: BOOT, 30 s sin tocar o sonó el temporizador
bool masSalir(uint32_t desde) {
  return digitalRead(PIN_BOTON) == LOW || millis() - desde > 30000 ||
         (timerActivo && (int32_t)(millis() - timerFin) >= 0);
}

// Lista de compras o notas: tocar una la tacha
void masLista(int l) {
  int pagina = 0;
  const int POR_PAGINA = 7;
  for (;;) {
    int paginas = max(1, (itemsCant[l] + POR_PAGINA - 1) / POR_PAGINA);
    pagina = min(pagina, paginas - 1);
    masTitulo(l ? "Compras" : "Notas");
    if (!itemsCant[l]) {
      wifiTexto("Nada anotado", 240, 330, UI_TEXTO, &fonts::FreeSans18pt7b);
      wifiTexto("Agrega desde el panel web:", 240, 382, UI_GRIS, &fonts::FreeSans12pt7b);
      wifiTexto("http://" NOMBRE_RED ".local", 240, 418, UI_GRIS, &fonts::FreeSans12pt7b);
    }
    for (int i = 0; i < POR_PAGINA && pagina * POR_PAGINA + i < itemsCant[l]; i++) {
      int y = 112 + i * 84;
      lienzo.fillSmoothRoundRect(24, y, 432, 72, 22, UI_TARJETA);
      lienzo.fillSmoothCircle(62, y + 36, 14, COLOR_OJO);
      lienzo.fillSmoothCircle(62, y + 36, 11, UI_TARJETA);
      wifiTexto(wifiRecortar(sinTildes(items[l][pagina * POR_PAGINA + i]), 340, false).c_str(), 94, y + 37,
                UI_TEXTO, &fonts::FreeSans18pt7b, textdatum_t::middle_left);
    }
    if (paginas > 1) {
      lienzo.fillSmoothRoundRect(132, 714, 216, 62, 31, UI_TARJETA);
      char b[24];
      snprintf(b, sizeof(b), "Mas (%d/%d)", pagina + 1, paginas);
      wifiTexto(b, 240, 746, UI_TEXTO, &fonts::FreeSans12pt7b);
    }
    lienzo.pushSprite(0, 0);

    uint32_t desde = millis();
    while (tactilApretado()) delay(10);
    while (!tactilApretado()) {
      if (masSalir(desde)) return;
      webLoop();
      delay(10);
    }
    int x = tactilX, y = tactilY;
    if (masEnCerrar(x, y)) return;
    if (y >= 700) { pagina = (pagina + 1) % paginas; continue; }
    int i = (y - 112) / 84;
    if (y >= 112 && i < POR_PAGINA) listaBorrar(l, pagina * POR_PAGINA + i);
  }
}

// Pantalla completa "Mas". Vuelve al tocar la X, con BOOT, tras 30 s sin tocar o si suena el timer.
void pantallaMas() {
  if (!wifiAbrirPantalla()) return;
  AccionMas accion = MAS_NADA;
  int lista = 0, minutos = 0;
  masDibujar();
  while (tactilApretado()) delay(10);
  uint32_t ultimo = millis();
  bool antes = false, ajustandoBrillo = false;
  while (accion == MAS_NADA) {
    webLoop();                                          // el panel web sigue andando
    bool dedo = tactilApretado();
    if (masSalir(ultimo)) break;
    bool nuevo = dedo && !antes;
    antes = dedo;
    if (!dedo) { delay(10); continue; }

    int x = tactilX, y = tactilY;
    if (nuevo) ajustandoBrillo = y >= 390 && y < 460;
    if (ajustandoBrillo) {                              // el brillo se puede arrastrar
      brillo = constrain(10 + (x - 52) * 245 / 376, 10, 255);
      lcd.setBrightness(brillo);
      masDibujar();
    } else if (nuevo) {
      if (masEnCerrar(x, y)) accion = MAS_CERRAR;
      else if (y >= 146 && y < 232) { minutos = PRESETS_MIN[constrain((x - 18) / 111, 0, 3)]; accion = MAS_TIMER; }
      else if (y >= 280 && y < 345) {
        aplicarColorOjos(COLORES_OJOS[constrain((x - 24) / 54, 0, 7)]);
        prefs.putUInt("colorOjos", colorOjosHex);
        if (imagenActual == "logo") cargarImagen("logo");
        masDibujar();
      }
      else if (y >= 476 && y < 576) accion = x < 240 ? MAS_CIUDAD : MAS_DOLAR;
      else if (y >= 588 && y < 688) { lista = x < 240 ? 1 : 0; accion = MAS_LISTA; }
      else if (y >= 700) accion = MAS_WIFI;
    }
    ultimo = millis();
    delay(10);
  }
  if (accion == MAS_LISTA) masLista(lista);
  wifiCerrarPantalla();
  uint32_t ahora = millis();
  if (accion == MAS_TIMER) timerIniciar(minutos * 60L, "");
  if (accion == MAS_DOLAR) { cambiarModo(MODO_MASCOTA, ahora); mostrarMensaje(textoDolar(), 8000); }
  if (accion == MAS_CIUDAD) pedirCiudad = true;
  if (accion == MAS_WIFI) pedirWifi = true;
}
