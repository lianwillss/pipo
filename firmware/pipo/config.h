// =====================================================================
//  CONFIGURACIÓN DE PIPO — es lo único que tenés que tocar
// =====================================================================
#pragma once

// ---------- WiFi ----------
// Nombre y clave de tu WiFi. Tiene que ser una red de 2.4 GHz
// (el ESP32-S3 no se conecta a redes de 5 GHz).
// Si lo dejás como "TU_WIFI", PIPO funciona igual, pero sin hora, clima,
// dólar ni panel web.
#define WIFI_SSID   "TU_WIFI"
#define WIFI_PASS   "TU_CLAVE"

// ---------- Nombre en la red ----------
// El panel se abre en http://<NOMBRE_RED>.local  (por defecto: http://pipo.local)
// Si tenés más de un PIPO en la misma casa, poné un nombre distinto a cada uno.
#define NOMBRE_RED  "pipo"

// ---------- Ubicación para el clima ----------
// Buscá tu ciudad en Google Maps, hacé clic derecho sobre ella y copiá los
// dos números que aparecen (latitud, longitud). Ejemplo: Buenos Aires.
#define LATITUD     -34.6037
#define LONGITUD    -58.3816
// Zona horaria (formato POSIX). Argentina: UTC-3 sin horario de verano.
//   Uruguay "<-03>3" · Chile "<-04>4<-03>,M9.1.6/24,M4.1.6/24" · México "CST6"
//   España "CET-1CEST,M3.5.0,M10.5.0/3" · Colombia/Perú "<-05>5"
#define ZONA_HORARIA "<-03>3"

// ---------- Supermercado ----------
// Nombre del súper para el aviso del día de descuentos (sin tildes ni eñes:
// la pantalla de PIPO no las tiene). El día se elige desde el panel web.
#define SUPER_NOMBRE "el super"

// ---------- Pines de la pantalla (ST7789 1.3" 240x240, sin pin CS) ----------
#define PIN_SCLK    21            // pin SCK / SCL de la pantalla
#define PIN_MOSI    47            // pin SDA de la pantalla
#define PIN_RST     -1            // -1 = RES va conectado a 3V3. Si lo conectás a un pin, poné ese número
#define PIN_DC      40            // pin DC de la pantalla
#define PIN_BL      42            // pin BLK (luz de fondo) de la pantalla
#define VELOCIDAD_PANTALLA 20000000   // 20 MHz. Si la imagen sale con rayas o se traba, probá 10000000

// ---------- Botón y LED de la placa ----------
#define PIN_BOTON   0             // botón BOOT de la placa
#define PIN_LED_RGB 48            // LED RGB de la placa (en algunas placas es el 38)
#define BRILLO_LED  40            // 0 a 255 (es muy brillante: con 40 alcanza)
