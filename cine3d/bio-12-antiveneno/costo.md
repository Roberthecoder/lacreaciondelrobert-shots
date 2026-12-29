# Costo · bio-12-antiveneno

- Consumo de la sesión al terminar el video: **12.69 USD** (estimado, `get_session` → `usage.cost_usd`, 29 dic 2026). Arriba de la meta de 7: caballo, alacrán y siete lugares nuevos. ElevenLabs: 0.
- Cálculo en GitHub: 2 intentos (el primero, de 85 minutos, salió con un salto en el mapa a los 45 s). El bueno: run 52593529817.
- Video: 68.5 s, 3288 cuadros, sin saltos, −11.1 LUFS, sha256 `bed140c525ee70b627687077b5a73683fc60dd807cecb6d0bceda997ea45568f`.
- Para el siguiente: la pasada chica de saltos debe hacerse cuadro por cuadro en las escenas donde algo empieza a crecer; a 12 cuadros por segundo no se notó.

## Piezas para reutilizar
- `src/animales.h`: caballo completo (cuello, cabeza, orejas y párpado se mueven; cabestro) y alacrán *Centruroides* (piquete, pinzas, marcha).
- `src/mol.h` + `proteina.py`: anticuerpo IgG real, toxina Cn2 en las puntas, pepsina, base que se deshace, glóbulos rojos, célula plasmática.
- `src/lugares.h`: frasco con etiqueta, jeringa, corral con cerca, bolsa de sangre con tubos, sala de 15 camas, mapa de México con altura por estado (`mapa.py`), 500 velas, centro de salud de noche.
