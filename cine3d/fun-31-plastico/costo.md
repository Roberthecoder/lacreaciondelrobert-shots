# Costo · fun-31-plastico en 3D
- **Consumo:** 6.21 USD equivalentes (`usage.cost_usd`, estimación tomada al revisar el MP4; el cierre suma un poco más).
- **Voz:** 0 créditos de ElevenLabs. **Cálculo:** un intento (run 52500371577). **Revisión externa:** una, sobre 33 cuadros fijos.
- **Límite:** quedaron 20 escenas, no las 10–12 de la receta.

## Resultado
`fun-31-plastico_3d-revision.mp4` (Release `borradores-cine3d`): 67.71 s, 1080×1920, 48 fps, 3250 cuadros, 0 idénticos, −11.1 LUFS, pico −1.1 dBFS.
Dos avisos de salto (57.10 y 57.54 s): ahí caen las botellas.
sha256 `fd237693d73d54b445dcad2c59e6940dcb24f2baf34ad2680426e578d72e17db`

## Piezas nuevas para reutilizar (`src/`)
- `piezas.h`: tubos de ensayo con líquido que se aclara (`Tubos`), gradilla, 59 tubos, frasco sin oxígeno, bote de basura lleno (`Bote`), botella de PET (`botella`), bolsa anudada (`saco`), pelota de hongo.
- `micro.h`: esporas de *Pestalotiopsis* (`Conid`), enzima desde PDB por rejilla (`enz` + `enzima.py`), cadena de poliuretano que se corta, gotitas en agua, cabezas de *Aspergillus* (`Asper`), superficie de plástico con microbios (`Peli`).
- `lugares.h`: tallo abierto (`Tallo`), basurero (`Tiradero`), matraz con película que se rompe (`Matraz`), 664 fichas (`Fichas`), balanza (`Balanza`), cocina (`Cocina`), botes para separar (`Separa`), caja de Petri con halo (`Pista`).
