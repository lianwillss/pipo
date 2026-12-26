/*
  =====================================================================
   PIPO — robot mascota de escritorio  ·  versión Día 2 para ESP32-P4
   Guition JC4880P443C: ESP32-P4 + pantalla táctil 4.3" 480x800
   Documentación completa: README.md y la carpeta docs/ del repositorio
  =====================================================================

  Modos (se cambian manteniendo apretada la pantalla o BOOT ~1 segundo, o desde la web):
    1. MASCOTA: ojos animados con humores. Toque corto = corazón y alegría.
    2. RELOJ:   hora, fecha y clima de tu ciudad (necesita WiFi).
    3. JUEGO:   "Flappy PIPO". Toque = volar.
    4. IMAGEN:  muestra una imagen que subiste desde el panel web.
    (y TIMER: el temporizador, que aparece solo cuando lo iniciás)

  PANEL WEB: con la PC o el celular en el mismo WiFi, abrí
      http://pipo.local    (o la IP que aparece en el Monitor serie)
  Desde el panel también le podés hablar (micrófono de Chrome).

  Antes de subir:
    - Completá tu WiFi y tu ciudad en la pestaña config.h (red de 2.4 GHz)
    - Placa: "esp32" de Espressif 3.x (Gestor de placas)
    - Librería: LovyanGFX 1.3 o más nueva (Gestor de librerías)
    - Herramientas:
        Placa: "ESP32P4 Dev Module"
        Chip Variant: "Before v3.00"
        USB CDC On Boot: "Enabled"    USB Mode: "Hardware CDC and JTAG"
        Flash Size: 16MB
        PSRAM: "Enabled"
        Partition Scheme: "Huge APP (3MB No OTA/1MB SPIFFS)"   <-- importante

  Monitor serie (115200):
    n f e t c s z = humores   a = humor automático on/off
    m = siguiente modo        p = mascota   r = reloj   j = juego   i = imagen
*/

#include <LittleFS.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include <WiFi.h>
#include "esp32-hal-hosted.h"
#include <WebServer.h>
#include <ESPmDNS.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <Preferences.h>
#include <time.h>

#include "config.h"
#include "imagenes.h"
#include "pantalla.h"
#include "tactil.h"
#include "red.h"
#include "led.h"
#include "ojos.h"
#include "reloj.h"
#include "juego.h"
#include "modos.h"
#include "herramientas.h"
#include "utiles.h"
#include "web.h"
#include "wifi_pantalla.h"

// ============================== BOTÓN ==================================
// Toque corto: acción del modo.  Mantener ~1 s: cambiar de modo.
bool btnAbajo = false, btnLargo = false;
uint32_t btnDesde = 0, btnCambio = 0;

void leerBoton(uint32_t ahora, bool dedo) {
  bool abajo = digitalRead(PIN_BOTON) == LOW || (dedo && !enBotonWifi(tactilX, tactilY));
  if (abajo != btnAbajo && ahora - btnCambio > 30) {
    btnCambio = ahora;
    btnAbajo = abajo;
    if (abajo) {
      btnDesde = ahora;
      btnLargo = false;
      if (modo == MODO_JUEGO) juegoAccion(ahora);   // en el juego responde al instante
    } else if (!btnLargo) {
      if (modo == MODO_MASCOTA) ojosTocar(ahora);
      if (modo == MODO_TIMER && timerTerminado) timerCancelar();   // apagar la alarma del timer
    }
  }
  if (btnAbajo && !btnLargo && ahora - btnDesde > 800) {
    btnLargo = true;
    siguienteModo(ahora);
  }
}

// =========================== MONITOR SERIE =============================
void leerSerie(uint32_t ahora) {
  while (Serial.available()) {
    char c = tolower(Serial.read());
    switch (c) {
      case 'n': case 'f': case 'e': case 't': case 'c': case 's': case 'z': {
        if (modo != MODO_MASCOTA) cambiarModo(MODO_MASCOTA, ahora);
        Humor h = NORMAL;
        if (c == 'f') h = FELIZ;
        if (c == 'e') h = ENOJADO;
        if (c == 't') h = TRISTE;
        if (c == 'c') h = CANSADO;
        if (c == 's') h = SORPRENDIDO;
        if (c == 'z') h = DURMIENDO;
        ponerHumor(h);
        ultimaInteraccion = ahora;
        if (c != 'z') proxHumor = ahora + 15000;
        break;
      }
      case 'a':
        modoAuto = !modoAuto;
        Serial.printf("Humor automatico: %s\n", modoAuto ? "SI" : "NO");
        break;
      case 'm': siguienteModo(ahora); break;
      case 'p': cambiarModo(MODO_MASCOTA, ahora); break;
      case 'r': cambiarModo(MODO_RELOJ, ahora); break;
      case 'j': cambiarModo(MODO_JUEGO, ahora); break;
      case 'i': cambiarModo(MODO_IMAGEN, ahora); break;
      default: break;
    }
  }
}

