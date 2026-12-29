# Costo · amb-12 plantas y aire
Lectura de `get_session` al revisar el MP4 final (29 dic 2026): **8.87 USD** (`usage.cost_usd`, estimación, no factura). Meta: 7.
Dos cálculos en GitHub: en el primero el cierre se quemó a blanco porque una escena estática multiplicaba su luz en cada cuadro. Los cuadros sueltos no lo
muestran: antes de lanzar hay que calcular en chico **todos los cuadros seguidos en un solo proceso** (96 px de ancho, menos de 1 minuto).
ElevenLabs: nada. Revisión externa: una, sobre cuadros fijos.
MP4 de revisión: 62.0 s, 2976 cuadros, sin repetidos ni saltos, −10.9 LUFS, pico −1.2 dB, sha256 `1cb9a84590f306e8142bc801e75165a9d96270e2228f6de8dc834f85e5436059`.

## Piezas nuevas para reutilizar (`src/`)
- `plantas.h`: `Planta` (potos con guías, lengua de suegra, cuna de Moisés, en maceta), `Rack` (estantería de 1 m² con hasta 1 000 macetas), `flujo` (aire en rayitas).
- `sala.h`: `Sala` con ventana que abre, cortinas con viento, sofá, cuadro, purificador, cubo de vidrio; `casa=true` la muestra en corte con techo y muros.
- `mundos.h`: `Lab` (cámaras de acrílico de la NASA, reloj, jeringa), `Luna` (domo y Tierra), `Mesa` (hojas y canicas), `Coc2` (campana, bote), `Facha` (salida a la calle).
- `env.h`: `MARG` quita los cuadritos oscuros en las sombras; `sinVidrio` en `dir.h` deja ver humo dentro de cajas transparentes.
