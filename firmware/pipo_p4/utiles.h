// =====================================================================
//  ÚTILES DEL DÍA A DÍA
//  Cola de mensajes, dólar, alertas de clima, notas rápidas,
//  lista de compras y aviso del día de descuentos del súper.
// =====================================================================
#pragma once

// ------------------------ cola de mensajes -----------------------------
// Muestra varios globitos uno detrás de otro sin pisarse.
const int MAX_COLA = 8;
String colaTexto[MAX_COLA];
uint32_t colaMs[MAX_COLA];
int colaCant = 0;

void encolarMensaje(const String& texto, uint32_t ms) {
  if (colaCant >= MAX_COLA || texto.length() == 0) return;
  colaTexto[colaCant] = texto;
  colaMs[colaCant] = ms;
  colaCant++;
}

void colaActualizar(uint32_t ahora) {
  if (colaCant == 0 || (int32_t)(mensajeHasta - ahora) > 0) return;
  mostrarMensaje(colaTexto[0], colaMs[0]);
  for (int i = 1; i < colaCant; i++) { colaTexto[i - 1] = colaTexto[i]; colaMs[i - 1] = colaMs[i]; }
  colaCant--;
  colaTexto[colaCant] = "";
}

// Avisa algo: globito + carita de sorpresa + LED (si está en modo mascota)
void avisar(const String& texto, uint32_t ms, uint8_t r, uint8_t g, uint8_t b) {
  encolarMensaje(texto, ms);
  alertaLed(4000, r, g, b);
  if (!esDeNoche()) sonar(SONIDO_AVISO);
  uint32_t ahora = millis();
  if (modo == MODO_MASCOTA) {
    ponerHumorTemporal(SORPRENDIDO, 1200);
    ultimaInteraccion = ahora;
  }
}

// --------------------------- ajustes -----------------------------------
bool alertasClima = true;     // "en una hora llueve", "baja la temperatura"
bool avisoDolar = true;       // si el dólar se mueve mucho en el día
float dolarUmbral = 2.0f;     // % de movimiento para avisar
bool superActivo = true;      // aviso del día de descuentos del súper
int superDia = 1;             // 0 = domingo, 1 = lunes ... 6 = sábado

String dinero(float v) {      // 12345.6 -> "12.346"
  long n = lroundf(v);
  String s = String(labs(n)), r = "";
  int c = 0;
  for (int i = s.length() - 1; i >= 0; i--) {
    r = String(s[i]) + r;
    if (++c % 3 == 0 && i > 0) r = String(".") + r;
  }
  return String(n < 0 ? "-" : "") + r;
}

// ----------------------------- dólar -----------------------------------
uint32_t dolarVisto = 0;
float dolarRef = 0;           // primer valor del día (para medir el movimiento)
int dolarRefDia = -1;

String textoDolar() {
  if (!dolarOk) return "Todavia no se el dolar";
  return "Dolar $" + dinero(dolarVenta) + " (compra $" + dinero(dolarCompra) + ")";
}

void dolarRevisar() {
  if (dolarVersion == dolarVisto) return;
  dolarVisto = dolarVersion;
  struct tm t;
  int dia = obtenerHora(t) ? t.tm_yday : -2;
  if (dia != dolarRefDia || dolarRef <= 0) { dolarRefDia = dia; dolarRef = dolarVenta; return; }
  float mov = (dolarVenta - dolarRef) * 100.0f / dolarRef;
  if (avisoDolar && fabsf(mov) >= dolarUmbral && !esDeNoche()) {
    char b[60];
    snprintf(b, sizeof(b), "Ojo! El dolar %s %.1f%%: $%s", mov > 0 ? "subio" : "bajo", fabsf(mov), dinero(dolarVenta).c_str());
    avisar(b, 10000, 0, 255, 120);
    dolarRef = dolarVenta;    // el próximo aviso se mide desde acá
  }
}

