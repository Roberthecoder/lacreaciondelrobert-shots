# Verificación de la imagen · bio-10-quimosina (versión 3D)

- **Fecha:** 28 dic 2026. Verificador independiente (no hizo el video).
- **Qué se miró:** `guion_visual.md`; `fuente/verificacion.md` (la voz ya estaba verificada); las 6 hojas de cuadros (0–67 s, uno cada 0.5 s) y ampliaciones de 9.5, 17, 28, 34, 35.5, 38.5, 40, 40.5, 43.5, 55 y 58.5 s. Las medidas salen del cuadro (tamaño dibujado contra la barra) y del código de la escena (`src/`).
- **Signos:** ✅ correcto · ✅ esquema = simplificación aceptable · ⚠️ menor = conviene corregir · ❌ falso.
- **«Voz»** en la columna Fuente = fila ya verificada en `fuente/verificacion.md`; esa fuente no se volvió a abrir aquí, salvo JECFA FAS 28.

| # | Afirmación (rótulo o forma) | Veredicto | Fuente | Frase textual | Año |
|---|---|---|---|---|---|
| 1 | Frasco «CUAJO · quimosina · por fermentación»; «no salió de un becerro»; «lo hizo un microbio» | ✅ | JECFA FAS 28 (voz) | "recombinant DNA technology has made it possible to obtain calf chymosin as a fermentation product" | ~1990 |
| 2 | Líquido ámbar, tres gotas en una olla | ✅ esquema | Sin fuente abierta para el color | — | — |
| 3 | Bacteria en bastón, 1 µm (2.8–4.4 s y 36–39 s): dibujada de ~2.1 × 0.8 µm | ✅ | *Cell Biology by the Numbers* (book.bionumbers.org) | "a diameter of about ≈1µm, a length of ≈2µm … a cylinder with hemispherical caps" | s. f. |
| 4 | «la leche se cuaja»: en ~0.5 s se vuelve gel, la lira la corta y queda suero | ✅ esquema (tiempo acelerado; la lira se dibujó sin fuente abierta) | Ramírez-López 2012 (voz) | "la coagulación de la caseína, provocada mediante la acción combinada de enzimas proteolíticas (cuajos de distintos tipos) y calcio" | 2012 |
| 5 | Becerro mamando, de lado y en sentido contrario a la vaca; ubre entre las patas de atrás | ✅ | Fotos de *Bos taurus* citadas en `guion_visual.md` (no se volvieron a mirar) | — | — |
| 6 | «cuarto estómago / abomaso» | ✅ | 21 CFR 184.1685 (voz) | "fourth stomachs (abomasa) of calves, kids, or lambs" | 1990/1993 |
| 7 | Cuatro compartimentos; el abomaso (amarillo, abajo) es el más grande y el rumen (atrás, arriba) es menor | ✅ esquema | Penn State Extension, «Feeding the newborn dairy calf» | "The abomasum constitutes 60 percent of the young calf's stomach capacity"; tabla, recién nacido: rumen 25, retículo 5, omaso 10, abomaso 60 | s. f. |
| 8 | La leche baja por el esófago, pasa junto al retículo y el omaso y llega al abomaso, sin llenar el rumen | ✅ esquema (no se dibuja la gotera esofágica) | *BMC Vet Res*, PMC6131847; Penn State | "milk should bypass the forestomach (rumen and reticulum) and enter into the abomasum" | 2018 |
| 9 | «no alcanzaba»: se vacía el frasco y casi todas las ollas siguen líquidas; «¿otras fuentes?» | ✅ esquema | Han et al. 2025 (voz) | "Due to the scarcity of calf chymosin, since the 1960s, alternative sources of chymosin (proteinase) have been explored" | 2025 |
| 10 | «quimosina · enzima · forma real (PDB 4AA8)» | ✅ (superficie calculada desde los átomos y sin salir en espejo, según el código; colores inventados) | Archivo PDB 4AA8, abierto | "BOVINE CHYMOSIN AT 1.8A RESOLUTION"; "ORGANISM_SCIENTIFIC: BOS TAURUS" | 2013 |
| 11 | Tamaño de la quimosina contra «2 nm»: ~6.6 nm de ancho en pantalla | ✅ | Medido en 4AA8 | Distancia máxima entre átomos, más su radio: ~7.0 nm | 2013 |
| 12 | Dos lóbulos con hendidura; el brillo amarillo marca el sitio que corta | ✅ (el brillo está en los ácidos 34 y 216 del archivo) | PDB 4AA8 y `proteina.py` | — | 2013 |
| 13 | «micelas de caseína», barra 100 nm: la principal mide ~150–160 nm | ✅ | *Gels* 12:683, PMC13512830; *NPJ Sci Food*, PMC13874428 | "an average particle diameter of 133.83 ± 44.28 nm" (vaca) · "50–600 nm in diameter" | 2026 |
| 14 | «con «pelitos»»: capa de ~9–10 nm en la superficie | ✅ esquema (menos pelitos y más gruesos que los reales) | Kayihura 2024, PMC10916671 | "The layer was estimated to be 4.5–7 nm thick … although 10–12 nm has also been reported" | 2024 |
| 15 | Micelas **del fondo sin pelitos** (18–26.5 s), junto a las que sí tienen | ⚠️ menor | Kayihura 2024 | "κ‐CN located mainly on the surface as a hairy layer (or brush) provides micellar stability" | 2024 |
| 16 | «kappa-caseína»: dos micelas chocan y se separan | ✅ | Kayihura 2024 | "micellar stability by steric and electrostatic repulsive interactions between its hydrophilic C‐terminal moieties" | 2024 |
| 17 | Collar de 64 cuentas por fuera del corte (106–169) | ✅ | Kayihura 2024 | "the parent protein with 169 amino acids whereas its caseinomacropeptide fraction consists of 64 amino acids (f106–169)" | 2024 |
| 18 | Separación de 0.36 nm entre cuentas; barra 2 nm | ✅ (medido: ~0.36 nm) | *Small*, PMC13742891 | "The contour length per amino acid of an extended polypeptide chain can vary between 0.34 and 0.38 nm" | 2026 |
| 19 | «la quimosina corta aquí», «105» \| «106» | ✅ | Kayihura 2024 | "Phe 105 ‐Met 106 bond producing two peptides" | 2024 |
| 20 | El lado del 105 se queda en la micela y el del 106 se va | ✅ | Kayihura 2024 | "the hydrophobic N‐terminal fraction (f1‐105) known as para‐κ‐CN and the hydrophilic C‐terminal fraction (f106‐169)" | 2024 |
| 21 | El collar cruza la hendidura de la enzima | ✅ esquema (rotulado así; no se comprobó en qué sentido corre la cadena ni el encaje exacto) | — | — | — |
| 22 | Sin pelitos, las micelas se juntan (32–34.7 s); barra 100 nm, micelas de ~120–150 nm | ✅ | Kayihura 2024 | "rennet enzymes cut off the stabilizing hairy layer allowing the hydrophobic and Ca‐sensitive core components to aggregate" | 2024 |
| 23 | «calcio» en las uniones | ✅ | *Gels* 12:683, PMC13512830 | "calcium chelation markedly weakens rennet-induced casein gels by disrupting calcium bridges" | 2026 |
| 24 | Tamaño del calcio: bolitas de ~10–13 nm junto a una barra de 100 nm, **sin avisar que están agrandadas** | ⚠️ menor | Radio iónico del Ca²⁺ ~0.1 nm: conocimiento general, no se abrió fuente | — | — |
| 25 | «cuajada / red de micelas con grasa atrapada»: red porosa, micelas de ~150 nm, barra 1 µm | ✅ esquema | MEB de *Gels* 12:683, fig. 6 (referencia del guion); Le et al., PMC11798767 (sobre yogur) | "a network of interconnected strands that trap water, lactose, whey proteins, and fat globules, creating a gel" | 2025–2026 |
| 26 | Glóbulos de grasa de ~1–1.7 µm | ✅ | Maheshwari et al., PMC11521418 | "Milk Fat Globules are typically sized between 0.1 and 15 μm in diameter" | 2024 |
| 27 | «*Escherichia coli* · bacteria», con el ADN en el centro, sin membrana propia | ✅ esquema (tamaño: fila 3) | JECFA FAS 28 (voz) | "E. coli K12 JA198 strain" | ~1990 |
| 28 | «copia del gen del becerro» entra en un «anillo de ADN (plásmido)» | ✅ esquema (hélice muy agrandada, con pocas vueltas) | JECFA FAS 28 (voz) | "expression plasmid carrying the prochymosin A gene. The expression plasmid was derived from the widely used cloning vector pBR322" | ~1990 |
| 29 | ADN dextrógiro | ✅ (a la derecha del anillo, donde el eje es vertical, las hebras de enfrente suben hacia la derecha; el cálculo del código coincide) | *RSC Advances*, PMC13830938 | "DNA is a double helix, an antiparallel, right-handed structure with 10.5 base pairs per turn" | 2026 |
| 30 | «fabrica quimosina · moléculas agrandadas»: se juntan en un grumo dentro de *E. coli* | ✅ esquema (en rigor ahí se acumula **pro**quimosina, que después se activa; igual que en la voz) | JECFA FAS 28 | "The solid prochymosin is liberated from the producing organism by cell disruption and harvesting of "inclusion bodies"" | ~1990 |
| 31 | Grumo de ~0.5 µm (barra 0.5 µm) | ✅ esquema (más chico que el promedio publicado, pero posible) | Taylor et al., *Nat Biotechnol* 4:553. **No se pudo abrir (error 503)**: solo se vio el dato en el buscador | Sin frase textual; el buscador da un promedio de 1.28 µm (DE 0.46) | 1986 |
| 32 | «marzo de 1990», «EE. UU. la aprueba» | ✅ | Maryanski 1995 (voz) | "In March 1990, FDA issued the first regulation in the U.S. for the use in food of a substance produced by recombinant DNA techniques" | 1990 |
| 33 | Tanque de fermentación: acero, motor arriba, mirilla con burbujas y espuma, manómetro | ✅ esquema (sin fuente ni foto abierta) | — | — | — |
| 34 | «primer ingrediente hecho con ADN recombinante aprobado para comida en EE. UU.» | ✅ | Maryanski 1995 (voz) | "In 1990, FDA issued the first regulation for the use of a recombinant DNA-produced food ingredient" | 1990 |
| 35 | «levadura · *Kluyveromyces lactis*»: óvalo de ~4.9 × 3.7 µm que gema; barra 2 µm | ✅ | ATCC 52732 | "the cells are ellipsoidal, 2-6 x 2-8 µm, and occur singly, in pairs or in short chains" | s. f. |
| 36 | La levadura suelta la enzima hacia afuera | ✅ (sale como proquimosina) | JECFA FAS 28 | "During cultivation, prochymosin B was secreted into the medium" | ~1990 |
| 37 | «moho · *Aspergillus niger*»: cabezuela negra y globosa de ~56 µm; barra 50 µm | ✅ | *J. Fungi* 8:626, PMC9224856 | "A. niger heads were biseriate with globose vesicles"; tabla 3: cabezuela 38.8 µm, vesícula 20.6 µm. Otras tablas vistas solo en el buscador dan vesículas de 45–80 µm | 2022 |
| 38 | Conidios de ~3.7 µm | ✅ esquema (no se ven las fiálides) | Tabla de *Aspergillus* sección *Nigri*, vista solo en el buscador (no se abrió): 3.5–5 µm. PMC9224856 da 1.6 µm, más bajo de lo usual | Sin frase textual abierta | — |
| 39 | Tallo liso de ~4–5 µm de ancho y ~125 µm de alto | ✅ esquema (corto y algo delgado, para que quepa) | PMC9224856, tabla 3 | Ancho del conidióforo de *A. niger*: 6.7 µm. El alto (400–3000 µm) solo se vio en el buscador | 2022 |
| 40 | El moho suelta la enzima entre las hifas | ✅ | JECFA FAS 28 | "The cells secreted chymosin B in its mature form, which was recovered from the fermentation broth" | ~1990 |
| 41 | Quimosinas junto a la levadura (~0.4 µm junto a la barra de 2 µm) y al moho (~4 µm junto a la de 50 µm), **sin avisar que están agrandadas** (la real mide ~7 nm) | ⚠️ menor | Medido en 4AA8 | Ver fila 11 | 2013 |
| 42 | «queso fresco» · «cuajado, quizá, por un microbio» | ✅ (dicho como posibilidad) | Ramírez-López 2012 (voz) | "Es un queso obtenido por coagulación con cuajo" | 2012 |

