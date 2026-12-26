// =====================================================================
//  ÓRDENES: lo que PIPO entiende cuando le hablas sin el celular.
//  Recibe el texto reconocido y devuelve lo que contesta en el globito.
//  (El panel web tiene su propio intérprete, más amplio.)
// =====================================================================
#pragma once

struct Frase {
  static const int MAX = 40;
  String dicha[MAX];          // como se dijo (con tildes): es lo que se anota
  String w[MAX];              // en minúscula y sin tildes: para comparar
  int n = 0;
  String todo = " ";          // " w0 w1 w2 "
  bool hay(const char* x) const { return todo.indexOf(String(" ") + x + " ") >= 0; }
  bool hayRaiz(const char* x) const { return todo.indexOf(String(" ") + x) >= 0; }
};

bool igual(const String& w, std::initializer_list<const char*> palabras) {
  for (const char* p : palabras) if (w == p) return true;
  return false;
}
bool empieza(const String& w, std::initializer_list<const char*> raices) {
  for (const char* r : raices) if (w.startsWith(r)) return true;
  return false;
}

void separar(String t, Frase& f) {
  t.replace("¿", " "); t.replace("¡", " "); t.replace(",", " y ");
  String pal;
  for (size_t i = 0; i <= t.length() && f.n < Frase::MAX; i++) {
    char c = i < t.length() ? t[i] : ' ';
    if (!strchr(" .;:!?\"'()\r\n\t", c)) { pal += c; continue; }
    if (!pal.length()) continue;
    String s = sinTildes(pal);
    s.toLowerCase();
    if (s == "favor" && f.n && f.w[f.n - 1] == "por") f.n--;                 // "por favor"
    else if (s != "porfa" && s != "porfis" && !(s == "gracias" && f.n)) { f.dicha[f.n] = pal; f.w[f.n] = s; f.n++; }
    pal = "";
  }
  // muletillas del principio: "Pipo, ¿me puedes...?", "quiero que..."
  int i = 0;
  while (i < f.n - 1) {
    if (igual(f.w[i], {"pipo", "pippo", "pipa", "pepo", "bipo", "oye", "hey", "eh", "hola", "y", "me", "puedes", "podrias", "quiero", "necesito"})) i++;
    else break;
    if (f.w[i] == "que" && i < f.n - 1 && igual(f.w[i - 1], {"quiero", "necesito"})) i++;
  }
  for (int k = i; k < f.n; k++) {
    f.dicha[k - i] = f.dicha[k];
    f.w[k - i] = f.w[k];
    f.todo += f.w[k];
    f.todo += " ";
  }
  f.n -= i;
}

// "5", "cinco", "un" -> 5, 5, 1 (0 = no es un número)
long numeroDe(const String& w) {
  if (w[0] >= '0' && w[0] <= '9') return w.toInt();
  static const char* const N[] = {"un", "dos", "tres", "cuatro", "cinco", "seis", "siete", "ocho", "nueve", "diez",
                                  "once", "doce", "trece", "catorce", "quince"};
  for (int i = 0; i < 15; i++) if (w == N[i]) return i + 1;
  static const char* const D[] = {"uno", "una", "veinte", "veinticinco", "treinta", "cuarenta", "cincuenta", "sesenta", "noventa"};
  static const int V[] = {1, 1, 20, 25, 30, 40, 50, 60, 90};
  for (int i = 0; i < 9; i++) if (w == D[i]) return V[i];
  return 0;
}

// "10 minutos", "media hora", "una hora y media", "1 minuto y 30 segundos" -> segundos
long duracion(const Frase& f) {
  long s = 0;
  for (int i = 0; i + 1 < f.n; i++) {
    long v = numeroDe(f.w[i]);
    if (f.w[i] == "media" && f.w[i + 1].startsWith("hora")) s += 1800;
    else if (f.w[i] == "cuarto" && i + 2 < f.n && f.w[i + 2].startsWith("hora")) s += 900;
    else if (v > 0) {
      if (i >= 2 && f.w[i - 1] == "y" && numeroDe(f.w[i - 2]) >= 20) v += numeroDe(f.w[i - 2]);   // "cuarenta y cinco"
      long mult = f.w[i + 1].startsWith("hora") ? 3600 : f.w[i + 1].startsWith("min") ? 60 : f.w[i + 1].startsWith("seg") ? 1 : 0;
      s += v * mult;
      if (mult > 1 && i + 3 < f.n && f.w[i + 2] == "y" && f.w[i + 3].startsWith("medi")) s += mult / 2;
    }
  }
  return s;
}

