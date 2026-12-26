# PIPO 🤖 · robot mascota de escritorio

<p align="center">
  <img src="docs/img/pipo.jpg" alt="PIPO con los ojos amarillos" width="360">
</p>

**PIPO** es un robot mascota de escritorio hecho con un **ESP32-S3** y una **pantalla de 1,3"**. Tiene ojos animados que cambian de humor. Se controla desde una **página web** que vive adentro de la placa y **le podés hablar**: entiende cientos de formas de pedirle las cosas.

Este repositorio acompaña la serie **"Día N armando a PIPO"**. Esta es la versión **Día 2**.

> No hace falta soldar: la pantalla se conecta a la placa con 7 cables dupont.

---

## 🖥️ Guition ESP32-P4 con pantalla táctil de 4,3"

Se instala desde el navegador (Chrome o Edge en un ordenador): **https://lianwillss.github.io/pipo/**

El código está en [`firmware/pipo_p4/`](firmware/pipo_p4/) y la red WiFi se elige en la pantalla. El clima viene de fábrica en Santiago de Chile; otra ciudad o comuna se elige tocando su nombre en el modo reloj. La voz funciona desde el panel, con el micrófono del celular o la computadora, y también con el micrófono de la placa.

En la pantalla:

- **Menú de abajo:** Cara, Reloj, Juego, Fotos y Más.
- **Más:** temporizador, color de ojos, brillo, ciudad, dólar, lista de compras, notas y WiFi.
- **Arriba:** el clima lleva al reloj y el icono de WiFi abre las redes.
- **Batería** (opcional, celda de litio de 3,7 V en el conector de la placa): el icono de arriba muestra el porcentaje y avisa cuando queda poca. No distingue si está cargando. Antes de enchufarla, comprueba el + y el −.
- **Tocar el centro:** en la cara, un corazón; en el juego, saltar; en las fotos, la siguiente.
- **Hablarle sin el celular:** deja el dedo en la cara, habla y suelta. Antes hay que crear una clave gratuita en [Groq](https://console.groq.com) y pegarla en el panel (pestaña PIPO, «Oído de PIPO»). Lo que digas en ese momento se envía a Groq para pasarlo a texto. Entiende temporizador, lista de compras, notas, hora, clima, dólar, color de ojos, brillo y cambio de modo.
- **Sonido** (con un parlante en el conector de la placa): el temporizador suena hasta que lo tocas (o un minuto) y los avisos dan un pitido (de noche no).
- **Al dormirse** baja la luz de la pantalla; vuelve al tocarla.
- **Botón BOOT:** corto hace lo mismo que tocar; mantenido cambia de modo.

---

## ✨ Qué hace (versión Día 2)

| | Función | Detalle |
|---|---|---|
| 👀 | **Ojos animados** | Parpadea, mira para los costados y cambia de humor solo (feliz o tranqui). Se duerme si no le das bola. |
| 🌐 | **Panel web** | Entrás a `http://pipo.local` desde la compu o el celular conectados al mismo WiFi. No necesita internet ni cuentas. |
| 🎙️ | **Comandos de voz** | Desde el panel, con el micrófono de Chrome. Solo responde si empezás con **"PIPO…"**. No usa inteligencia artificial. |
| 😊 | **Humor y color de ojos** | Feliz, enojado, triste, cansado, sorprendido, dormido… y el color que quieras. |
| 🕒 | **Modos de pantalla** | Mascota, reloj con clima, juego *Flappy PIPO* y fotos que subís desde el celular. |
| 🌧️ | **Clima de las próximas horas** | Te avisa si va a llover o si conviene abrigarte. |
| 💵 | **Dólar** | En pesos chilenos en la P4 (la versión original muestra el blue argentino). Se actualiza cada 10 minutos y avisa si se mueve mucho. |
| 🛒 | **Lista de compras y notas** | Se guardan en la memoria de PIPO, aunque lo desenchufes. |
| ⏲️ | **Temporizador** | Cuenta regresiva en la pantalla, con alarma. |
| 🏷️ | **Día de súper** | El día de descuentos de tu supermercado te avisa y te recuerda la lista. |

<p align="center">
  <img src="docs/img/panel_compu.png" alt="Panel web de PIPO en la compu" width="720"><br>
  <sub>El panel en la compu. En el celular se ve igual, con las pestañas abajo.</sub>
</p>

---

## 🧰 Qué necesitás

- **Placa ESP32-S3 N16R8** (tipo *ESP32-S3-DevKitC-1*: 16 MB de flash y 8 MB de PSRAM)
- **Pantalla IPS 1,3" 240×240 ST7789** (la de 7 pines: GND, VCC, SCL, SDA, RES, DC, BLK)
- **7 cables dupont hembra-hembra**
- **Cable USB-C con datos** y una compu (Windows, Mac o Linux)
- WiFi de **2.4 GHz**

Detalle completo y cómo conectar todo: **[Guía de armado (PDF)](docs/PIPO_Guia_de_armado.pdf)**.

---

## 🚀 Puesta en marcha rápida

1. **Conectá la pantalla** siguiendo el diagrama de la [Guía de armado](docs/PIPO_Guia_de_armado.pdf) (también está en [docs/img/cableado.svg](docs/img/cableado.svg)).
2. **Instalá el software:** Arduino IDE 2, las placas *esp32* de Espressif y la librería *LovyanGFX*. Ver la [Guía de instalación](docs/PIPO_Guia_de_instalacion.pdf).
3. Abrí `firmware/pipo/pipo.ino` y completá **tu WiFi y tu ciudad** en la pestaña `config.h`.
4. Elegí la placa **ESP32S3 Dev Module**, *Flash 16MB*, *PSRAM OPI* y **Partition Scheme "Huge APP"**, y subí el programa.
5. Abrí **`http://pipo.local`** en Chrome desde la compu o el celular (en el mismo WiFi).

Después, todo lo que se puede hacer está en el **[Manual de uso](docs/PIPO_Manual_de_uso.pdf)**.

---

## 📚 Documentación

Todas las guías están en PDF, listas para leer o imprimir:

| Documento | Para qué |
|---|---|
| 📘 [Guía de armado](docs/PIPO_Guia_de_armado.pdf) | Componentes, conexiones paso a paso y primer encendido |
| 📗 [Guía de instalación](docs/PIPO_Guia_de_instalacion.pdf) | Programas a descargar, configuración y cómo subir el código |
| 📙 [Manual de uso](docs/PIPO_Manual_de_uso.pdf) | Panel web, voz, avisos, problemas frecuentes. Incluye la lista de **comandos de voz** y la **API** del panel |
| 📝 [CHANGELOG.md](CHANGELOG.md) | Qué se agregó en cada día |

---

## 🗂️ Estructura del repositorio

```
PIPO/
├── firmware/
│   └── pipo/                ← el programa (se abre pipo.ino con Arduino IDE)
│       ├── pipo.ino         ← arranque y ciclo principal
│       ├── config.h         ← ⚙️ lo único que tenés que tocar: WiFi, ciudad, pines
│       ├── pantalla.h       ← configuración de la pantalla (LovyanGFX)
│       ├── ojos.h           ← animación de los ojos y humores
│       ├── modos.h          ← modos de pantalla, globitos de mensaje, imágenes
│       ├── reloj.h          ← modo reloj
│       ├── juego.h          ← Flappy PIPO
│       ├── led.h            ← LED RGB de la placa
│       ├── red.h            ← WiFi, hora, clima y dólar (en segundo plano)
│       ├── utiles.h         ← avisos, lista de compras, notas, día de súper
│       ├── herramientas.h   ← temporizador
│       ├── web.h            ← servidor web y direcciones /api
│       ├── pagina.h         ← la página del panel (HTML + CSS + JavaScript + voz)
│       └── imagenes.h       ← logo y dibujos (generado)
├── docs/                    ← guías en PDF e imágenes
├── CHANGELOG.md
└── LICENSE
```

---

## ❓ Preguntas rápidas

- **¿Necesita internet?** Para el panel y la voz, solo el WiFi de tu casa. Para la hora, el clima y el dólar, sí necesita internet. El reconocimiento de voz de Chrome también usa internet.
- **¿Funciona con WiFi de 5 GHz?** No, el ESP32-S3 solo usa 2.4 GHz.
- **¿Tiene micrófono propio?** La versión ESP32-S3 no: usa el de la compu o el del celular desde el panel. La Guition sí (ver más arriba).
- **¿Usa inteligencia artificial?** No, entiende comandos fijos (con muchas formas de decir cada uno). Está en pruebas para próximos días.
- **Algo no anda.** Fijate en *Problemas frecuentes* del [Manual de uso](docs/PIPO_Manual_de_uso.pdf) (sección 9).

---

## 📄 Licencia

Código abierto bajo licencia **MIT** (ver [LICENSE](LICENSE)). Podés usarlo, modificarlo y compartirlo; solo mantené el aviso de autor.

Hecho por **Mateo Duarte** · Si lo armás, ¡mostralo y etiquetame! 🙌
