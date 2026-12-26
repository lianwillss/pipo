// =====================================================================
//  BATERÍA. La placa la conecta a GPIO53 por un divisor de 68k (arriba)
//  y 100k (abajo). El cargador (IP5306) no le avisa al chip si está
//  cargando, y sin batería puesta la lectura no significa nada.
// =====================================================================
#pragma once

int bateriaPct = -1;           // -1 = sin lectura: no se dibuja
float bateriaVolts = 0;

// 4.2 V = 100 %, 3.0 V = 0 %. En el medio va la curva de una celda de litio: con
// una recta marcaría 50 % a 3.6 V, cuando en realidad queda muy poco.
inline int bateriaPorcentaje(float v) {
  static const float V[] = { 3.00f, 3.45f, 3.58f, 3.67f, 3.72f, 3.76f, 3.80f, 3.85f, 3.92f, 4.00f, 4.10f, 4.20f };
  static const int   P[] = {     0,     5,    10,    20,    30,    40,    50,    60,    70,    80,    90,   100 };
  if (v <= V[0]) return 0;
  for (int i = 1; i < 12; i++)
    if (v < V[i]) return P[i - 1] + (int)lroundf((P[i] - P[i - 1]) * (v - V[i - 1]) / (V[i] - V[i - 1]));
  return 100;
}

inline void bateriaActualizar(uint32_t ahora) {
  static uint32_t proxima = 0;
  if ((int32_t)(ahora - proxima) < 0) return;
  proxima = ahora + 2000;

  uint32_t mv = 0;
  for (int i = 0; i < 16; i++) mv += analogReadMilliVolts(PIN_BATERIA);
  if (!mv)                                          // chip sin calibración de fábrica
    for (int i = 0; i < 16; i++) mv += analogRead(PIN_BATERIA) * 3300 / 4095;
  float v = mv / 16 * 1.68f / 1000;                 // deshace el divisor

  if (v < 2.5f) { bateriaPct = -1; bateriaVolts = 0; return; }
  // el WiFi y la luz hacen bajar el voltaje de a ratos: se promedia
  bateriaVolts = bateriaVolts > 0 ? bateriaVolts * 0.9f + v * 0.1f : v;
  int p = bateriaPorcentaje(bateriaVolts);
  if (bateriaPct < 0 || abs(p - bateriaPct) >= 2 || p == 0 || p == 100) bateriaPct = p;
}