String textoDuracion(long s) {
  String r;
  auto sumar = [&](long v, const char* unidad) {
    if (!v) return;
    if (r.length()) r += " y ";
    r += String(v) + " " + unidad + (v > 1 ? "s" : "");
  };
  sumar(s / 3600, "hora");
  sumar(s % 3600 / 60, "minuto");
  sumar(s % 60, "segundo");
  return r;
}

String juntar(const String* p, int desde, int hasta) {
  String r;
  for (int i = desde; i < hasta; i++) { if (r.length()) r += " "; r += p[i]; }
  return r;
}

int sinArticulo(const Frase& f, int i) {
  while (i < f.n && igual(f.w[i], {"el", "la", "los", "las", "un", "una", "unos", "unas", "de", "del", "que", "mas", "algo"})) i++;
  return i;
}

// Si en i empieza "a la lista", "en mis notas", "de las compras"..., devuelve lo que sigue; si no, i
int saltarLista(const Frase& f, int i) {
  if (i >= f.n || !igual(f.w[i], {"a", "en", "al", "de", "para"})) return i;
  bool nombra = false;
  int k = i + 1;
  for (; k < f.n && igual(f.w[k], {"la", "las", "el", "mi", "mis", "de", "del", "lista", "compras", "notas", "super", "supermercado"}); k++)
    if (igual(f.w[k], {"lista", "compras", "notas", "super", "supermercado"})) nombra = true;
  return nombra ? k : i;
}

// Agrega a la lista de compras lo que viene desde i, separado por "y" o comas
String agregarCosas(const Frase& f, int i) {
  String hechas;
  while (i < f.n) {
    int salto = saltarLista(f, i);
    if (salto > i) { i = salto; continue; }
    if (f.w[i] == "y" || f.w[i] == "e") { i++; continue; }
    int j = i + 1;
    while (j < f.n && f.w[j] != "y" && f.w[j] != "e" && saltarLista(f, j) == j) j++;
    String cosa = juntar(f.dicha, sinArticulo(f, i), j);
    if (cosa.length() && listaAgregar(1, cosa)) { if (hechas.length()) hechas += ", "; hechas += cosa; }
    i = j;
  }
  return hechas.length() ? "A la lista: " + hechas : String("Que agrego a la lista?");
}

String anotarNota(const Frase& f, int i) {
  i = saltarLista(f, i);                                      // "anota en las notas que..."
  if (i + 1 < f.n && igual(f.w[i], {"una", "la"}) && f.w[i + 1] == "nota") i++;
  if (i < f.n && f.w[i] == "nota") i++;
  if (i < f.n && f.w[i] == "que") i++;
  int j = i;
  while (j < f.n && saltarLista(f, j) == j) j++;              // "... en las notas" al final
  String nota = juntar(f.dicha, i, j);
  if (!nota.length()) return "Que anoto?";
  return listaAgregar(0, nota) ? "Anotado: " + nota : String("Las notas estan llenas");
}

// "saca la leche de la lista", "ya compre el pan", "borra la nota del dentista"
String sacarDeLista(const Frase& f, int i) {
  i = sinArticulo(f, i);
  if (i < f.n && f.w[i] == "nota") i = sinArticulo(f, i + 1);
  int j = i;
  while (j < f.n && saltarLista(f, j) == j) j++;
  String buscado = juntar(f.w, i, j);
  if (!buscado.length()) return "Que borro?";
  for (int l : {1, 0})
    for (int k = 0; k < itemsCant[l]; k++) {
      String cosa = " " + sinTildes(items[l][k]) + " ";
      cosa.toLowerCase();
      if (cosa.indexOf(" " + buscado + " ") < 0) continue;            // palabra entera
      String nombre = items[l][k];
      listaBorrar(l, k);
      return "Borrado: " + nombre;
    }
  return "No encontre " + buscado;
}

