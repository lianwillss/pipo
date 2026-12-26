// =====================================================================
//  WIFI, HORA Y CLIMA (Open-Meteo, gratis y sin registrarse)
// =====================================================================
#pragma once

volatile bool  climaOk     = false;
volatile float climaTemp   = 0;
volatile int   climaCodigo = -1;     // código del clima (WMO)
volatile bool  climaEsDia  = true;
volatile float climaSensacion = 0;   // cómo se siente la temperatura
volatile uint32_t climaCuando = 0;   // cuándo llegó el último dato
bool wifiConfigurado = false;
extern Preferences prefs;            // está en juego.h

// De dónde es el clima: la ciudad de config.h o la que se elija en la pantalla (queda guardada)
volatile float climaLat = LATITUD, climaLon = LONGITUD;
char climaCiudad[32] = CIUDAD;
volatile bool climaPedido = false;               // cambió la ciudad: traer el clima ya

// Pronóstico del día (máxima, mínima y lluvia)
volatile bool  pronOk = false;
volatile float pronMax = 0, pronMin = 0, pronLluvia = 0;
volatile int   pronCodigo = -1;

// Clima de las próximas horas (alertas)
const int HORAS_PRON = 4;
volatile int   horaH[HORAS_PRON];            // hora del día (0-23)
volatile float horaTemp[HORAS_PRON], horaLluvia[HORAS_PRON];
volatile int   horaCodigo[HORAS_PRON];
volatile int   horasOk = 0;                  // cuántas horas válidas hay
volatile uint32_t climaVersion = 0;          // sube cada vez que llega clima nuevo

// Dólar en pesos chilenos (cl.dolarapi.com)
volatile bool  dolarOk = false;
volatile float dolarCompra = 0, dolarVenta = 0;
volatile uint32_t dolarVersion = 0, dolarCuando = 0;

bool esLluvia(int c)   { return (c >= 51 && c <= 67) || (c >= 80 && c <= 82) || c >= 95; }
bool esTormenta(int c) { return c >= 95; }
bool esNublado(int c)  { return c == 2 || c == 3; }
bool esNiebla(int c)   { return c == 45 || c == 48; }
bool esNieve(int c)    { return (c >= 71 && c <= 77) || c == 85 || c == 86; }

const char* descripcionClima(int c) {
  if (c < 0)          return "Sin datos";
  if (c == 0)         return "Despejado";
  if (c == 1)         return "Casi despejado";
  if (c == 2)         return "Algo nublado";
  if (c == 3)         return "Nublado";
  if (esNiebla(c))    return "Niebla";
  if (c >= 51 && c <= 57) return "Llovizna";
  if (esTormenta(c))  return "Tormenta";
  if (c >= 80 && c <= 82) return "Chubascos";
  if (esLluvia(c))    return "Lluvia";
  if (esNieve(c))     return "Nieve";
  return "Variable";
}

bool lloviendo() { return climaOk && esLluvia(climaCodigo); }

// Devuelve la hora actual (false si todavía no se sabe)
bool obtenerHora(struct tm& t) {
  if (!wifiConfigurado) return false;
  return getLocalTime(&t, 0);
}

float leerNumero(const String& s, const char* clave, int desde) {
  int k = s.indexOf(clave, desde);
  if (k < 0) return NAN;
  k += strlen(clave);
  return s.substring(k).toFloat();
}

// Lee los primeros n números de una lista JSON: "clave":[1.5,2,null,...]
int leerLista(const String& s, const char* clave, int desde, float* out, int n) {
  int k = s.indexOf(clave, desde);
  if (k < 0) return 0;
  k += strlen(clave);
  int fin = s.indexOf(']', k);
  if (fin < 0) return 0;
  int i = 0;
  while (i < n && k < fin) {
    int coma = s.indexOf(',', k);
    int hasta = (coma < 0 || coma > fin) ? fin : coma;
    String item = s.substring(k, hasta);
    item.trim();
    out[i++] = (item == "null" || item.length() == 0) ? NAN : item.toFloat();
    k = hasta + 1;
  }
  return i;
}

// Lee "clave":"texto" (devuelve "" si no está antes de 'hasta')
String leerTexto(const String& s, const char* clave, int desde, int hasta) {
  int k = s.indexOf(clave, desde);
  if (k < 0 || k >= hasta) return "";
  k += strlen(clave);
  int fin = s.indexOf('"', k);
  return fin < 0 ? String("") : s.substring(k, fin);
}

