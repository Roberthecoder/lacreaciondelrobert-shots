# Cine 3D · cómo se hace un shot 3D (28 dic 2026)

Modelo aprobado como método por Robert: `cine3d/fun-25-papa-irlanda/` (papa cortada, hoja, microscopio, Irlanda, ADN, mapa).
Programa propio en C++: las formas son funciones de distancia, con luz, sombra suave, translucidez, vidrio, niebla y desenfoque de cámara.
**Nada de plantillas planas:** cada escena es un lugar 3D con causa y efecto visibles.

## Archivos
- `motor/cine3d/`: `vm.h` (matemática de 16 pixeles), `nucleo.h` (formas, materiales, luz, cámara, trazos), `pelicula.cpp` (línea de tiempo,
  rótulos, brillo, barra de escala). **Es común a todos: no lo cambies en tu rama**; lo especial de tu shot va en `cine3d/<clave>/src/`.
- `cine3d/<clave>/src/`: `escenas.h` (incluye lo tuyo), tus `struct` de escena (heredan de `Base`: `d`, `df`, `mat`, `fondo`, opcional
  `vidrio`/`pasaVidrio`, `ds` para sombras), funciones `static void esc_x(Buf&,float t,Cam&)` y `linea.h` (`T_LOGO`, `TR[]`, `expo`, `prepara`).
- `rotulos.mjs` (rótulos → `rot/*.png` + `rot/lista.json`), `audio.py` (voz aprobada + efectos + música), `shot.json`, `fuente/`.

## Orden de trabajo (candados)
1. **Voz:** la aprobada (`shots/<clave>/voz/narracion.mp3` y `.json` con tiempos por letra), `atempo=1.08`. Nunca se regenera ni se gastan créditos.
   Saca los tiempos por palabra y arma la línea de tiempo con ellos.
2. **Referencias reales ANTES de dibujar:** fotos científicas de las fuentes de `verificacion.md`, iNaturalist, NASA, Europe PMC, Wikimedia.
   Ábrelas con Read y copia proporciones, colores y partes. Si no pertenece a esa especie o lugar, no entra.
3. **Escenas:** una entidad que se sigue de principio a fin; estado antes → acción → después; algo cambia antes del segundo 1 y cada ~3 s;
   regreso a la imagen inicial transformada. Lleva la causa a la vista (no flechas ni tarjetas).
4. **Rótulos:** pocos, cortos, arriba (y ≈ 150–300 de 1920), ≥ 46 px; placa oscura si pasa algo detrás; científicos en *cursiva*;
   barra de escala en lo microscópico; «esquema, no a escala» cuando aplique. Robert: sticker una sola vez, 0.95 s, junto al logo.
   **Sin autorretratos (Robert, 28 dic 2026):** nada de personajes ni guiños de Robert dentro de la escena; solo su sticker de siempre en el cierre.
   **Logo del canal** (Robert, 29 dic): `marca.py` lo pone solo al ensamblar, arriba a la izquierda (x 96–176, y 355–435). El de la serie sale de
   `fuente/logo_<tema>.svg`. No pongas rótulos ni datos en ese recuadro: si uno lo toca, el logo se desvanece mientras dura.
5. **Sonido:** (viento y aire casi imperceptibles: Robert, 29 dic; `viento.py` los baja solo al ensamblar y la voz siempre manda.) efecto en el mismo cuadro de cada acción; música compuesta (motivo → respuesta → secuencia → cadencia), distinta por sección,
   nunca un patrón repetido más de 4 compases. Meta ≈ −11 LUFS, pico ≤ −1 dB. Mira el espectrograma: sin notas fijas pegadas.
6. **Rondas de revisión:** (1) tú, hoja de cuadros completa; (2) dos subagentes que no lo hicieron: verificador de hechos y dibujos con fuentes
   abiertas, y revisor de imagen cuadro por cuadro con la lista de rigor de `maestro/recetas/protocolo-documental.md` §5; (3) corriges todo;
   (4) video final: hoja de cuadros del MP4, saltos, repetidos y sonoridad (`control.py`). Tabla en `verificacion_3d.md`.
7. **Calcular:** `RENDER.txt` con `modo: revision` y push (solo toca `cine3d/<clave>/`, mensaje con `[sin render]`). Tarda ~15 min y queda en el
   Release `borradores-cine3d` como `<clave>_3d-revision.mp4`. **No lances cálculos entre 8:45 y 9:40 am de México** (hora de publicación).
8. **Publicar:** solo con permiso de Robert para ese shot (lo hace el admin): `modo: publicar`, `sha256`, `autorizo`.

## Trucos que costaron
- Prueba con `ARQ=native motor/cine3d/compila.sh cine3d/<clave>` y `motor/cine3d/hoja.sh cine3d/<clave> /tmp/x.jpg "0 1.5 3" 400` (0.3 s por cuadro).
- **La imagen es un espejo del sistema matemático** (derecha +x, arriba +y, hacia adentro +z): una hélice de ADN dextrógira lleva giro negativo.
- Si un objeto sale hueco o desaparece, su distancia está exagerada: acótala lejos con una esfera. Objetos repetidos por celdas: deben caber
  en su celda; para la sombra usa `ds` con más margen o salen bandas claras.
- Textura granulosa: varias frecuencias suaves (`gran`), nunca un solo ruido con umbral (parece camuflaje).
- Un material se elige comparando distancias entre objetos, no con un umbral fijo (de lejos falla).
- Línea recta de un lado a otro del mapa = polígono que cruza el meridiano 180.