**Cuenta:** 42 filas · 39 ✅ (15 de ellas «esquema») · 3 ⚠️ menores · 0 ❌.

## ¿Algún rótulo contradice la voz?

**Ningún rótulo la contradice.** Hay un roce en la imagen (fila 15): la voz dice que las micelas tienen pelitos y que por eso no se pegan, pero las del fondo salen calvas y algunas casi se tocan.

## Por corregir

1. **⚠️ Fila 41 · 54.5–59 s, levadura y moho.** Agregar «moléculas agrandadas», como en la escena de *E. coli*. Es la más importante: hay barra de escala y la enzima se ve de unas 60 a unas 600 veces más grande de lo real.
2. **⚠️ Fila 24 · 33.4–34.6 s, calcio.** Poner debajo de «calcio» un subtítulo: «iones agrandados».
3. **⚠️ Fila 15 · 18–26.5 s, micelas del fondo.** Ponerles pelitos (o un borde anaranjado con textura), o desenfocarlas y alejarlas hasta que no se note que están calvas. También separarlas para que no parezcan pegadas.

Sin ❌. Las tres ⚠️ son de rótulo o de acabado; ninguna cambia la voz.

## Cierre de la revisión (28 dic 2026)
Las tres correcciones del verificador se aplicaron: «moléculas agrandadas» en levadura y moho, «iones agrandados» bajo «calcio», y micelas del fondo con superficie de pelitos, más lejos y menos.