// ========================= PANTALLA DE INICIO ==========================
void pantallaInicio() {
  const Imagen& logo = img_logo_pipo;
  uint32_t inicio = millis();
  while (millis() - inicio < 2600) {
    uint32_t t = millis() - inicio;
    float avance = t < 700 ? t / 700.0f : 1.0f;            // el logo sube
    float suave = 1 - (1 - avance) * (1 - avance);
    int y = 240 + (int)((95 - 240) * suave);

    spr.fillScreen(COLOR_FONDO);
    dibujarImagen(logo, ANCHO / 2, y);
    if (t > 900) {                                        // aparece el slogan
      estiloTexto(&fonts::Font2, 1, rgb(200, 200, 210));
      spr.drawString("Pienso ideas, pongo onda", ANCHO / 2, 160);
    }
    mostrar();
    ledArcoiris(t / 1300.0f);
    delay(16);
  }
}

// =============================== SETUP =================================
void setup() {
  Serial.begin(115200);
  pinMode(PIN_BOTON, INPUT_PULLUP);
  randomSeed(esp_random());

  lcd.init();
  lcd.setRotation(0);         // 1, 2 o 3 para girar la pantalla
  lcd.setBrightness(brillo);
  tactilIniciar();

  COLOR_OJO   = rgb(0, 230, 255);   // celeste
  COLOR_FONDO = rgb(0, 0, 0);

  spr.setColorDepth(16);
  spr.setPsram(psramFound());
  if (!spr.createSprite(ANCHO, ALTO)) {
    spr.setColorDepth(8);
    spr.createSprite(ANCHO, ALTO);
  }

  prefs.begin("pipo", false);
  record = prefs.getInt("record", 0);
  aplicarColorOjos(prefs.getUInt("colorOjos", 0x00E6FF));   // color elegido desde la web

  fsOk = LittleFS.begin(true);      // memoria para las imágenes subidas
  if (!fsOk) Serial.println("Sin memoria para imagenes: elegi Partition Scheme 'Huge APP'.");
  utilesIniciar();                  // dólar, alertas, notas, lista de compras, súper

  pantallaInicio();                 // antes que el WiFi: así se ve enseguida que arrancó
  iniciarRed();
  webIniciar();

  uint32_t ahora = millis();
  ojosIniciar(ahora);
  juegoReiniciar();

  enableLoopWDT();                  // si algo se traba más de 5 s, se reinicia solo

  Serial.println("PIPO listo. Mantene la pantalla o BOOT 1 s para cambiar de modo.");
  Serial.println("Letras: n f e t c s z a | m p r j i");

  if (!wifiConfigurado && tactilDir && hostedIsInitialized()) pantallaWifi();   // primera vez: elegir la red
}

// ================================ LOOP =================================
void loop() {
  static bool estable = false;      // un minuto andando: se olvidan los reinicios anteriores
  if (!estable && millis() > 60000) { estable = true; prefs.putInt("caidas", 0); }

  bool dedo = tactilApretado();     // una sola vez por vuelta: cada llamada entrega un cambio
  if (dedo && enBotonWifi(tactilX, tactilY)) { pantallaWifi(); dedo = false; }
  dibujarBotonWifi();
  webLoop();                        // primero la web, así 'ahora' nunca queda atrás
  uint32_t ahora = millis();
  leerBoton(ahora, dedo);
  leerSerie(ahora);

  herramientasActualizar(ahora);    // temporizador
  utilesActualizar(ahora);          // alertas, aviso del súper, cola de mensajes

  switch (modo) {
    case MODO_MASCOTA:
      ojosActualizar(ahora);
      ojosDibujar(ahora);
      break;
    case MODO_RELOJ:
      relojDibujar(ahora);
      break;
    case MODO_JUEGO:
      juegoActualizar(ahora);
      juegoDibujar(ahora);
      break;
    case MODO_IMAGEN:
      imagenDibujar(ahora);
      break;
    case MODO_TIMER:
      timerDibujar(ahora);
      break;
  }
  utilesDibujar(ahora);

  // LED: los avisos (timer, alertas) tienen prioridad
  if (!herramientasLed(ahora)) {
    switch (modo) {
      case MODO_MASCOTA: ojosLed(ahora);   break;
      case MODO_RELOJ:   relojLed(ahora);  break;
      case MODO_JUEGO:   juegoLed(ahora);  break;
      case MODO_IMAGEN:  imagenLed(ahora); break;
      case MODO_TIMER:   ledPoner(0, 40, 60); break;
    }
  }

  dibujarMensaje(ahora);
  dibujarCartelModo(ahora);
  mostrar();
  // El juego avanza por cuadro: se frena para que no vaya más rápido que en la placa original
  if (modo == MODO_JUEGO) while (millis() - ahora < MS_CUADRO_JUEGO) delay(1);
  else delay(16);
}
