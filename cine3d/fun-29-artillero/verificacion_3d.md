# Revisión del shot 29 · El hongo artillero

[Hoja de 24 cuadros](hoja.jpg) · [Guion visual](guion_visual.md) · [Fuentes abiertas y dudas](referencias.md) · [Texto y tiempos originales](fuente/)

![Veinticuatro muestras de la puerta, el jardín, la apertura, la eversión, el vuelo y los testigos del estudio](hoja.jpg)

## Material y sincronía

| Control | Resultado |
|---|---|
| Rama de partida | `claude/great-hopper-o7cj63` en `fea6370f84bd34c99e4483a6dbce72aa0c4548cf` |
| Guion, narración y verificación | Se conservan los mismos objetos de Git que en `shots/fun-29-artillero/`. La nota histórica de aprobación pendiente en el JSON queda intacta. Para esta entrega se tomó la indicación de Robert y el campo `voz_aprobada`. |
| MP3 y alineación | El MP3 conserva el blob `e7f694c18f708344b322c26776a94f6d220224dd`. El original de `voz/narracion.json` se conserva como `fuente/tiempos.json`, blob `4cffa8dc33545a488a1cdc0061561371cb03c1ce`. |
| Montaje | 48 fps, 3,204 cuadros, duración de 66.75 s. La última marca de voz está en 63.704 s con el ajuste de velocidad 1.08. La pista de voz se toma del MP3, sin regenerarla. |
| Sincronía | El arranque del impulso sonoro cae en f1294, 26.9583 s. El contacto en la pintura cae en f1932, 40.25 s. A 48 kHz hay 1,000 muestras por cuadro. |
| Rótulos | Comprobados márgenes y cruces de las 27 entradas. Los dos rótulos reutilizados son la unidad y la indicación de esquema. Nombre en cursiva. Texto de las placas de 46 px o mayor. Sticker de 64.40 a 65.35 s una sola vez. El cierre reutiliza los PNG del modelo de Irlanda. |
| Sonido | La mezcla de trabajo en WAV de 24 bits y 48 kHz duró 66.75 s. La primera medición dio −11.7 LUFS. Tras corregir la ganancia, −11.2 LUFS integrados y −1.6 dBTP. Inspección del espectrograma sin tonos horizontales continuos evidentes. En Git se entrega la voz, la partitura y el mezclador reproducible en `audio.py`, igual que en el modelo. El WAV se genera en `salida/`. |
| Límites | Sin solicitud de cálculo remoto, sin publicación y sin PR. Todo el material nuevo pertenece a la carpeta del shot. |

## Revisión de imagen

| Tiempo / elemento | Observación y ajuste |
|---|---|
| 0–9 s | La cámara identifica la manija antes del viaje a la madera. Se desplazaron las filas de astillas para romper la cuadrícula. |
| 9–19 s | El amarillo pálido se abre en siete puntas y muestra una sola gleba. Se bajó el aumento final para dejar aire a las puntas. Se corrigió el oscurecimiento espurio de las fibras finas al reducir la imagen. |
| 19–29 s | Azul reservado a hidratación en el corte. Menos regularidad en la textura de las esporas. El corte anticipa el mecanismo y la toma exterior lo repite. La placa de cámara lenta espera hasta 27.39 s para dejar pasar la gleba. La copa queda evertida. |
| 29–40 s | El frente del tejado termina en la casa. La distancia al seto decide qué superficie se colorea de verde. Esto elimina las bandas sobre la calzada. Arco esquemático con la masa ampliada para verla en móvil. |
| 40–55 s | Se amplió el encuadre al raspar para separar el borde de la herramienta del rótulo. Se cuentan tres columnas de nueve tipos. La trama de las marcas es ilustrativa. |
| 55–66.75 s | La sombra y el reflejo pasan por una masa que sigue adherida. Se recupera la puerta. Logo al terminar la frase. |

## Qué se probó y qué queda pendiente

- La primera versión se compiló en Windows con Clang 22.1.8, C++20, AVX2, optimización O3 y pila de 1 MiB. Se usó una compilación en serie, con cabecera vacía de OpenMP y salida binaria en un directorio auxiliar externo al motor. Se revisó una hoja nativa de 36 muestras de 200 × 352 con dos submuestras. Esa hoja fue la base de las correcciones.
- Se perdió el acceso a la carpeta local antes de recompilar los ajustes. **La hoja entregada es una previsualización alternativa.** Se evaluaron las funciones de distancia, materiales y cámaras del C++ revisado en un intérprete escalar, con una muestra por píxel y los rótulos de esta rama. El desenfoque, las líneas finas, el brillo y el grano pueden diferir del motor nativo. No es una extracción de un MP4.
- En la comprobación escalar de las 3,204 posiciones de tiempo quedaron 72 cuadros en fundidos de dos tramos, sin huecos ni triples cruces. Las 29,484 evaluaciones de distancia, normal auxiliar y material en nueve puntos por cámara activa devolvieron valores finitos.
- Pendientes de verificación directa la compilación final con GCC/OpenMP, una muestra por tramo a resolución completa y la revisión externa independiente. El análisis de saltos, repetidos y sonoridad del MP4 corresponde a una fase posterior. No se calculó el vídeo.

### Reproducir las pruebas locales

Desde la raíz, en Linux con GCC, FFmpeg, Python, Pillow y NumPy. Los PNG ya están incluidos. `hoja.py` escribe una hoja nativa de 36 muestras en la copia de trabajo.

```bash
S=cine3d/fun-29-artillero
bash motor/cine3d/compila.sh "$S"
python3 "$S/hoja.py" --full
(cd "$S" && python3 audio.py -11)
```

El script de la hoja verifica el tamaño y contraste del RGB, fija la pila del proceso y usa `OMP_STACKSIZE=1M`. Los comandos no publican archivos ni disparan trabajos remotos.