// ------------------------- alertas de clima ----------------------------
uint32_t climaVisto = 0;
uint32_t ultimaAlertaLluvia = 0, ultimaAlertaFrio = 0;
bool yaAvisoLluvia = false, yaAvisoFrio = false;

// Devuelve la alerta de las próximas horas ("" si no hay)
String alertaClima(bool soloLluvia = false, bool* esLluviaOut = nullptr) {
  if (!climaOk || horasOk < 2) return "";
  bool llueveAhora = esLluvia(climaCodigo);
  for (int k = 1; k < horasOk; k++) {                 // k = 1: la hora que viene
    if (!llueveAhora && (horaLluvia[k] >= 60 || esLluvia(horaCodigo[k]))) {
      if (esLluviaOut) *esLluviaOut = true;
      char b[60];
      if (k == 1) snprintf(b, sizeof(b), "En una hora puede llover (%d%%). Paraguas!", (int)horaLluvia[k]);
      else        snprintf(b, sizeof(b), "A las %d puede llover (%d%%)", horaH[k], (int)horaLluvia[k]);
      return b;
    }
  }
  if (soloLluvia) return "";
  float minT = climaTemp; int kMin = -1;
  for (int k = 1; k < horasOk; k++) if (!isnan(horaTemp[k]) && horaTemp[k] < minT) { minT = horaTemp[k]; kMin = k; }
  if (kMin > 0 && (climaTemp - minT >= 5 || (minT <= 8 && climaTemp > 8))) {
    if (esLluviaOut) *esLluviaOut = false;
    char b[60];
    snprintf(b, sizeof(b), "A las %d baja a %d grados, lleva chaqueta", horaH[kMin], (int)lroundf(minT));
    return b;
  }
  return "";
}

void climaRevisar(uint32_t ahora) {
  if (climaVersion == climaVisto) return;
  climaVisto = climaVersion;
  if (!alertasClima || esDeNoche()) return;
  bool lluvia = false;
  String a = alertaClima(false, &lluvia);
  if (a.length() == 0) { yaAvisoLluvia = yaAvisoFrio = false; return; }
  // no repetir la misma alerta en 3 horas
  if (lluvia) {
    if (yaAvisoLluvia && ahora - ultimaAlertaLluvia < 3UL * 3600000) return;
    yaAvisoLluvia = true; ultimaAlertaLluvia = ahora;
    avisar(a, 12000, 60, 120, 255);
  } else {
    if (yaAvisoFrio && ahora - ultimaAlertaFrio < 4UL * 3600000) return;
    yaAvisoFrio = true; ultimaAlertaFrio = ahora;
    avisar(a, 12000, 120, 200, 255);
  }
}

// ---------------------- notas y lista de compras -----------------------
const int MAX_ITEMS = 20;
const char* ARCHIVO_LISTA[2] = { "/notas.txt", "/compras.txt" };
String items[2][MAX_ITEMS];
int itemsCant[2] = { 0, 0 };

int listaIndice(const String& nombre) { return nombre == "compras" ? 1 : (nombre == "notas" ? 0 : -1); }

void listaGuardar(int l) {
  if (!fsOk) return;
  File f = LittleFS.open(ARCHIVO_LISTA[l], "w");
  if (!f) return;
  for (int i = 0; i < itemsCant[l]; i++) f.println(items[l][i]);
  f.close();
}

void listaCargar(int l) {
  itemsCant[l] = 0;
  if (!fsOk || !LittleFS.exists(ARCHIVO_LISTA[l])) return;
  File f = LittleFS.open(ARCHIVO_LISTA[l], "r");
  while (f && f.available() && itemsCant[l] < MAX_ITEMS) {
    String linea = f.readStringUntil('\n');
    linea.trim();
    if (linea.length()) items[l][itemsCant[l]++] = linea;
  }
  if (f) f.close();
}

