// =====================================================================
//  PANEL WEB: controlar a PIPO desde la PC o el celular
//  Abrí http://pipo.local  (o la IP que aparece en el Monitor serie)
// =====================================================================
#pragma once

WebServer server(80);
bool mdnsIniciado = false;

// La página completa (HTML + CSS + JavaScript) está en pagina.h y queda guardada en la placa
#include "pagina.h"

// ----------------------------- ayudas ----------------------------------
String jsonTexto(const String& s) {
  String r = "\"";
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { r += '\\'; r += c; }
    else if ((uint8_t)c < 0x20) r += ' ';
    else r += c;
  }
  return r + "\"";
}

void responderOk() { server.send(200, "application/json", "{\"ok\":true}"); }

void responderError(const char* motivo) {
  server.send(400, "application/json", String("{\"ok\":false,\"error\":") + jsonTexto(motivo) + "}");
}

// Deja solo letras, números, - y _ ; y termina en .png
String nombreSeguro(String n) {
  n.toLowerCase();
  if (n.endsWith(".png")) n = n.substring(0, n.length() - 4);
  String r = "";
  for (size_t i = 0; i < n.length() && r.length() < 24; i++) {
    char c = n[i];
    if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '_') r += c;
  }
  if (r.length() == 0) r = "imagen";
  return r + ".png";
}

// ----------------------------- respuestas ------------------------------
void webEstado() {
  struct tm t;
  String hora = "";
  if (obtenerHora(t)) {
    char b[8];
    snprintf(b, sizeof(b), "%02d:%02d", t.tm_hour, t.tm_min);
    hora = b;
  }
  size_t libre = fsOk ? (LittleFS.totalBytes() - LittleFS.usedBytes()) / 1024 : 0;
  String j = "{";
  j += "\"modo\":" + jsonTexto(CLAVES_MODO[modo]);
  j += ",\"humor\":" + jsonTexto(NOMBRES_HUMOR[humor]);
  j += ",\"auto\":" + String(modoAuto ? "true" : "false");
  j += ",\"record\":" + String(record);
  j += ",\"brillo\":" + String(brillo);
  j += ",\"audio\":" + String(audioOk ? "true" : "false");
  j += ",\"oido\":" + String(vozClave.length() ? "true" : "false");   // la clave no se devuelve
  j += ",\"hora\":" + jsonTexto(hora);
  j += ",\"climaOk\":" + String(climaOk ? "true" : "false");
  j += ",\"temp\":" + String((float)climaTemp, 1);
  j += ",\"clima\":" + jsonTexto(descripcionClima(climaCodigo));
  j += ",\"imagen\":" + jsonTexto(imagenActual);
  j += ",\"fs\":" + String(fsOk ? "true" : "false");
  j += ",\"libreKB\":" + String((unsigned)libre);
  char hex[8];
  snprintf(hex, sizeof(hex), "#%06lx", (unsigned long)colorOjosHex);
  j += ",\"color\":" + jsonTexto(hex);

  // Temporizador
  uint32_t ahora = millis();
  uint32_t tRest = (timerActivo && !timerTerminado && (int32_t)(timerFin - ahora) > 0) ? (timerFin - ahora + 999) / 1000 : 0;
  j += ",\"timer\":{";
  j += "\"activo\":" + String(timerActivo ? "true" : "false");
  j += ",\"fin\":" + String(timerTerminado ? "true" : "false");
  j += ",\"rest\":" + String((unsigned long)tRest);
  j += ",\"dur\":" + String((unsigned long)(timerDur / 1000));
  j += ",\"etq\":" + jsonTexto(timerEtiqueta);
  j += "}";

  // Útiles (dólar, clima por hora, listas, ajustes)
  j += ",\"util\":{";
  j += "\"dolarOk\":" + String(dolarOk ? "true" : "false");
  j += ",\"compra\":" + String((float)dolarCompra, 0) + ",\"venta\":" + String((float)dolarVenta, 0);
  j += ",\"dolarMin\":" + String(dolarOk ? (long)((ahora - dolarCuando) / 60000) : -1L);
  j += ",\"horas\":[";
  for (int k = 0; k < horasOk; k++) {
    if (k) j += ",";
    j += "{\"h\":" + String((int)horaH[k]) + ",\"t\":" + String((float)horaTemp[k], 1) +
         ",\"ll\":" + String((int)horaLluvia[k]) + ",\"c\":" + jsonTexto(descripcionClima(horaCodigo[k])) + "}";
  }
  j += "],\"alerta\":" + jsonTexto(alertaClima());
  for (int l = 0; l < 2; l++) {
    j += l == 0 ? ",\"notas\":[" : ",\"compras\":[";
    for (int i = 0; i < itemsCant[l]; i++) { if (i) j += ","; j += jsonTexto(items[l][i]); }
    j += "]";
  }
  j += ",\"alClima\":" + String(alertasClima ? "true" : "false");
  j += ",\"avDolar\":" + String(avisoDolar ? "true" : "false");
  j += ",\"dolUmbral\":" + String(dolarUmbral, 1);
  j += ",\"super\":" + String(superActivo ? "true" : "false");
  j += ",\"superDia\":" + String(superDia);
  j += ",\"superNombre\":" + jsonTexto(SUPER_NOMBRE);
  j += "}";
  j += "}";
  server.send(200, "application/json", j);
}

