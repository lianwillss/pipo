// =====================================================================
//  CIUDAD DEL CLIMA: se escribe en el teclado y se elige de una lista.
//  Queda guardada en PIPO.
// =====================================================================
#pragma once

bool pedirCiudad = false;            // lo marca un toque en el modo reloj

struct Lugar { String nombre, zona; float lat, lon; };

String codificarUrl(const String& s) {
  String r;
  char b[4];
  for (size_t i = 0; i < s.length(); i++) {
    uint8_t c = s[i];
    if (isalnum(c)) r += (char)c;
    else { snprintf(b, sizeof(b), "%%%02X", c); r += b; }
  }
  return r;
}

// Pasa a 'l' los resultados de Open-Meteo cuya región contenga 'filtro' ("" = todos), sin repetir
void agregarCiudades(const String& s, const char* filtro, Lugar* l, int& n, int maximo) {
  for (int k = s.indexOf("{\"id\":"); k >= 0 && n < maximo;) {      // cada resultado empieza así
    int sig = s.indexOf("{\"id\":", k + 1);
    int fin = sig < 0 ? (int)s.length() : sig;
    String region = leerTexto(s, "\"admin1\":\"", k, fin);
    // debajo del nombre: en las del país, comuna y región; en el resto, región y país
    bool deAca = leerTexto(s, "\"country_code\":\"", k, fin) == PAIS;
    String nombre = sinTildes(leerTexto(s, "\"name\":\"", k, fin));
    String antes = sinTildes(deAca ? leerTexto(s, "\"admin3\":\"", k, fin) : region);
    String despues = sinTildes(deAca ? region : leerTexto(s, "\"country\":\"", k, fin));
    if (antes == nombre) antes = "";
    despues.replace("Region Metropolitana de Santiago de Chile", antes.length() ? "RM" : "Region Metropolitana");
    String zona = antes.length() && despues.length() ? antes + ", " + despues : antes + despues;
    bool sirve = !*filtro || region.indexOf(filtro) >= 0;
    for (int i = 0; i < n; i++) sirve = sirve && (l[i].nombre != nombre || l[i].zona != zona);
    if (sirve) {
      l[n] = { nombre, zona, leerNumero(s, "\"latitude\":", k), leerNumero(s, "\"longitude\":", k) };
      n++;
    }
    k = sig;
  }
}

// Ciudades con ese nombre: comunas de Santiago, resto del país y resto del mundo.
// Devuelve cuántas hay, o -1 si no pudo buscar.
int buscarCiudades(const String& texto, Lugar* l, int maximo) {
  String url = "https://geocoding-api.open-meteo.com/v1/search?language=es&name=" + codificarUrl(texto);
  String pais, mundo;
  if (!bajar(url + "&count=10&countryCode=" PAIS, pais) || !bajar(url + "&count=6", mundo)) return -1;
  int n = 0;
  agregarCiudades(pais, "Metropolitana", l, n, maximo);
  agregarCiudades(pais, "", l, n, maximo);
  agregarCiudades(mundo, "", l, n, maximo);
  return n;
}

// Lista de resultados. Devuelve el elegido, -1 = volver al teclado, -2 = botón BOOT
int ciudadElegir(const Lugar* l, int n) {
  lienzo.fillScreen(W_FONDO);
  wifiTexto("Elige tu ciudad", 24, 52, W_TEXTO, &fonts::FreeSans24pt7b, textdatum_t::middle_left);
  if (n == 0) wifiTexto("No encontre esa ciudad", 240, 390, W_GRIS);
  for (int i = 0; i < n; i++) {
    int y = 100 + i * 96;
    wifiTexto(wifiRecortar(l[i].nombre, 432, false).c_str(), 24, y + 34, W_TEXTO, &fonts::FreeSans18pt7b,
              textdatum_t::middle_left);
    wifiTexto(l[i].zona.substring(0, 38).c_str(), 24, y + 70, W_GRIS, &fonts::FreeSans12pt7b,
              textdatum_t::middle_left);
    lienzo.drawFastHLine(24, y + 95, 432, W_TECLA);
  }
  lienzo.fillSmoothRoundRect(132, 704, 216, 68, 34, W_TECLA);
  wifiTexto("Volver", 240, 738);
  esperarRefresco();
  lienzo.pushSprite(0, 0);

  int x, y;
  while (wifiEsperarToque(x, y)) {
    if (y >= 696) return -1;
    int i = (y - 100) / 96;
    if (y >= 100 && i < n) return i;
  }
  return -2;
}

// Pantalla completa para elegir la ciudad del clima
void pantallaCiudad() {
  if (!wifiAbrirPantalla()) return;
  String texto;
  const char* estado = "Escribe tu ciudad y toca Buscar";
  uint32_t color = W_GRIS;
  while (wifiTeclear("Ciudad del clima", texto, estado, color, "Salir", "Buscar", "Buscando...") == 1) {
    Lugar lugares[6];
    int n = buscarCiudades(texto, lugares, 6);
    int i = n < 0 ? -1 : ciudadElegir(lugares, n);
    estado = n < 0 ? "No pude buscar. Revisa internet." : "Escribe tu ciudad y toca Buscar";
    color = n < 0 ? W_AVISO : W_GRIS;
    if (i == -1) continue;                         // volver al teclado
    if (i >= 0) fijarCiudad(lugares[i].lat, lugares[i].lon, lugares[i].nombre);
    break;
  }
  wifiCerrarPantalla();
}
