# Costo · cie-11 moscas volantes en 3D
Lectura de `get_session` (29 dic, 3:12 am de México): **6.88 USD** (`usage.cost_usd`, estimación, no factura). Salida 107,949 tokens · caché leída 10,390,921 · caché escrita 373,019. No se comprobó si incluye al subagente.
- Cálculos en GitHub: 2 (~13 y ~22 min). El segundo quitó una forma rara cuando el ojo se abre en corte (8.6–9.6 s). Revisión externa: 1, sobre cuadros fijos. ElevenLabs: nada.
- Final: 3072 cuadros, 64.0 s, sin repetidos; el único «salto» que marca el control es el parpadeo de 60.5 s. −11.0 LUFS, pico −1.2 dB. sha256 `c633a5511b4cca92c61846082ff3a093de2271b314f7483b9eabaeb87317d5ac`

## Ojo con `env.h`
La copia que venía de ia-10-captcha puede devolver el valor del punto anterior (g++ lee `r` antes de la llamada): normales al revés y objetos negros. Aquí se arregló con `BARRERA`. Conviene usar esta versión en los siguientes.

## Piezas para reutilizar (`src/`)
- `ojo.h`: `Globo` (ojo derecho en corte a escala, gira, párpados, músculos, retina con vasos), `Afuera` (ojo de frente que parpadea, iris, pestañas, ceja), `rayos`.
- `com.h`: `manchitas` (sombras vistas desde adentro), `mirada`/`atras` (mirada con saltos y retraso), `cielo` con nubes.
- `mundos.h`: `Jardin` (seto con flores, pared), `Gel` y `fibras`, `Celu` (mano con celular), `Gente` (603 personas), `Consulta` (lámpara de hendidura con dos personas).
