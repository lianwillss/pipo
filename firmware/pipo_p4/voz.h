// =====================================================================
//  VOZ sin el celular: deja el dedo apoyado en la cara, habla y suelta.
//  Se graba con el micrófono de la placa y se pasa a texto en Groq
//  (Whisper). La clave se carga desde el panel y queda solo en la placa.
// =====================================================================
#pragma once
#include <atomic>
#include "wav_header.h"

// Certificados raíz que trae el SDK: se comprueba que del otro lado esté Groq
extern const uint8_t RAICES_INI[] asm("_binary_x509_crt_bundle_start");
extern const uint8_t RAICES_FIN[] asm("_binary_x509_crt_bundle_end");

const int VOZ_MAX_S = 8;
enum EstadoVoz : uint8_t { VOZ_LIBRE, VOZ_GRABANDO, VOZ_PENSANDO, VOZ_LISTA };
std::atomic<uint8_t> vozEstado{VOZ_LIBRE};
std::atomic<bool> vozSuelta{false};
String vozClave;                     // en Preferences "vozClave"
String vozOido, vozError;            // los escribe la tarea antes de pasar a VOZ_LISTA

String campoForm(const char* nombre, const char* valor) {
  return String("--pipo\r\nContent-Disposition: form-data; name=\"") + nombre + "\"\r\n\r\n" + valor + "\r\n";
}

// Manda la grabación y deja el texto en vozOido (o el motivo en vozError)
void enviarAudio(const int16_t* pcm, size_t n) {
  String ini = campoForm("model", "whisper-large-v3-turbo") + campoForm("language", "es") +
               campoForm("response_format", "text") +
               "--pipo\r\nContent-Disposition: form-data; name=\"file\"; filename=\"voz.wav\"\r\nContent-Type: audio/wav\r\n\r\n";
  const char* fin = "\r\n--pipo--\r\n";
  pcm_wav_header_t wav = PCM_WAV_HEADER_DEFAULT((uint32_t)(n * 2), 16, AUDIO_HZ, 1);
  size_t total = ini.length() + sizeof(wav) + n * 2 + strlen(fin);
  uint8_t* cuerpo = (uint8_t*)ps_malloc(total);
  if (!cuerpo) { vozError = "Sin memoria para enviar"; return; }
  uint8_t* p = cuerpo;
  memcpy(p, ini.c_str(), ini.length()); p += ini.length();
  memcpy(p, &wav, sizeof(wav));         p += sizeof(wav);
  memcpy(p, pcm, n * 2);                p += n * 2;
  memcpy(p, fin, strlen(fin));

  int codigo = -1;
  {
    WiFiClientSecure red;
    red.setCACertBundle(RAICES_INI, RAICES_FIN - RAICES_INI);
    HTTPClient http;
    http.setConnectTimeout(8000);
    http.setTimeout(15000);
    if (http.begin(red, "https://api.groq.com/openai/v1/audio/transcriptions")) {
      http.addHeader("Authorization", "Bearer " + vozClave);
      http.addHeader("Content-Type", "multipart/form-data; boundary=pipo");
      codigo = http.POST(cuerpo, total);
      if (codigo == 200) vozOido = http.getString();
      http.end();
    }
  }
  free(cuerpo);

  vozOido.trim();
  if (codigo == 401 || codigo == 403) vozError = "La clave de voz no sirve: revisala en el panel";
  else if (codigo == 429) vozError = "Me quede sin pedidos de voz por ahora";
  else if (codigo < 0) vozError = "No pude conectarme para entenderte";
  else if (codigo != 200) vozError = "El servicio de voz fallo (" + String(codigo) + ")";
  // con ruido, Whisper a veces "oye" créditos de subtítulos
  else if (!vozOido.length() || vozOido.indexOf("Amara") >= 0 || vozOido.indexOf("ubtítul") >= 0)
    vozError = "No te escuche bien, prueba de nuevo";
}

// Graba hasta que se suelte el dedo (máximo VOZ_MAX_S) y manda el audio
void transcribir() {
  const size_t maximo = (size_t)AUDIO_HZ * VOZ_MAX_S;
  int16_t* pcm = (int16_t*)ps_malloc(maximo * 2);
  if (!pcm) { vozError = "Sin memoria para grabar"; return; }
  int16_t viejo[320];                                          // 20 ms
  for (int i = 0; i < 6; i++) i2s.readBytes((char*)viejo, sizeof(viejo));   // lo que había en cola
  size_t n = 0;
  while (!vozSuelta && n + 320 <= maximo) {
    size_t leido = i2s.readBytes((char*)(pcm + n), 640);
    if (!leido) break;
    n += leido / 2;
  }
  vozEstado = VOZ_PENSANDO;

  // nivel (sin la componente continua) y volumen parejo antes de enviar
  long long suma = 0;
  for (size_t i = 0; i < n; i++) suma += pcm[i];
  int media = n ? (int)(suma / (long long)n) : 0, pico = 0;
  for (size_t i = 0; i < n; i++) pico = max(pico, abs(pcm[i] - media));
  if (n < (size_t)AUDIO_HZ / 2) vozError = "Deja el dedo apoyado mientras hablas";
  else if (pico < 400) vozError = "No te escuche (nivel " + String(pico) + ")";
  else {
    float ganancia = min(20.0f, 26000.0f / pico);
    for (size_t i = 0; i < n; i++) pcm[i] = (pcm[i] - media) * ganancia;
    enviarAudio(pcm, n);
  }
  free(pcm);
}

void tareaVoz(void*) {
  transcribir();
  vozEstado = VOZ_LISTA;
  vTaskDelete(nullptr);
}

// El dedo se quedó en la cara: a escuchar
void vozEmpezar() {
  if (vozEstado != VOZ_LIBRE) return;
  const char* falta = !audioOk ? "No encuentro el microfono de la placa"
                    : !vozClave.length() ? "Para hablarme falta la clave de voz: ponla en el panel"
                    : WiFi.status() != WL_CONNECTED ? "Sin WiFi no puedo entenderte" : nullptr;
  if (falta) { mostrarMensaje(falta, 6000); return; }
  vozSuelta = false;
  vozOido = "";
  vozError = "";
  vozEstado = VOZ_GRABANDO;
  animCorazonDesde = 0;
  ponerHumorTemporal(ESCUCHANDO, (VOZ_MAX_S + 2) * 1000);
  mostrarMensaje("Te escucho...", VOZ_MAX_S * 1000);
  if (xTaskCreatePinnedToCore(tareaVoz, "voz", 16384, nullptr, 1, nullptr, 0) != pdPASS) {
    vozEstado = VOZ_LIBRE;
    mostrarMensaje("No pude grabar", 3000);
  }
}

void vozActualizar(uint32_t ahora) {
  static bool pensando = false;
  uint8_t estado = vozEstado;
  if (estado == VOZ_PENSANDO && !pensando) {
    pensando = true;
    ponerHumorTemporal(PENSANDO, 30000);
    mostrarMensaje("...", 30000);
  }
  if (estado != VOZ_LISTA) return;
  pensando = false;
  ultimaInteraccion = ahora;
  bool mal = vozError.length();
  Serial.println("Voz: " + (mal ? vozError : vozOido));
  ponerHumorTemporal(mal ? TRISTE : FELIZ, 3000);              // antes: la orden puede cambiar la cara
  mostrarMensaje(mal ? vozError : ordenar(vozOido, ahora), 7000);
  if (!mal) sonar(SONIDO_AVISO);
  vozEstado = VOZ_LIBRE;
}