void webHumor() {
  String h = server.arg("h");
  for (int i = 0; i <= DURMIENDO; i++) {
    if (h == NOMBRES_HUMOR[i]) {
      uint32_t ahora = millis();
      if (modo != MODO_MASCOTA) cambiarModo(MODO_MASCOTA, ahora);
      ponerHumor((Humor)i);
      ultimaInteraccion = ahora;
      if (i != DURMIENDO) proxHumor = ahora + 15000;
      responderOk();
      return;
    }
  }
  responderError("humor desconocido");
}

void webModo() {
  String m = server.arg("m");
  for (int i = 0; i < CANT_MODOS; i++) {
    if (m == CLAVES_MODO[i]) { cambiarModo((Modo)i, millis()); responderOk(); return; }
  }
  responderError("modo desconocido");
}

void webMimo() {
  uint32_t ahora = millis();
  if (modo != MODO_MASCOTA) cambiarModo(MODO_MASCOTA, ahora);
  ojosTocar(ahora);
  responderOk();
}

void webAuto() {
  modoAuto = server.arg("on") == "1";
  Serial.printf("Humor automatico: %s\n", modoAuto ? "SI" : "NO");
  responderOk();
}

void webBrillo() {
  int v = constrain(server.arg("v").toInt(), 10, 255);
  brillo = v;
  despertar(millis());
  lcd.setBrightness(brillo);
  responderOk();
}

void webColor() {
  String c = server.arg("c");
  if (c.startsWith("#")) c = c.substring(1);
  if (c.length() != 6) { responderError("color invalido"); return; }
  aplicarColorOjos(strtoul(c.c_str(), nullptr, 16));
  prefs.putUInt("colorOjos", colorOjosHex);
  if (modo == MODO_IMAGEN && imagenActual == "logo") cargarImagen("logo");
  Serial.printf("Color de ojos: #%06lx\n", (unsigned long)colorOjosHex);
  responderOk();
}

// ----------------------------- Herramientas -----------------------------
void webTimer() {
  if (server.arg("accion") == "cancelar") { timerCancelar(); responderOk(); return; }
  long seg = server.arg("seg").toInt();
  if (seg <= 0) { responderError("tiempo invalido"); return; }
  timerIniciar(seg, server.arg("etiqueta"));
  responderOk();
}

void webAjustes() {
  auto si = [](const char* k) { return server.arg(k) == "1"; };
  if (server.hasArg("alClima"))  { alertasClima = si("alClima");  prefs.putBool("alClima", alertasClima); }
  if (server.hasArg("avDolar"))  { avisoDolar = si("avDolar");    prefs.putBool("avDolar", avisoDolar); }
  if (server.hasArg("dolUmbral")) { dolarUmbral = constrain(server.arg("dolUmbral").toFloat(), 0.5f, 20.0f); prefs.putFloat("dolUmbral", dolarUmbral); }
  if (server.hasArg("super"))    { superActivo = si("super");     prefs.putBool("super", superActivo); }
  if (server.hasArg("superDia")) { superDia = constrain(server.arg("superDia").toInt(), 0, 6); prefs.putInt("superDia", superDia); }
  if (server.hasArg("vozClave")) {
    vozClave = server.arg("vozClave");
    vozClave.trim();
    prefs.putString("vozClave", vozClave);
    if (vozClave.length()) mostrarMensaje("Ya puedo oirte: deja el dedo en mi cara y habla", 8000);
  }
  responderOk();
}

