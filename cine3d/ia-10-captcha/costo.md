# Costo · ia-10 captcha en 3D
Lectura de `get_session` (28 dic, 11:22 pm de México): **6.07 USD** (`usage.cost_usd`, estimación, no factura). Salida 103,142 tokens · caché leída 7,109,615 · caché escrita 363,821. No se comprobó si incluye al subagente.
- Cálculos en GitHub: 2 (21 y 36 min). El segundo quitó dos apariciones de golpe (36.7 y 42.2 s). Revisión externa: 1, sobre cuadros fijos. ElevenLabs: nada.
- Final: 3048 cuadros, 63.5 s, sin saltos ni repetidos, −10.8 LUFS, pico −1.3 dB. sha256 `e561b5e735f5b9b6582e77a89c7b778fb270f124c9dc45a3c5da528b4dfbdfe5`

## Piezas para reutilizar (`src/`)
- `com.h`: letras en relieve desde textura de distancia (`tipos.mjs` + `tipos.py`), palabra chueca, `Mano` (piel o robot, dedos que teclean, ratón).
- `e1.h`: escritorio con pantallas, tablero de 100 teclas que se voltean, 1,400 personas en escritorios, red de cuentas.
- `e2.h`: libro abierto con escáner, biblioteca, fachada con puerta/lámpara/planta, piso de clavitos que recuerda un camino, riel de 0 a 1.