bool listaAgregar(int l, String texto) {
  texto.replace("\n", " "); texto.replace("\r", " "); texto.trim();
  if (texto.length() == 0 || itemsCant[l] >= MAX_ITEMS) return false;
  for (int i = 0; i < itemsCant[l]; i++) if (items[l][i].equalsIgnoreCase(texto)) return true;  // ya estaba
  items[l][itemsCant[l]++] = texto.substring(0, 46);
  listaGuardar(l);
  return true;
}

void listaBorrar(int l, int i) {
  if (i < 0 || i >= itemsCant[l]) return;
  for (int k = i + 1; k < itemsCant[l]; k++) items[l][k - 1] = items[l][k];
  itemsCant[l]--;
  items[l][itemsCant[l]] = "";
  listaGuardar(l);
}

void listaVaciar(int l) { itemsCant[l] = 0; listaGuardar(l); }

// "yerba, leche, pan" (lo que entre en un globito)
String listaResumen(int l, int largo) {
  String r = "";
  for (int i = 0; i < itemsCant[l]; i++) {
    String sig = String(r.length() ? ", " : "") + items[l][i];
    if ((int)(r.length() + sig.length()) > largo) { r += "..."; break; }
    r += sig;
  }
  return r;
}

// ------------------- día de descuentos del súper -----------------------
int superUltimoDia = -1;
uint32_t carritoHasta = 0;

void superMostrar(uint32_t ahora) {
  avisar(String("Hoy hay descuentos en ") + SUPER_NOMBRE + "!", 9000, 255, 60, 60);
  if (itemsCant[1] > 0) encolarMensaje("Lista: " + listaResumen(1, 50), 10000);
  else encolarMensaje("La lista de compras esta vacia", 6000);
  carritoHasta = ahora + 22000;
}

// Día y hora: se revisa en la mañana (8 a 13 h), una vez por día
bool superTocaHoy(struct tm& t) {
  return superActivo && t.tm_wday == superDia && t.tm_hour >= 8 && t.tm_hour < 13 && t.tm_yday != superUltimoDia;
}

void dibujarCarrito(uint32_t ahora) {
  if ((int32_t)(carritoHasta - ahora) <= 0 || modo != MODO_MASCOTA) return;
  int x = 14, y = 14;
  uint32_t c = rgb(255, 80, 80);
  spr.drawLine(x, y, x + 6, y, c);                       // manija
  spr.drawLine(x + 6, y, x + 10, y + 16, c);
  spr.fillRoundRect(x + 9, y + 5, 24, 13, 3, c);         // canasto
  spr.drawLine(x + 10, y + 18, x + 30, y + 18, c);
  spr.fillCircle(x + 13, y + 23, 3, c);                  // ruedas
  spr.fillCircle(x + 28, y + 23, 3, c);
}

// ------------------------------ general --------------------------------
void utilesIniciar() {           // después de LittleFS.begin
  alertasClima  = prefs.getBool("alClima", true);
  avisoDolar    = prefs.getBool("avDolar", true);
  dolarUmbral   = prefs.getFloat("dolUmbral", 2.0f);
  superActivo   = prefs.getBool("super", true);
  superDia      = prefs.getInt("superDia", 1);
  listaCargar(0);
  listaCargar(1);
}

void utilesActualizar(uint32_t ahora) {
  dolarRevisar();
  climaRevisar(ahora);
  static bool bateriaAvisada = false;            // avisa una vez por descarga
  if (bateriaPct >= 0 && bateriaPct <= 10 && !bateriaAvisada) {
    bateriaAvisada = true;
    avisar("Queda poca bateria, enchufame", 8000, 255, 60, 60);
  }
  if (bateriaPct > 20) bateriaAvisada = false;
  struct tm t;
  if (obtenerHora(t) && superTocaHoy(t) && humor != DURMIENDO && colaCant == 0) {
    superUltimoDia = t.tm_yday;
    superMostrar(ahora);
  }
  colaActualizar(ahora);
}

void utilesDibujar(uint32_t ahora) {
  dibujarCarrito(ahora);
}
