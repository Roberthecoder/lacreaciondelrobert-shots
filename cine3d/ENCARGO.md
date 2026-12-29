# Encargo estándar para rehacer un shot en 3D (admin maestro; Robert, 28 dic 2026: «te sigues con todo»)

Rehaz en 3D el shot `<clave>` con la misma calidad de los ya hechos y la receta económica. Sigue `motor/cine3d/LEEME.md` y, donde choquen,
`motor/cine3d/ECONOMICO.md` (manda). Modelo de carpeta: `cine3d/fun-25-papa-irlanda/`. Todo va en `cine3d/<clave>/`, rama `claude/cine3d-<clave>`.
Las piezas de otros shots están en las ramas `claude/cine3d-<clave>`.

- La voz aprobada (`shots/<clave>/voz/`) se usa tal cual: sin gastar ElevenLabs ni cambiar el guion.
- Especies, lugares y aparatos: los reales de `verificacion.md`, copiados de fotos. Cada escena es un lugar 3D con causa y efecto. Sin marcas reales.
- Solo `modo: revision`. No publiques ni toques main, calendario, shots/ ni motor/cine3d/. Sin PR. Commits con `[sin render]`.
- No lances cálculos entre 8:45 y 9:40 am de México.
- El logo del canal lo pone el ensamblado arriba a la izquierda (ver LEEME, punto 4): deja libre ese recuadro en tus rótulos.
- Nada de personajes ni guiños de Robert en la escena; solo su sticker de siempre en el cierre.
- De corrido, pocas lecturas, imágenes chicas. Antes de GitHub, un cuadro por escena a tamaño real con el binario portátil (sin `ARQ=native`),
  y una pasada chica de todo el video **en un solo proceso** (los errores que se acumulan no salen en cuadros sueltos) buscando objetos que aparezcan o desaparezcan de golpe.
- Al terminar el cálculo revisa el MP4 y avisa a la sesión que te creó (send_message a "@parent") en menos de 150 palabras: rama, duración,
  sha256, revisiones, límites que quedan y consumo (get_session, `usage.cost_usd`).
