// =====================================================================
//  CONFIGURACIÓN DE PIPO — es lo único que tenés que tocar
// =====================================================================
#pragma once

// ---------- WiFi ----------
// No hace falta completarlo: la red se elige desde la pantalla (botón WiFi).
// Si lo completás acá, se usa hasta que elijas otra en la pantalla. Tiene que
// ser de 2.4 GHz (el ESP32-C6 de la placa no se conecta a redes de 5 GHz).
#define WIFI_SSID   "TU_WIFI"
#define WIFI_PASS   "TU_CLAVE"

// ---------- Nombre en la red ----------
// El panel se abre en http://<NOMBRE_RED>.local  (por defecto: http://pipo.local)
// Si tenés más de un PIPO en la misma casa, poné un nombre distinto a cada uno.
#define NOMBRE_RED  "pipo"

// ---------- Clima y hora ----------
// De fábrica, Santiago de Chile. Otra ciudad o comuna se elige en la pantalla: en el
// modo reloj, tocando su nombre. La hora se ajusta sola con el pronóstico.
#define CIUDAD       "Santiago"
#define LATITUD      -33.45694
#define LONGITUD     -70.64827
#define ZONA_HORARIA "<-04>4<-03>,M9.1.6/24,M4.1.6/24"   // Chile continental
#define PAIS         "CL"     // al buscar una ciudad, primero salen las de este país

// ---------- Supermercado ----------
// Nombre del súper para el aviso del día de descuentos (sin tildes ni eñes:
// la pantalla de PIPO no las tiene). El día se elige desde el panel web.
#define SUPER_NOMBRE "el super"

// ---------- Pines de la placa Guition JC4880P443C (ESP32-P4) ----------
// Ya vienen conectados adentro de la placa: no hay que cablear nada.
#define PIN_LCD_RST    5          // reset de la pantalla
#define PIN_LCD_BL     23         // luz de fondo
#define PIN_TOUCH_SDA  7          // táctil GT911 (I2C)
#define PIN_TOUCH_SCL  8
#define PIN_TOUCH_RST  3
#define PIN_BATERIA    53         // mide la batería (las resistencias ya están en la placa)

// Audio: códec ES8311 (usa el mismo I2C que el táctil) y amplificador del parlante
#define PIN_I2S_MCLK   13
#define PIN_I2S_BCLK   12
#define PIN_I2S_LRCK   10
#define PIN_I2S_DOUT   9          // hacia el códec (parlante)
#define PIN_I2S_DIN    48         // desde el códec (micrófono)
#define PIN_AMPLI      11         // enciende el amplificador

#define BRILLO_DORMIDO 30         // luz de la pantalla mientras PIPO duerme (0 a 255)

// ---------- Botón y LED de la placa ----------
#define PIN_BOTON   35            // botón BOOT de la placa (tocar la pantalla hace lo mismo)
#define PIN_LED_RGB -1            // no se conoce un LED RGB en esta placa (-1 = desactivado)
#define BRILLO_LED  40            // 0 a 255 (es muy brillante: con 40 alcanza)