// La letra de la pantalla no tiene tildes ni eñes: "Ñuñoa" se muestra "Nunoa"
String sinTildes(const String& s) {
  static const char TABLA[] = "AAAAAAACEEEEIIIIDNOOOOOxOUUUUYPsaaaaaaaceeeeiiiidnooooo/ouuuuypy";
  String r;
  for (size_t i = 0; i < s.length(); i++) {
    uint8_t c = s[i];
    if (c == 0xC3 && i + 1 < s.length()) r += TABLA[(uint8_t)s[++i] & 0x3F];   // UTF-8: Á a ÿ
    else if (c < 128) r += (char)c;
  }
  return r;
}

// Descarga una dirección https. false = no se pudo
bool bajar(const String& url, String& s) {
  WiFiClientSecure cliente;
  cliente.setInsecure();
  HTTPClient http;
  http.setConnectTimeout(8000);
  http.setTimeout(8000);
  if (!http.begin(cliente, url)) return false;
  int codigo = http.GET();
  if (codigo == 200) s = http.getString();
  else Serial.printf("Error %d al consultar %s\n", codigo, url.substring(8, url.indexOf('/', 8)).c_str());
  http.end();
  return codigo == 200;
}

// Pone la hora local con el desfase que informa el pronóstico (así cubre el horario de verano)
void ponerDesfase(long segundos) {
  long m = labs(segundos) / 60;
  char zona[32];
  snprintf(zona, sizeof(zona), "<%c%02ld%02ld>%s%ld:%02ld", segundos < 0 ? '-' : '+', m / 60, m % 60,
           segundos < 0 ? "" : "-", m / 60, m % 60);
  setenv("TZ", zona, 1);
  tzset();
}

// Ciudad elegida en la pantalla
void fijarCiudad(float lat, float lon, const String& nombre) {
  prefs.putFloat("lat", lat);
  prefs.putFloat("lon", lon);
  prefs.putString("ciudad", nombre);
  climaLat = lat;
  climaLon = lon;
  strlcpy(climaCiudad, nombre.c_str(), sizeof(climaCiudad));
  climaOk = false;                                   // lo que había es de otro lugar
  pronOk = false;
  horasOk = 0;
  climaPedido = true;
}

bool actualizarClima() {
  String s;
  if (!bajar(String("https://api.open-meteo.com/v1/forecast?latitude=") + String(climaLat, 4) +
             "&longitude=" + String(climaLon, 4) +
             "&current=temperature_2m,apparent_temperature,weather_code,is_day"
             "&hourly=temperature_2m,precipitation_probability,weather_code&forecast_hours=4"
             "&daily=temperature_2m_max,temperature_2m_min,precipitation_probability_max,weather_code"
             "&forecast_days=1&timezone=auto", s)) return false;
  if (climaPedido) return false;                     // cambió la ciudad mientras llegaba
  float desfase = leerNumero(s, "\"utc_offset_seconds\":", 0);
  if (!isnan(desfase)) ponerDesfase(desfase);
  int i = s.indexOf("\"current\":{");
  if (i < 0) return false;
  float temp = leerNumero(s, "\"temperature_2m\":", i);
  float sens = leerNumero(s, "\"apparent_temperature\":", i);
  float wc   = leerNumero(s, "\"weather_code\":", i);
  float dia  = leerNumero(s, "\"is_day\":", i);
  if (isnan(temp) || isnan(wc)) return false;
  climaTemp      = temp;
  climaSensacion = isnan(sens) ? temp : sens;
  climaCodigo    = (int)wc;
  climaEsDia     = isnan(dia) ? true : dia > 0.5f;
  climaCuando    = millis();
  climaOk        = true;
  Serial.printf("Clima: %.1f C, %s\n", temp, descripcionClima((int)wc));

  int h = s.indexOf("\"hourly\":{");
  if (h >= 0) {
    float tt[HORAS_PRON], pp[HORAS_PRON], cc[HORAS_PRON];
    int n = leerLista(s, "\"temperature_2m\":[", h, tt, HORAS_PRON);
    leerLista(s, "\"precipitation_probability\":[", h, pp, HORAS_PRON);
    leerLista(s, "\"weather_code\":[", h, cc, HORAS_PRON);
    int t0 = s.indexOf("\"time\":[", h);
    for (int k = 0; k < n; k++) {
      int hh = -1;
      if (t0 >= 0) {                                 // cada hora viene como "2026-11-19T14:00"
        int q = t0 + 8;
        for (int salto = 0; salto <= k && q > 0; salto++) q = s.indexOf('T', q + 1);
        if (q > 0) hh = s.substring(q + 1, q + 3).toInt();
      }
      horaH[k] = hh;
      horaTemp[k] = tt[k];
      horaLluvia[k] = isnan(pp[k]) ? 0 : pp[k];
      horaCodigo[k] = isnan(cc[k]) ? -1 : (int)cc[k];
    }
    horasOk = n;
  }
  climaVersion++;
  int d = s.indexOf("\"daily\":{");
  if (d >= 0) {
    float mx = leerNumero(s, "\"temperature_2m_max\":[", d);
    float mn = leerNumero(s, "\"temperature_2m_min\":[", d);
    float ll = leerNumero(s, "\"precipitation_probability_max\":[", d);
    float co = leerNumero(s, "\"weather_code\":[", d);
    if (!isnan(mx) && !isnan(mn)) {
      pronMax = mx; pronMin = mn;
      pronLluvia = isnan(ll) ? 0 : ll;
      pronCodigo = isnan(co) ? -1 : (int)co;
      pronOk = true;
    }
  }
  return true;
}