// Charla por voz: el panel le avisa a PIPO qué cara poner (escuchando, pensando, hablando)
void webVoz() {
  String e = server.arg("estado");
  uint32_t ahora = millis();
  if (modo != MODO_MASCOTA && e != "fin") cambiarModo(MODO_MASCOTA, ahora);
  ultimaInteraccion = ahora;
  if (e == "escuchando") {
    ponerHumorTemporal(ESCUCHANDO, 12000);
  } else if (e == "pensando") {
    ponerHumorTemporal(PENSANDO, 20000);
    mostrarMensaje("...", 20000);
  } else if (e == "hablando") {
    long seg = constrain(server.arg("seg").toInt(), 1, 30);
    ponerHumorTemporal(HABLANDO, seg * 1000 + 400);
    if (server.arg("texto").length()) mostrarMensaje(server.arg("texto"), seg * 1000 + 1500);
  } else if (e == "fin") {
    if (humor == ESCUCHANDO || humor == PENSANDO || humor == HABLANDO) ponerHumorTemporal(FELIZ, 2500);
  } else { responderError("estado desconocido"); return; }
  responderOk();
}

// Notas y lista de compras: /api/lista?l=notas|compras&accion=agregar|borrar|vaciar&t=...&i=...
void webLista() {
  int l = listaIndice(server.arg("l"));
  if (l < 0) { responderError("lista desconocida"); return; }
  String a = server.arg("accion");
  if (a == "agregar") {
    String t = server.arg("t");
    if (!listaAgregar(l, t)) { responderError(itemsCant[l] >= MAX_ITEMS ? "lista llena (max 20)" : "texto vacio"); return; }
    if (server.arg("aviso") == "1") {                  // desde la voz: lo muestra en pantalla
      mostrarMensaje(String(l == 1 ? "A la lista: " : "Anotado: ") + t, 5000);
      if (modo == MODO_MASCOTA && humor != DURMIENDO) { ponerHumorTemporal(FELIZ, 1500); ultimaInteraccion = millis(); }
    }
  } else if (a == "borrar") {
    listaBorrar(l, server.arg("i").toInt());
  } else if (a == "vaciar") {
    listaVaciar(l);
  } else if (a == "mostrar") {
    if (itemsCant[l] == 0) mostrarMensaje(l == 1 ? "La lista de compras esta vacia" : "No hay notas", 5000);
    else mostrarMensaje(String(l == 1 ? "Lista: " : "Notas: ") + listaResumen(l, 50), 10000);
  } else { responderError("accion desconocida"); return; }
  responderOk();
}

// Botones de "mostrar ahora": /api/util?que=dolar|alerta|super
void webUtil() {
  String q = server.arg("que");
  uint32_t ahora = millis();
  if (q == "sonido") { if (audioOk) { sonar(SONIDO_AVISO); responderOk(); } else responderError("sin audio"); return; }
  if (q == "dolar") mostrarMensaje(textoDolar(), 8000);
  else if (q == "alerta") { String a = alertaClima(); mostrarMensaje(a.length() ? a : String("Sin alertas para las proximas horas"), 9000); }
  else if (q == "super") superMostrar(ahora);
  else { responderError("que desconocido"); return; }
  if (modo != MODO_MASCOTA && q != "dolar") cambiarModo(MODO_MASCOTA, ahora);
  responderOk();
}

void webMensaje() {
  String t = server.arg("t");
  if (t.length() == 0) { responderError("mensaje vacio"); return; }
  mostrarMensaje(t, 7000);
  if (modo == MODO_MASCOTA && humor != DURMIENDO) {
    ponerHumorTemporal(SORPRENDIDO, 800);
    ultimaInteraccion = millis();
  }
  responderOk();
}

void webSaltar() {
  uint32_t ahora = millis();
  if (modo != MODO_JUEGO) cambiarModo(MODO_JUEGO, ahora);
  juegoAccion(ahora);
  responderOk();
}