// "avisame en 10 minutos que saque la ropa" -> "saque la ropa"
String etiquetaDe(const Frase& f) {
  for (int i = 0; i < f.n; i++) {
    if (f.w[i] != "que" && f.w[i] != "para") continue;
    int j = i + 1;
    while (j < f.n && !igual(f.w[j], {"en", "dentro", "media", "pon", "ponme", "pone", "avisame"}) && !numeroDe(f.w[j])) j++;
    if (j > i + 1) return juntar(f.dicha, sinArticulo(f, i + 1), j);
  }
  return "";
}

// Hace lo que se pidió y devuelve la respuesta
String ordenar(const String& texto, uint32_t ahora) {
  Frase f;
  separar(texto, f);
  if (!f.n) return "No te escuche";
  const String v = f.w[0];
  auto irA = [&](Modo m) { if (modo != m) cambiarModo(m, ahora); };
  bool pregunta = empieza(v, {"que", "cual", "lee", "dime", "dame", "deci", "muestra", "ver", "revisa"});
  bool deNotas = f.hay("notas") || f.hay("nota");
  bool deCompras = f.hay("lista") || f.hay("compras");

  // ---------- temporizador ----------
  long seg = duracion(f);
  bool deTimer = f.hayRaiz("temporizador") || f.hay("timer") || f.hay("alarma");
  // "para el temporizador" cancela; "para el arroz, 10 minutos" no
  if (deTimer && (empieza(v, {"cancel", "apag", "deten", "borr", "quit", "sac"}) || (igual(v, {"para", "parar"}) && !seg))) {
    timerCancelar();
    return "Listo, temporizador cancelado";
  }
  if (seg > 0 && (deTimer || f.n <= 3 || empieza(v, {"cuenta", "conta", "pon", "inicia", "activa", "en"}) ||
                  f.hayRaiz("avis") || f.hayRaiz("recuerd") || f.hayRaiz("recorda"))) {
    String et = etiquetaDe(f);
    timerIniciar(seg, et);
    return "Va, te aviso en " + textoDuracion(min(seg, 6L * 3600)) + (et.length() ? ": " + et : String(""));
  }
  if (deTimer) return "De cuanto? Prueba: temporizador de 5 minutos";

  // ---------- notas y lista de compras ----------
  if (empieza(v, {"borr", "vaci", "limpi", "elimin"}) && (deNotas || deCompras)) {
    bool todo = true;                                          // "borra la lista" (no una cosa de la lista)
    for (int i = 1; i < f.n; i++)
      if (!igual(f.w[i], {"la", "las", "el", "mi", "mis", "lista", "compras", "notas", "de", "del", "toda", "todo", "todas"})) todo = false;
    if (todo) { listaVaciar(deNotas ? 0 : 1); return deNotas ? "Borre las notas" : "La lista quedo vacia"; }
  }
  if (empieza(v, {"borr", "sac", "quit", "elimin", "tach"})) return sacarDeLista(f, 1);
  if (v == "ya" && f.n > 2 && f.w[1].startsWith("compr")) return sacarDeLista(f, 2);
  if ((deNotas && (pregunta || f.n <= 2)) || f.hay("que tengo que hacer"))
    return itemsCant[0] ? "Tus notas: " + listaResumen(0, 70) : String("No tienes notas");
  if ((deCompras && (pregunta || f.n <= 3)) || f.hay("que tengo que comprar") || f.hay("que hay que comprar"))
    return itemsCant[1] ? "Lista: " + listaResumen(1, 70) : String("La lista esta vacia");
  for (int i = 0; i + 2 < f.n; i++)
    if (f.w[i] == "que" && f.w[i + 1] == "comprar") return agregarCosas(f, i + 2);    // "hay que comprar pan"
  bool anotar = empieza(v, {"anot", "apunt", "guard", "escrib"});
  if ((anotar && f.n > 1 && f.w[1] == "que") || (deNotas && (anotar || empieza(v, {"agreg", "anad", "pon"}))) ||
      v == "nota" || empieza(v, {"recuerd", "record", "acuerd", "acorda"})) return anotarNota(f, 1);
  if (igual(v, {"tengo", "tenemos"}) && f.n > 2 && f.w[1] == "que") return anotarNota(f, 0);
  if (anotar || empieza(v, {"compr", "falta", "agreg", "anad", "suma"}) || (deCompras && empieza(v, {"pon", "met"})))
    return agregarCosas(f, 1);
  if (f.hay("se acabo") || f.hay("se termino")) return agregarCosas(f, 2);

  // ---------- hora, fecha, despertar y dormir ----------
  struct tm t;
  if (f.hay("que hora") || f.hay("la hora") || (f.hay("hora") && (pregunta || f.n <= 3))) {
    if (!obtenerHora(t)) return "Todavia no se la hora";
    char b[24];
    snprintf(b, sizeof(b), "Son las %d:%02d", t.tm_hour, t.tm_min);
    return b;
  }
  if (f.hay("que dia") || f.hay("fecha")) {
    if (!obtenerHora(t)) return "Todavia no se la fecha";
    return String("Hoy es ") + DIAS[t.tm_wday] + " " + String(t.tm_mday) + " de " + MESES[t.tm_mon];
  }
  if (f.hayRaiz("despiert") || f.hay("buenos dias") || f.hay("buen dia")) {
    irA(MODO_MASCOTA);
    ponerHumorTemporal(FELIZ, 3000);
    return "Buen dia!";
  }
  if (f.hay("a dormir") || f.hayRaiz("duerm") || f.hay("buenas noches")) {
    irA(MODO_MASCOTA);
    ponerHumor(DURMIENDO);
    return "Buenas noches";
  }

  // ---------- dólar y clima ----------
  if (f.hay("dolar")) return textoDolar();
  if (f.hay("clima") || f.hay("temperatura") || f.hayRaiz("llueve") || f.hayRaiz("llov") || f.hay("lluvia") ||
      f.hay("frio") || f.hay("calor") || f.hay("que tiempo")) {
    if (!climaOk) return "Todavia no se el clima";
    String r = String(descripcionClima(climaCodigo)) + ", " + String((int)lroundf(climaTemp)) + " grados";
    String a = alertaClima();
    return a.length() ? r + ". " + a : r;
  }

  // ---------- ojos, brillo y modos ----------
  if (f.hayRaiz("ojo") || f.hay("color")) {
    static const struct { const char* nombre; uint32_t hex; } COLORES[] = {
      {"celeste", 0x00E6FF}, {"azul", 0x2F6BFF}, {"verde", 0x2EE66B}, {"amarillo", 0xFFD60A}, {"naranja", 0xFF8C1A},
      {"rojo", 0xFF3B3B}, {"rosa", 0xFF4FA0}, {"fucsia", 0xFF2BB3}, {"violeta", 0xA66BFF}, {"morado", 0x9A4DFF},
      {"blanco", 0xF2F2F2},
    };
    for (const auto& c : COLORES) {
      if (!f.hayRaiz(c.nombre)) continue;
      aplicarColorOjos(c.hex);
      prefs.putUInt("colorOjos", colorOjosHex);
      if (modo == MODO_IMAGEN && imagenActual == "logo") cargarImagen("logo");
      return String("Listo, ojos color ") + c.nombre;
    }
    return "No conozco ese color";
  }
  if (f.hay("brillo")) {
    int b = brillo;
    if (f.hayRaiz("maxim")) b = 255;
    else if (f.hayRaiz("baj") || f.hay("menos")) b -= 60;
    else b += 60;
    brillo = constrain(b, 10, 255);
    return "Brillo al " + String(brillo * 100 / 255) + "%";
  }
  if (f.hay("reloj")) { irA(MODO_RELOJ); return "Aqui esta el reloj"; }
  if (f.hay("jugar") || f.hay("juguemos") || f.hay("juego")) { irA(MODO_JUEGO); return "A jugar!"; }
  if (f.hay("fotos") || f.hay("imagenes")) { irA(MODO_IMAGEN); return "Tus fotos"; }
  if (f.hay("cara") || f.hay("mascota")) { irA(MODO_MASCOTA); return "Aqui estoy"; }

  // ---------- charla ----------
  String entero = sinTildes(texto);
  entero.toLowerCase();
  if (f.hay("te quiero") || f.hay("te amo")) { irA(MODO_MASCOTA); ojosTocar(ahora); return "Yo tambien te quiero"; }
  if (f.hay("chiste")) return "Por que los robots no se pierden? Porque siguen el circuito";
  if (entero.indexOf("gracias") >= 0) return "De nada!";
  if (entero.indexOf("hola") >= 0 || f.hay("como estas")) return "Hola! Aqui estoy";
  return "No entendi: " + texto;
}
