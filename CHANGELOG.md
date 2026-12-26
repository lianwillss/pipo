# Registro de cambios

Cada versión corresponde a un video de la serie **"Día N armando a PIPO"**.

## Día 2 — Panel web, voz y herramientas para el día a día

### Nuevo
- **Panel web rediseñado** en `http://pipo.local`, con pestañas: Inicio, PIPO, Día a día, Herramientas y Juegos. Se adapta al celular.
- **Comandos de voz** desde el panel (micrófono de Chrome). Solo responde si la frase empieza con "PIPO". Entiende cientos de formas de pedir cada cosa y no usa inteligencia artificial. También se le puede escribir.
- **Voz de PIPO** configurable (voces del navegador, estilo, tono y velocidad).
- **Clima de las próximas horas** con aviso de lluvia o frío.
- **Dólar blue** cada 10 minutos, con aviso si se mueve más de un porcentaje.
- **Lista de compras** y **notas rápidas** guardadas en la memoria (no se borran al desenchufarlo).
- **Temporizador** con cuenta regresiva en la pantalla y alarma.
- **Día de súper:** aviso del día de descuentos de tu supermercado, con la lista de compras.
- **Globitos de mensaje** nuevos: más grandes, con cola y en fila, sin pisarse.
- `config.h`: `NOMBRE_RED` (nombre en la red) y `SUPER_NOMBRE`.

### Cambios
- El humor automático alterna solo entre **feliz** y **tranqui**. Las demás caras aparecen cuando se las pide o cuando hay un motivo.
- Los ojos suben cuando aparece un globito, para no quedar tapados.

## Día 1 — PIPO cobra vida
- Ojos animados con humores, parpadeo y mirada.
- Modos: mascota, reloj con clima, juego *Flappy PIPO* e imágenes.
- Panel web básico: humor, modos, color de ojos, brillo, juego e imágenes.
- WiFi, hora por internet y clima actual (Open-Meteo).
- LED RGB de la placa que acompaña el humor.