**Revisor de imagen (independiente): 41 observaciones (4 graves).** Resuelto: el pezón entra en la boca del becerro y la leche empieza ahí; el corte 105/106 se ve de frente (la enzima se abrió al frente, rótulo «esquema · enzima abierta al frente») con los números hasta el final; sin bloques en el ADN; pipeta de vidrio con nivel y perilla; frasco con etiqueta «CUAJO de becerro»; ollas ya cuajadas desde el inicio; frasco de la fábrica igual en color al de la cocina, lleno y tapado en cámara; rótulos fuera de la boquilla y de la cabezuela del moho; cabezuelas que se oscurecen poco a poco; pelitos cortados que se alejan; red con huecos; choque más cerca; la quimosina sale del tramo dorado; ubre y pelo rehechos; cuajada cortada a la vista.
**Queda como esquema o límite:** la rebanada de queso se separa sola (sin cuchillo); el frasco del cierre se ve cortado a la derecha para dejar libre el logo; Robert sale 0.95 s sobre el queso; tanque, lira y color ámbar del cuajo sin foto de fuente abierta.

## Video final (Release `borradores-cine3d`, 28 dic 2026)
`bio-10-quimosina_3d-revision.mp4` · 67.25 s · 1080×1920 · 48 cuadros/s · sha256 `dfea6a15a7b13f60d701c7ba43640e9953fd3643dc509db79682f077f38bc0a4`
Control automático de los 3228 cuadros: 0 idénticos, 0 saltos; −11.0 LUFS, pico −1.3 dBFS. A ojo: hoja del MP4 con un cuadro cada 0.58 s y 8 cuadros grandes. Voz contra la aprobada: 0 ms de desfase en los 10 tramos medidos.
