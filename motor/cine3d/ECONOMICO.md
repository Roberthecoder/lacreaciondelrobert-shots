# Cine 3D económico (piloto, 28 dic 2026)

Meta: la misma calidad de `LEEME.md` con un tercio del consumo. Medido el 28 dic: 16–21 dólares equivalentes por video; más de la mitad
fue volver a cargar la memoria de la sesión (no dibujar), y una pausa de más de 1 hora costó ~20 % del video. Metas del piloto: ≤ 7 dólares.

1. **Lee poco:** `LEEME.md`, este archivo, `nucleo.h` y, del shot, solo `narracion.json`, `verificacion.md` y los tiempos de la voz (con un script
   que imprima palabra→segundo en una lista corta, nunca el `.json` completo). No abras `referencias/`, `maestro/` ni las sesiones de otros shots.
2. **Reutiliza antes de dibujar.** Mira las piezas en su rama con `git show origin/claude/cine3d-<clave>:cine3d/<clave>/src/<archivo>`, sacando con
   `sed` solo el `struct` que necesitas:
   - bio-10-quimosina: enzima en listones (`Enz`, `helA`), micelas (`mic*`), red, gota, olla, planta industrial, texturas `gran`/`poros`.
   - fun-26-shiitake: cuerpo y espalda, brazo, piel por dentro, sartén, plato, moléculas en bolas y varillas, mapa de Francia.
   - cie-10-voz-grabada: cabeza, cráneo, dientes, oreja, mano, ondas de sonido.
   - fun-27-maceta: hongo, micelio, mano, estómago, matraz, perro, moléculas (`At`).
   - amb-10-microfibras: tela, fibras, agua, lavadora, frascos.
   - qui-10-gelatina-pina: cadenas y red de proteína, enzima real desde PDB (`proteina.py`), piña, lata, kiwi, olla, cuchara, reloj, termómetro, vasos de laboratorio.
   - ia-10-captcha: escritorio, monitores, manos, multitud, libro, `env.h` (reflejos; usa la versión de `cie-11-moscas-volantes`, que corrige objetos negros).
   - fun-28-gota-buller: sombrero y laminillas, basidios, esporas, pasto, microscopio con cámara, bosque. fes-13-acitron: cactus, desierto, mapa de México, rosca, balanza.
   - fun-30-chernobil: muro en ruinas, reactor, placas de Petri, hifa por dentro, estación espacial. bio-11-gila: lagarto, intestino, páncreas, receptor, reloj de arena.
   - amb-11-bolsa-tela: bolsa de tela y de plástico, mar, playa, cocina. cie-11-moscas-volantes: ojo por fuera y en corte, cielo, celular en mano.
   - qui-11-gas-estufa: estufa, nariz en corte, propano y butano, alberca, ventana.
   - fun-32-esporas-conteo: champiñón en mano y mesa, huellas de esporas, bejín, hongo de repisa, libro, libreta. fun-31-plastico: tubos, matraz, basurero, contenedores.
   - bio-12-antiveneno: caballo, alacrán, frasco, anticuerpo real, hospital, mapa con alturas por estado, velas. cie-12-tronar-dedos: mano con huesos, articulación, resonancia.
   - amb-12-plantas-aire: sala, casa en corte, cámara de laboratorio, muro de plantas, campana. ia-11-foto-celular: celular, lentes y sensor, circuito, calle de noche.
   - fun-25-papa-irlanda: papa, hoja, ADN, mapas. fes-12: fuego, chispas, multitud de luces.
3. **Diez a doce escenas** bien hechas, no veinte; cada una vive más tiempo y cambia por dentro.
4. **Imágenes chicas:** una hoja por ronda, cuadros de 200 px; solo se amplía el cuadro dudoso. Máximo 6 hojas en todo el trabajo.
5. **Escribe de corrido:** todas las escenas en 2 o 3 archivos, compila una vez, mira una hoja, corrige todo junto. Salidas de comandos cortas (`tail`).
6. **Una sola revisión externa**, no dos: un subagente con contexto propio revisa los DIBUJOS (forma, proporción, sentido, rótulos contra la voz)
   y contesta en menos de 400 palabras. Los hechos ya están aprobados en `verificacion.md`; solo se verifica lo nuevo que se rotule.
7. **Prueba a tamaño real antes de GitHub:** un cuadro por escena a 1080×1920 con `ulimit -s 1024; OMP_STACKSIZE=1M`. Las matrices grandes van
   `static thread_local`. Así un cálculo basta (dos videos se repitieron por esto).
8. **Sin pausas:** termina hasta lanzar el cálculo de una sentada. No esperes despierto: cuando salga, se revisa con una hoja del MP4 y `control.py`.
9. Al final escribe en `cine3d/<clave>/costo.md` el consumo de la sesión (`get_session`, `usage.cost_usd`) y qué piezas nuevas quedan para reutilizar.
10. **Donde sí se gasta:** el objeto del primer plano de cada escena (textura a su escala real, bordes, imperfecciones, luz). El piloto quedó algo simple en madera,
    hueso y piel. El primer cuadro tiene que decir de qué trata el video sin leer nada.
