# Costo · ia-12 lobo y nieve en 3D
`get_session` no devolvió `usage.cost_usd` en esta sesión (31 dic 2026): consumo sin medir. ElevenLabs: nada. Revisión externa: 1 (122,675 tokens del subagente).
## Piezas para reutilizar (`src/`)
- `can.h`: `Hebra`/`pinta` (pelo, pasto o ramas trazados hebra por hebra, con profundidad), `Can` (lobo gris y husky siberiano; cabeza, orejas, párpado y cola móviles; 5 capas de color), `Pelaje` (siembra el pelo y sigue la pose; sirve para cualquier animal).
- `campo.h`: `Campo` (claro de bosque con nieve o pasto y transición), `pasto`, `ramas` (pinos), `copos`, `vaho`, `barrido` (línea de luz de la IA), `zonas` (explicación tipo LIME).
- `lugares.h`: `Mesa` (20 fotos), `Aula` (27 personas que alzan la mano), `Marca` (receptor de rayos X y L de metal), `radio` (radiografía de tórax sana o con neumonía), `Hosp` (tres hospitales), `Negat` (placa colgada con calor), `Piel`/`Lun` (lunar, tinta, plumón), `Discos`, `Recor` (tijeras y foto impresa).
- `CINE_CACHE=<carpeta>` guarda pelo y fotos entre pruebas; hay que vaciarla al cambiar `can.h`, `campo.h` o las fotos.
