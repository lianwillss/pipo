# PIPO

- `firmware/pipo/`: versión original (ESP32-S3 + ST7789 240x240).
- `firmware/pipo_p4/`: port a Guition JC4880P443C (ESP32-P4 rev 1.3 + ESP32-C6, táctil GT911).
  La red WiFi se elige en la pantalla (`wifi_pantalla.h`) y queda en Preferences.

## Compilar y publicar

Al subir a `main`, `.github/workflows/compilar.yml` compila y publica el instalador web
(`web/index.html`, esptool-js) en https://lianwillss.github.io/pipo/.

La placa se vende con dos chips y cada uno lleva su compilación: `ChipVariant=prev3` (P4 v1.x,
carpeta `v1/`) y `ChipVariant=postv3` (v3.1+, SKU 10150002-V3, carpeta `v3/`). La página lee la
revisión y elige sola.

```bash
arduino-cli compile --fqbn "esp32:esp32:esp32p4:ChipVariant=prev3,PSRAM=enabled,FlashSize=16M,PartitionScheme=huge_app,CDCOnBoot=cdc,USBMode=hwcdc" --build-property "compiler.c.elf.extra_flags=-Wl,--wrap=esp_hosted_sdio_set_config" --build-path /tmp/pipo_p4 firmware/pipo_p4
```

Sin ese `--wrap`, el enlace con el C6 va a 40 MHz en vez de 20 (ver `c6.h`).

`c6.h` actualiza el C6 sin internet con `c6_firmware.h`, generado del `.bin` oficial (origen y
SHA-256 en su cabecera). Si se cambia la versión del núcleo esp32, revisar `C6_VERSION`.

`firmware/PIPO_P4.bin` (no se sube) es el `merged.bin` sin el relleno 0xFF final; se graba en 0x0.

## Dibujo

`mostrar()` (`pantalla.h`) escribe directo en el framebuffer; por eso `spr` es
`rgb565_nonswapped` y vive en RAM interna. En LovyanGFX 1.3.1 `pushImage` con `rgb565_t` convierte
punto a punto aunque el formato coincida; `pushSprite` entre formatos iguales sí copia directo.
El tiempo del último cuadro (y el voltaje de la batería) se ve al pie de la pantalla de WiFi.
`mostrar()` solo copia las filas de `spr` que cambiaron (un resumen por fila): quien pinte encima
del dibujo (pantallas completas) tiene que poner `repintarTodo = true`.
`mostrar()` espera el fin de refresco del panel (`on_frame_buf_complete`, el aviso tiene que ir
en IRAM): marca el ritmo del bucle (60 cuadros por segundo; el juego, 30).

## Interfaz

- El contenido sigue en `spr` (240x240, a escala 2x en y 160..639). La barra de arriba y el menú de
  abajo se dibujan a 480 px (`interfaz.h`, sprite `franja`) solo cuando cambian; quien pinta la
  pantalla entera deja `interfazFirma = 0`.
- "Más" y las listas: `menu_pantalla.h`. Los toques actúan al apoyar el dedo.
- Cifras grandes del reloj y del temporizador: `dibujarNumero` (`pantalla.h`).
- El panel (`pagina.h`) va sin internet: iconos SVG propios (`<symbol id="i-...">`), sin emoji ni
  tipografías externas. Se prueba con `node --check` del script y un servidor falso de `/api`.

## Batería

`bateria.h`: GPIO53 por un divisor 68k/100k desde BAT+ (hoja 3 del plano publicado en
github.com/ultramcu/guition-jc4880p443c-i-w). El cargador IP5306 no tiene señales hacia el P4: no
se sabe si está cargando, y sin batería la lectura puede dar llena. 4,2 V = 100 %, 3,0 V = 0 %.

## Clima

De fábrica, Santiago de Chile (`config.h`); la ciudad se cambia en la pantalla
(`ciudad_pantalla.h`, queda en Preferences). Pronóstico y búsqueda: Open-Meteo. La hora usa el
`utc_offset_seconds` del pronóstico. Las letras de la pantalla no tienen tildes ni `°`
(`sinTildes()` y un círculo dibujado). El dólar de la P4 es el de Chile (`cl.dolarapi.com`);
`firmware/pipo/` sigue con el blue argentino.

## Estado

- La placa no está a mano: la prueba un amigo. El 2026-12-26 la instaló desde la web y arrancó.
- Táctil: fallaba porque se leía una vez por cuadro. Ahora lo lee una tarea (`tactil.h`); falta
  confirmarlo en la placa.
- El rediseño de pantalla y panel (26-12) está probado solo en la Mac; falta verlo en la placa.
- La batería y la copia por filas están probadas solo en la Mac: falta comparar en la placa el
  voltaje del pie de WiFi con un multímetro.
- Voz: solo por el panel (micrófono de Chrome). El micrófono de la placa (ES8311 en I2C 0x18;
  I2S MCLK13/BCLK12/LRCK10/DOUT9/DIN48, ampli GPIO11; datos de la comunidad) no se usa. ESP-SR no
  reconoce órdenes en español.
- Riesgo: si el C6 de fábrica (ESP-Hosted 2.3.0 según terceros) no llega a responder al host
  2.13.1, PIPO no puede actualizarlo.
