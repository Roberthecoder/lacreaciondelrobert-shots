# Costo — fun-30-chernobil en 3D

- **Consumo de la sesión:** 8.12 USD (estimado de `get_session`, `usage.cost_usd`, tomado al revisar el MP4; el cierre suma un poco más).
- **Voz:** 0 créditos de ElevenLabs (se usó la voz ya aprobada).
- **Cálculo:** un solo intento en GitHub (run 52469020149).

## Resultado
- `fun-30-chernobil_3d-revision.mp4` (Release `borradores-cine3d`): 63.67 s, 1080×1920, 48 fps, 3056 cuadros, 0 idénticos, 0 saltos, −10.6 LUFS, pico −1.1 dBFS.
- sha256 `5f65c3a022ca61dbd7c779528a6c6d3e68c165323d37dc29a5c1a972ec4b3053`

## Piezas nuevas que se pueden reutilizar
- `src/ruina.h`: concreto en ruinas con mancha de hongo (`Muro`), vello de hongo (`vello`), edificio del reactor 4 (`Sarco`), personas con traje blanco, trazos de radiación (`trazoR`).
- `src/placas.h`: cajas de Petri con colonias (`Placas`), blindaje y bloque de plomo, sensores, planta en maceta, mano (`Piel`).
- `src/micro.h`: *Cladosporium* al microscopio (`Arbol`), hifa por dentro (`Corte`), Estación Espacial (`Iss`).
- `src/piezas.h`: hoja de potos, mano y líneas tomadas de fun-27.