void actualizarDolar() {
  WiFiClientSecure cliente;
  cliente.setInsecure();
  HTTPClient http;
  if (!http.begin(cliente, "https://cl.dolarapi.com/v1/cotizaciones/usd")) return;
  int codigo = http.GET();
  if (codigo == 200) {
    String s = http.getString();
    float c = leerNumero(s, "\"compra\":", 0);
    float v = leerNumero(s, "\"venta\":", 0);
    if (!isnan(v) && v > 0) {
      dolarCompra = isnan(c) ? 0 : c;
      dolarVenta = v;
      dolarOk = true;
      dolarCuando = millis();
      dolarVersion++;
      Serial.printf("Dolar: %.0f / %.0f\n", dolarCompra, dolarVenta);
    }
  } else {
    Serial.printf("Dolar: error %d\n", codigo);
  }
  http.end();
}

// Corre en segundo plano (en el otro núcleo) para no trabar la animación
void tareaClima(void*) {
  bool avisado = false;
  uint32_t proxClima = 0, proxDolar = 0;
  for (;;) {
    if (WiFi.status() == WL_CONNECTED) {
      if (!avisado) {
        Serial.print("WiFi conectado. IP: ");
        Serial.println(WiFi.localIP());
        avisado = true;
      }
      if (climaPedido) { climaPedido = false; proxClima = millis(); }
      uint32_t ahora = millis();
      if ((int32_t)(ahora - proxClima) >= 0) {
        bool bien = actualizarClima();
        proxClima = millis() + (bien ? 15UL * 60 * 1000 : 60UL * 1000);   // cada 15 min
      }
      if ((int32_t)(ahora - proxDolar) >= 0) {
        actualizarDolar();
        proxDolar = millis() + (dolarOk ? 10UL * 60 * 1000 : 2UL * 60 * 1000); // cada 10 min
      }
      vTaskDelay(pdMS_TO_TICKS(500));
    } else {
      avisado = false;
      vTaskDelay(pdMS_TO_TICKS(5000));
    }
  }
}

#include "c6.h"                                     // actualiza el chip WiFi si hace falta

// Conecta con la red guardada desde la pantalla (o la de config.h). false = no hay ninguna.
bool wifiConectarGuardada() {
  String red = prefs.getString("ssid", ""), clave = prefs.getString("clave", "");
  if (!red.length() && strcmp(WIFI_SSID, "TU_WIFI") != 0) { red = WIFI_SSID; clave = WIFI_PASS; }
  if (!red.length() || !hostedIsInitialized()) return false;
  WiFi.begin(red.c_str(), clave.c_str());
  Serial.printf("Conectando al WiFi \"%s\"...\n", red.c_str());
  return true;
}

void iniciarRed() {
  // Freno contra bucles: si la placa se reinició sola 3 veces seguidas, esta vez arranca sin WiFi
  esp_reset_reason_t motivo = esp_reset_reason();
  bool solo = motivo == ESP_RST_SW || motivo == ESP_RST_PANIC || motivo == ESP_RST_INT_WDT ||
              motivo == ESP_RST_TASK_WDT || motivo == ESP_RST_WDT;
  int caidas = solo ? prefs.getInt("caidas", 0) + 1 : 0;
  prefs.putInt("caidas", caidas < 3 ? caidas : 0);

  if (caidas < 3) {
    WiFi.mode(WIFI_STA);                            // se enciende siempre: hace falta para buscar redes
    uint32_t mayor, menor, parche;
    hostedGetSlaveVersion(&mayor, &menor, &parche);
    Serial.printf("ESP32-C6: firmware %lu.%lu.%lu\n", mayor, menor, parche);
    actualizarC6();
    wifiConfigurado = wifiConectarGuardada();
  }
  configTzTime(ZONA_HORARIA, "pool.ntp.org", "time.google.com");   // además inicia la red para la web
  if (prefs.isKey("lat")) {                          // ciudad elegida en la pantalla
    climaLat = prefs.getFloat("lat");
    climaLon = prefs.getFloat("lon");
    strlcpy(climaCiudad, prefs.getString("ciudad").c_str(), sizeof(climaCiudad));
  }
  xTaskCreatePinnedToCore(tareaClima, "clima", 10240, NULL, 1, NULL, 0);
}
