# Consumo · fun-28 en 3D
Unos 6.6 dólares equivalentes (`usage.cost_usd` = 6.40 antes del cierre). Meta: ≤ 7. Dos cálculos en GitHub: el primero tronó en 6 de 20 tramos.

**Causa del primer fallo:** con el binario portátil (`x86-64-v3`), g++ 13 va gastando la pila en los ciclos largos. Con `ARQ=native` no se nota.
Se evitó marcando `NOI` (noinline) los métodos de cada escena. Arreglo general propuesto: `-maccumulate-outgoing-args` en `motor/cine3d/compila.sh` (probado aquí en 4 cuadros).
La prueba a tamaño real debe hacerse con el binario **portátil** y revisar que el programa termine en 0.

Piezas nuevas para reutilizar: lista en `guion_visual.md`.
