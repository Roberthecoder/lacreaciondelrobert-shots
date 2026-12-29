# Encargo para Astra (agente de programación de ChatGPT)

La prueba con `fun-29-artillero` salió bien (28 dic 2026). Mismo método, un shot por rama `astra/cine3d-<clave>`, partiendo de `claude/great-hopper-o7cj63`.
Lee `motor/cine3d/LEEME.md`, `motor/cine3d/ECONOMICO.md` (catálogo de piezas ya hechas, punto 2) y usa `cine3d/fun-29-artillero/` como modelo de entrega.

- Entrega en `cine3d/<clave>/`: referencias con enlace, guion visual con segundos, escenas C++, rótulos, `audio.py`, `shot.json`, `costo.md`,
  `verificacion_3d.md` y hoja de 36 cuadros.
- Entre escenas, fundido de 0.15 a 0.3 s: **nunca corte seco**. Nada aparece ni desaparece de golpe.
- El primer cuadro dice de qué trata el video sin leer nada. El sujeto ocupa al menos la mitad del cuadro.
- Fondos y objetos secundarios (casas, coches, muebles) con el mismo detalle que el protagonista: textura, desgaste y sombras de contacto.
- El logo del canal se pone solo arriba a la izquierda (x 96–176, y 355–435): deja libre ese recuadro en los rótulos.
- Guion y voz intactos, sin ElevenLabs. Datos dudosos se marcan como dudosos.
- No toques main, `shots/`, calendario ni `motor/cine3d/`. No crees `RENDER.txt`, no publiques, sin PR. Commits con `[sin render]`.