void webListaImagenes() {
  String j = "{\"imagenes\":[";
  bool primero = true;
  if (fsOk) {
    File dir = LittleFS.open("/img");
    if (dir && dir.isDirectory()) {
      File f = dir.openNextFile();
      while (f) {
        if (!f.isDirectory()) {
          if (!primero) j += ",";
          j += "{\"n\":" + jsonTexto(String(f.name())) + ",\"kb\":" + String((unsigned)(f.size() / 1024)) + "}";
          primero = false;
        }
        f = dir.openNextFile();
      }
    }
  }
  j += "]}";
  server.send(200, "application/json", j);
}

void webVerImagen() {
  String ruta = "/img/" + nombreSeguro(server.arg("n"));
  if (!fsOk || !LittleFS.exists(ruta)) { server.send(404, "text/plain", "no existe"); return; }
  File f = LittleFS.open(ruta, "r");
  server.streamFile(f, "image/png");
  f.close();
}

void webMostrar() {
  String n = server.arg("img");
  if (n != "logo") n = nombreSeguro(n);
  imagenActual = n;
  cambiarModo(MODO_IMAGEN, millis());
  responderOk();
}

void webBorrar() {
  String n = nombreSeguro(server.arg("img"));
  if (fsOk) LittleFS.remove("/img/" + n);
  if (imagenActual == n) {
    imagenActual = "logo";
    if (modo == MODO_IMAGEN) cargarImagen(imagenActual);
  }
  responderOk();
}

// Recibe la imagen en partes y la va guardando
File archivoSubida;
bool subidaOk = false;

void webSubirPartes() {
  HTTPUpload& up = server.upload();
  if (up.status == UPLOAD_FILE_START) {
    subidaOk = false;
    if (!fsOk) return;
    if (!LittleFS.exists("/img")) LittleFS.mkdir("/img");
    archivoSubida = LittleFS.open("/img/" + nombreSeguro(up.filename), "w");
  } else if (up.status == UPLOAD_FILE_WRITE) {
    if (archivoSubida) archivoSubida.write(up.buf, up.currentSize);
  } else if (up.status == UPLOAD_FILE_END) {
    if (archivoSubida) {
      archivoSubida.close();
      subidaOk = true;
      Serial.printf("Imagen subida: %s (%u bytes)\n", up.filename.c_str(), (unsigned)up.totalSize);
    }
  }
}

void webSubirFin() {
  if (!fsOk) responderError("sin memoria para imagenes");
  else if (!subidaOk) responderError("no se pudo guardar (memoria llena?)");
  else responderOk();
}

// ------------------------------ arranque -------------------------------
void webIniciar() {
  server.on("/", HTTP_GET, []() { server.send_P(200, "text/html", PAGINA); });
  server.on("/api/estado", HTTP_GET, webEstado);
  server.on("/api/humor", HTTP_POST, webHumor);
  server.on("/api/modo", HTTP_POST, webModo);
  server.on("/api/mimo", HTTP_POST, webMimo);
  server.on("/api/auto", HTTP_POST, webAuto);
  server.on("/api/brillo", HTTP_POST, webBrillo);
  server.on("/api/mensaje", HTTP_POST, webMensaje);
  server.on("/api/color", HTTP_POST, webColor);
  server.on("/api/timer", HTTP_POST, webTimer);
  server.on("/api/ajustes", HTTP_POST, webAjustes);
  server.on("/api/voz", HTTP_POST, webVoz);
  server.on("/api/lista", HTTP_POST, webLista);
  server.on("/api/util", HTTP_POST, webUtil);
  server.on("/api/saltar", HTTP_POST, webSaltar);
  server.on("/api/imagenes", HTTP_GET, webListaImagenes);
  server.on("/img", HTTP_GET, webVerImagen);
  server.on("/api/mostrar", HTTP_POST, webMostrar);
  server.on("/api/borrar", HTTP_POST, webBorrar);
  server.on("/api/subir", HTTP_POST, webSubirFin, webSubirPartes);
  server.onNotFound([]() { server.send(404, "text/plain", "No encontrado"); });
  server.begin();
}

void webLoop() {
  if (!wifiConfigurado) return;
  if (!mdnsIniciado && WiFi.status() == WL_CONNECTED) {
    if (MDNS.begin(NOMBRE_RED)) {
      MDNS.addService("http", "tcp", 80);
      Serial.printf("Panel web: http://%s.local\n", NOMBRE_RED);
    }
    Serial.print("Panel web: http://");
    Serial.println(WiFi.localIP());
    mdnsIniciado = true;
  }
  server.handleClient();
}
