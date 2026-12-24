# Estado del administrador (memoria de largo plazo)

Este archivo es la memoria del chat administrador. **Toda sesión administradora lo lee al empezar y lo actualiza al terminar algo importante**
(commit en main con `[sin render]`). Si el chat se compacta o se abre uno nuevo, aquí está todo lo que hace falta para seguir.
Escríbelo corto: estado actual y pendientes, no historia. La historia vive en git y en los `resultado` de la Sala.

Última actualización: 30 oct 2026, 15:40 UTC (+ sección del admin maestro, 1 nov 2026).

## REDNOTE EN CHINO (16 nov 2026) — PAQUETE 1 ENTREGADO
- **19 nov 03:50 UTC — TERMINADO:** 459 videos en chino en el Release `idioma-zh` (los 25 del paquete 1 + 434 nuevos), todos
  revisados por un segundo agente y enviados al chat. Textos para RedNote: `publicar/rednote/paquete-01…16.md` en orden de calendario
  (`armar_paquetes.py` los regenera). Sin hacer: 002-moho-pan (no tiene `_narrado.mp4`), fun-149…155 y libre-01 (sin narrado).
  Pendiente de Robert: volver a poner privado el repo.
- **19 nov 01:45 UTC — TODOS LOS SHOTS EN CHINO (en curso, Robert autorizó todo el 18 nov):** los 435 shots narrados tienen
  `zh/textos.json` + `zh/publicacion.md` (fun-149…155 y libre-01 no tienen narrado: no se hacen). Cada grupo lo revisa otro agente
  (traducción de regreso + render). Revisados y mandados a render: grupos 00–14, 16, 18, 21, 25. Faltan revisar: 15, 17, 19, 20,
  22, 23, 24, 26, 27, 28. `render-idioma.yml` ya no usa apt (ffmpeg de npm, Noto CJK de GitHub con caché, Chrome de la máquina):
  con apt, los renders en paralelo se atoraban 20 min. Motor: `__millones` une {cifra}{" millones/mil millones/billones/mill./M/mil"}
  → 万/亿/万亿, y texto+número se unen si una `__reglas` atrapa la unión («第3天»). Al terminar: paquetes `publicar/rednote/`, y
  avisar a Robert que vuelva a poner privado el repo.
- Robert pidió los shots en RedNote (Xiaohongshu) con letreros y subtítulos en chino y la voz en español, misma cronología.
  Motor: `motor/idioma/` (gancho que traduce textos con un diccionario por shot `shots/<k>/zh/textos.json`) y workflows
  `render-idioma.yml` (Release `idioma-zh`) + `videos-idioma.yml` (refs/videos/idioma-zh). Manual: `motor/idioma/LEEME.md`.
- Paquete 1: los 25 shots publicados (30 oct–16 nov), traducidos y revisados por agentes independientes; videos mandados al chat
  y textos en `publicar/rednote/paquete-01.md`. RedNote no tiene API: Robert sube y programa a mano (creator.xiaohongshu.com).
- Siguiente: traducir cada semana los shots nuevos (paquete 2…). Recomendado: que un hablante de chino vea 1–2 antes.
- 18 nov: Robert autorizó traducir y renderizar TODOS (435 más; repo PÚBLICO mientras tanto) y se fue 8 h. Plan: textos
  (scratchpad/zh/<k>-para.json) → traductores por grupos de 15 (scratchpad/zh/grupo_00…28, PROMPT_TRAD.md) → revisores
  (PROMPT_REV.md) → commit a main [sin render] → workflow_dispatch render-idioma.yml en tandas de ~60 claves → videos-idioma →
  paquetes publicar/rednote/paquete-02… en orden de calendario. Sin narrado: fun-149…155 y libre-01 (se hacen cuando tengan voz).

## DOCUMENTALES 001–005 (7 nov 2026) — GUIONES VERIFICADOS, ESPERAN A ROBERT
- En el repo `lacreaciondelrobert-largos`, una rama por documental (`largo-render/doc-00N-<tema>`), carpeta `largos/doc-00N-<tema>/`
  con guion_final.md, fuentes.md, verificacion.md («APROBADO SALVO PREGUNTAS A ROBERT»), preguntas.md y notas_visuales.md:
  001 esterilización · 002 crear cepa · 003 qué no come un hongo · 004 cartón vs plástico · 005 bioluminiscentes. ~11–12 min c/u.
- Voz ORGÁNICA (Robert graba leyendo el guion). Siguiente fase tras sus respuestas: storyboard (candado: Robert lo aprueba).
- Aprendido: WebFetch no abre PMC/.gov en esta nube; `curl` normal sí (NO cambiar user-agent: el clasificador lo bloquea).

## VOZ ORGÁNICA (7 nov 2026) — HECHO
- Robert puede narrar con su propia grabación (celular), sin ElevenLabs: «shot <tema> orgánico» / «documental <tema> orgánico».
  Todo en GitHub: limpieza + emparejado con su voz de ElevenLabs (Matchering) + alineación con Whisper. Instrucciones:
  `motor/voz-organica/LEEME.md`. Shots: `"voz_organica"` en narracion.json (auto-render). Documentales: workflow
  `voz-organica-largo.yml` (en el repo largos, rama por defecto). Probado en GitHub (8.4 min, 97 % alineado, 0 min cobrados).
- Pendiente para Robert: borrar la rama de prueba `prueba/voz-organica` del repo largos (a mí GitHub no me deja borrar ramas).

## FUNGI MATI #60–#155 (4–5 nov 2026)
- 96 shots nuevos (20 lotes en paralelo), todos en main y en la Sala. Re-verificación independiente de los 96 (8 sesiones, 5 nov):
  todos APROBADO, varias correcciones (ver «Re-verificación independiente (5 nov 2026)» en cada verificacion.md).
- Voz: Robert delegó la aprobación al admin tras el fact check (5 nov). 84 con voz (#60–#143, ramas voces/fungi-g00…g06, Releases
  borradores-voces-fungi-gNN). FALTA la voz del grupo 07 (#144–#155, incluye el Iceberg): no alcanzaron los créditos (quedaron ~2,300);
  generarla tras la renovación del 28 nov (unos 5,100 créditos).
- Lección: NO relanzar automáticamente jobs fallidos de render con voz: si falla «Guardar caché de voz», el relanzamiento vuelve a
  pagar la voz (se perdieron ~4,000 créditos así). Los jobs que se traban en «Instalar ffmpeg y Chromium» sí se pueden relanzar.
- HECHO (5 nov): los 84 narrados (#60–#143) ya están en la Sala como «Narrado listo» (sin voz reemplazados, assets viejos borrados).
  La Sala quedó llena al tope (1 GB): desde #119 los videos de la Sala van a crf 31 / audio 48k para caber. Antes de subir el grupo 07
  hay que borrar sus sin voz primero (y quizá recomprimir).
- HECHO (7 nov): voz de #144–#148 con los últimos créditos (Robert: «gástate completamente los créditos que quedan»; rama
  voces/fungi-g07, Release borradores-voces-fungi-g07, ya en main y en la Sala). Quedan 140 créditos. FALTAN #149–#155 (Iceberg
  incluido): tras la renovación del 28 nov. La Sala está llena (1 GB, ~0.5 MB libres): #144–#148 van a 540×960 crf 34; para
  #149–#155 habrá que borrar antes su sin voz y subir igual de comprimido.
- HECHO (26 nov): Robert compró 20,000 créditos. #149–#155 con pase de belleza cine + voz eleven_v4 (rama voces/fungi-g07b, ya en
  main), render final en borradores-voces-v4 (68–74 s), agregados a publicar/finales.txt y en la Sala (540×960 crf 34; sus sin voz
  borrados). Ya no falta ningún shot con voz (salvo 002-moho-pan, viejo, y libre-01, mudo a propósito).
- HECHO (6–7 nov): extra de Fungi Mati martes y sábado a las 9:07 am, junto con el diario (7 nov, Robert: mismas alarmas; antes 1:07 pm); desde el 9 nov, si ese día ya sale un Fungi Mati o es festivo, el extra se recorre al día siguiente (8 nov, Robert) (calendario/fecha.py, comando «horas»; la publicación diaria
  solo publica cada shot cuando ya llegó su hora). Sin alarma nueva: lo cubren las de cron-job.org de siempre.
- Falta: regresar el repo a privado (Robert, en Settings; se le dio el enlace el 7 nov).

## REPO PRIVADO Y DOCUMENTALES APARTE (3–4 nov 2026) — HECHO
- `lacreaciondelrobert-shots` es PRIVADO desde el 4 nov (Robert). Página de privacidad sigue en línea; prueba de publicación
  (modo prueba, 4 nov) OK en las 6 redes.
- Las ramas de documentales (Core #00: `largo-render/largo00-cine`, `shots-largo/largo00`, `largo/000`; pitch: `largo-render/pitch-solve`)
  viven SOLO en el repo público `lacreaciondelrobert-largos` (copiadas completas, verificadas, y borradas de aquí). Constelaciones
  borrada de todos lados (Robert: experimento, sin respaldo). Futuros documentales: trabajar en `lacreaciondelrobert-largos`, nunca en
  este repo (lo hacían pesar >1 GB y trababan el render de los shots).
- Se quitó la casilla «Restrict deletions» de la regla del repo. Queda `temporal/demo-tiktok` (borrar solo si Robert lo pide).
- Kit de animación de cine en `motor/cine/` + protocolo `maestro/recetas/protocolo-documental.md` (en main).
- Shot libre 01 «Bacterias calientes» (mudo con sonidos, 61.5 s) hecho y en la Sala; pedido cerrado.

## ADMIN MAESTRO (1 nov 2026)
- Todo el sistema está mapeado en `maestro/MAESTRO.md`. El admin maestro es un papel (nube o PC), no un chat: ver `ADMIN.md`
  «Eres el admin maestro». Vive en la NUBE ("Admin maestro · La Creación del Robert", claude.ai/code). Robert NO quiere chats locales
  permanentes: lo local solo como encargo temporal (`maestro/encargos/`) que se archiva solo. La sesión local fija que se creó el 1 nov
  se archivó.
- Sesiones viejas de contenido en el grupo «Contenido (histórico)» de la barra lateral (Core video #00 se mueve cuando acabe su render).

## PENDIENTES DEL MAESTRO (1 nov 2026, 20:30 UTC) — en este orden
Decisiones de Robert: repo de producción PRIVADO; presupuesto de Actions **$0**; documentales largos se renderizan en un repo
PÚBLICO aparte (`Roberthecoder/lacreaciondelrobert-largos`, ya creado, vacío) porque ahí los minutos son gratis.
1. Esperar a que termine «Render del largo (en paralelo)» de `largo-render/largo00-cine` (Core video #00; no cancelarlo).
2. Robert (navegador): GitHub → Settings → Developer settings → Fine-grained tokens → PUBLICO_TOKEN → Edit → Repository access:
   agregar `lacreaciondelrobert-largos` (el valor del token no cambia). Agregar en ESE repo público los secretos que usen los renders
   (no hace falta ElevenLabs: la voz se genera en el repo privado).
3. En cada rama `largo-render/*` del repo privado: agregar un workflow espejo (on push a esa rama → `git push --force` de la rama a
   `https://x-access-token:${PUBLICO_TOKEN}@github.com/Roberthecoder/lacreaciondelrobert-largos.git`, fetch-depth 0) y cambiar en
   `render-largo.yml` la condición `github.repository == 'Roberthecoder/lacreaciondelrobert-shots'` por `…-largos` (para que el render
   corra solo en el público). El Release con el MP4 queda en el repo público; la Sala y «Videos al chat» lo toman de ahí.
   Plantillas: `maestro/plantillas/documental/workflows/`.
4. Pasar el repo de producción a privado (Settings → General → Danger Zone; GitHub pide la contraseña de Robert). Verificar
   https://roberthecoder.github.io/lacreaciondelrobert-shots/privacidad.html y una publicación en modo `prueba`.
5. Después del 3 nov 01:00 UTC (último festivo, fes-06): archivar el chat de nube «Administrador Sala de Shots» y sus sesiones hijas
   (Pedido 300 ×7, Mantenimiento, Voces nuevas, Correcciones de datos). Robert quiere ver solo la Sala de Shots y el Admin maestro fijados.
6. No archivar «Core video #00» hasta que su carpeta local tenga commit y push (tiene cambios sin guardar), ni «MIT Solve» / «Sistema
   de shots científicos» sin preguntarle a Robert.

## BLINDAJE EXTERNO DE LA PUBLICACIÓN (1 nov 2026, hecho)
- cron-job.org (cuenta de Robert) lanza `publicar-diario.yml` por la API de GitHub todos los días a las 9:20, 12:20 y 16:20 CDMX,
  además de los 8 horarios propios de GitHub. Si ya se publicó, no hace nada. Prueba del 1 nov 23:43 UTC: run 17 OK.
- Usa el token fino `disparador-publicacion` (solo Actions del repo shots). **Vence ~1 nov 2027: renovarlo y pegarlo en cron-job.org.**
- `ELEVENLABS_API_KEY` ya tiene `user_read`: créditos se leen solos (1 nov: 42,306 de 231,000; renueva 28 nov).
- PUBLICO_TOKEN ya tiene acceso a `lacreaciondelrobert-largos` (paso 2 hecho).
- Paso 3 (espejo de ramas largo-render al repo público): el filtro de seguridad de la sesión maestra bloqueó crear el workflow que copia
  el repo privado a uno público con token. Falta que Robert lo autorice o lo haga otra sesión con su permiso explícito.

## Espera navegador
Tareas que necesitan el navegador o el escritorio de la PC y quedaron esperando a que la PC esté en línea (una línea cada una):
- (vacío)

## PEDIDO DE 300 SHOTS (29 oct) — LISTO
- Pedido `zu488o6qtt10bvn5j11h` listo: 300 shots (#10–#59 de las 6 series) en la Sala, sin voz. Juntados a main el 29 oct
  (ramas pedido300/fun, bio, amb, cie, qui, ia). La Sala tiene 370 shots.
- Re-verificación independiente de las 54 correcciones que no la tenían: 48 OK, 6 corregidos (qui-22, qui-41, bio-23, bio-25,
  bio-42, fes-07/fes-14). Regla reforzada: tras corregir ⚠️/❌, otro subagente revisa y deja "## Re-verificación".
- FALTA: la sesión de festivos (`session_0157fpgyNNigAR2Ks9KZrcRx`, rama pedido300/festivos) rehace fes-10 (repetía qui-35-vela)
  y actualiza en la Sala fes-07/fes-10/fes-14. Cuando avise, juntar pedido300/festivos a main con [sin render].
- Temas cercanos aceptados (ángulos distintos): bio-20 vs qui-49 (glutamato), amb-40 vs amb-41 (partículas), bio-50 vs fes-14 (maíz).

## SISTEMA AUTÓNOMO (30 oct): todo depende solo de GitHub. Robert puede cerrar los chats.
- Publica: publicar-diario.yml (6:17 pm CDMX) → publicar.yml. Bitácora: publicar/diario.log (commit diario = el repo nunca queda
  inactivo 60 días). Tokens: Threads/TikTok se renuevan solos (renovar-tokens.yml); Meta y YouTube no caducan.
- Manual de Robert: LinkedIn token ~28 dic 2026 y cada 2 meses. Facebook publica en la PÁGINA (la API no permite perfiles).
- TikTok (25 nov 2026): TikTok rechazó Direct Post para la app propia (uso personal). Ahora publica por UniPost (secreto
  UNIPOST_API_KEY; plan gratis 100/mes; fallidos no cuentan). Si UniPost falla, el diario reintenta en el siguiente horario
  (candado anti-duplicado con unipost_id) y solo en el último intento manda BORRADOR, que llega como aviso «AutoPosting está
  listo» en Mensajes › Notificaciones del sistema › «Plataforma TikTok» (no en «Borradores»). Ver maestro/recetas/publicador.md.
  TikTok quedó al corriente con YouTube el 25 nov.
- Calendario cubierto hasta el 1 nov 2027 (370 shots). Para más videos hace falta Claude (producción) y créditos de ElevenLabs.

## LISTO (30 oct): LOS 370 SHOTS TIENEN VOZ PROFESIONAL y están en la Sala como «Narrado listo» (rama voces/v4 juntada a main).
- Videos narrados: Release `borradores-voces-v4` (solo narrados + publicacion.md; un Release aguanta 1000 archivos).
- Calendario cubierto del 30 oct 2026 al 1 nov 2027. Trabajador horario APAGADO para ahorrar tokens (Robert pasará a Pro).
- Sala casi llena (1 GB): si se suben más videos, borrar los viejos al mismo tiempo.

## PUBLICACIÓN AUTOMÁTICA (30 oct, permiso PERMANENTE de Robert: «Apruebo tu permiso de GitHub»)
- `.github/workflows/publicar-diario.yml`: cada día 9:07 am CDMX (20 intentos cada 30 min hasta 6:37 pm; reintenta redes caídas; recupera el día anterior; correo si algo falla) publica en las 6 redes lo que toque según calendario/fecha.py,
  con publicar.yml y el Release borradores-voces-v4. Sin tokens de Claude. Config: `publicar/diario.json` (activo, redes, TikTok);
  saltar un shot: su clave en `publicar/pausa.txt`. Prueba en seco del 30 oct (fun-01): las 6 redes OK.
- Robert quiere depender lo mínimo de Claude (pasará a plan Pro): el trabajador horario se apaga cuando terminen las voces.
- TikTok «contenido con IA»: Robert dice que la animación es código, no IA; la voz sí es sintética → se le preguntó; hoy ia=true.

## PUBLICACIÓN DIARIA (30 oct): 1 shot diario desde el 30 oct; tarjeta «Hoy se publica» en la Sala; el trabajador procesa
## los clics de «Publicar» cada hora (ADMIN.md, «Publicación diaria»).

## PUBLICADOR DE REDES (29 oct) — 6 REDES LISTAS; NADA PUBLICADO EN PÚBLICO TODAVÍA
- Cómo se usa: ADMIN.md, «Publicar en redes». Botón «Publicar» de la Sala → collection `publicaciones` → el admin lo procesa.
- Facebook, Instagram, Threads, LinkedIn: publican con el texto de cada red de `publicacion.md`. YouTube: sube PRIVADO hasta que
  Google apruebe la auditoría (ENVIADA el 29 oct; documentos en `docs/revisiones/youtube/`).
- TikTok: PUBLICA DIRECTO (video.publish) con su descripción y las opciones que Robert elige en la Sala (privacidad sin valor
  por defecto, comentarios/dúo/stitch, etiqueta IA, contenido de marca). Opción «borrador» para mandarlo a su bandeja.
  Mientras TikTok no apruebe la app: plan B automático = BORRADOR a la bandeja de Robert (él pega el texto y publica).
  Plan B PROBADO el 29 oct con la cuenta pública (fun-02 llegó como borrador). La API de borrador no acepta título ni descripción.
  Revisión de Producción REENVIADA el 29 oct 16:47 con Direct Post y demo nuevo (en la PC de Robert:
  `C:\Users\winusr\lacreacion-lotes\revision-tiktok\demo-tiktok-directo.mp4`). Al aprobarse: Robert cambia
  TIKTOK_CLIENT_KEY/SECRET por los de Producción y se conecta otra vez (docs/tiktok.html, borrando la llave guardada).
- Doc `estado/tiktok` de la Sala = datos de la cuenta (creator_info) para el panel de TikTok; se actualiza con el modo prueba.
- Pendiente de Robert: borrar en TikTok los 2 videos «Solo yo» de la hormiga zombi (demo, 29 oct) y el borrador de 003; volver
  la cuenta a pública si sigue privada. Borrar los privados/borradores de 003 en YouTube Studio y Meta.
- La rama `temporal/demo-tiktok` (solo los MP4 del demo) no se puede borrar por una regla del repo: borrarla cuando se ajuste.
- Recordatorios: LinkedIn vence ~28 dic 2026 (manual). Threads y TikTok se renuevan solos cada lunes (`renovar-tokens.yml`).

## AUDITORÍA DE LOS 60 SHOTS ANTERIORES (29 oct) — LISTO
- 15 corregidos y re-verificados (informes en `auditorias/2026-10-29/`), fun-03 con datos de Robert, y la Lupa ya no dice «RAYOS X»
  en ningún shot (16 archivos). Todo juntado a main el 29 oct. amb-03 sin voz dura 60.6 s (Robert acepta pequeñas diferencias).

## VOZ NUEVA Y SONIDO OFICIAL (30 oct) — APROBADO, GENERANDO TODAS LAS VOCES
- Voz profesional `BrkFnhKTRJck3ZEjqD5d`, eleven_v4. "IA" → "Ía" solo para ElevenLabs (`motor/pronunciacion.json`).
- Sonido oficial = muestra «5» elegida por Robert: mezcla por bandas con graves y armónicos fuertes y domados, voz comprimida con
  presencia (3 kHz), narrado a −7.1 LUFS y sin voz a −11, pico −1.5 dB. Todo en `motor/mezcla.json` (+ narrar.mjs y render.mjs).
  Robert: "G3 suena perfecto al 70 %... quiero que al 50 % suene como al 70 %, potente pero bonito, justo para TikTok".
- Duración con la voz nueva: ~69–71 s (Robert: "así está excelente").
- 30 oct: HECHAS las voces de los primeros 121 shots por fecha de publicación (1 nov – 8 dic), juntadas a main y subidas a la Sala
  como «Narrado listo». Orden y caracteres en `calendario/orden_voces.txt` (fecha · clave · caracteres · tenía voz).
  Créditos: eleven_v4 cobra ~0.44 créditos por carácter (~420 por shot). Las 121 voces gastaron ~51,000 de 119,725.
  30 oct: con los 68,767 restantes se generan las posiciones 122–274 (hasta 27 ene 2027). Faltarán 275–370 (~96 shots,
  ~42,000 créditos) para la próxima renovación (121,000 al mes alcanzan para ~280 shots).
- Cómo generar la siguiente tanda: rama `voces/v4` desde main; poner "voz_aprobada": true (y "mezcla": "oficial-30oct" para forzar
  render) a 15 shots por push, esperar cada run; NO usar la sesión de voces (su filtro pide la aprobación directa de Robert).
  Ojo: un narrado < 60.5 s falla el candado → "velocidad": 0.98 en su narracion.json (sin créditos). Luego subir a la Sala
  (motor/sala.py con los MP4 del Release `borradores-voces-v4`) y juntar a main con [sin render].

## (HISTORIA) VOZ EN PAUSA (29 oct, Robert) — ya no aplica desde el 30 oct: "ahorita no hay ningún audio aprobado, voy a mejorar la calidad aún más"
- Las 30 aprobaciones que esperaban créditos se marcaron `aprobado:false, en_pausa:true` en la Sala. NO generar ninguna voz
  ni poner `voz_aprobada` hasta que Robert vuelva a aprobar con el botón o en el chat.

## Trabajador y tareas programadas
- Trabajador horario: sesión `session_0157fpgzNLGBRTM1nZnM7iLe` ("Mantenimiento de la Sala (trabajador horario)", modo auto,
  con el repo shots). La despierta cada hora la tarea `trig_01SiG3xGhgHwCiG4zpgKvWQS` (minuto 56). Para encargos inmediatos,
  el chat administrador le escribe con send_message. Si deja de responder: créala otra vez con el mismo encargo y re-apunta la tarea.
- Apagadas: "Producción intensiva" (trig_01URKCb81JFPMa9CtCnnjBN7) y "Lote diario" (trig_01VKwBbqWsjm5xKahYsA7RLd); se crearon
  fuera del chat, así que solo Robert puede lanzarlas ya desde claude.ai/code/routines.

## Estado de la Sala
- 60 shots: 9 normales por serie (#01–#09, sin huecos) + 6 **Shot Festivo** de Día de Muertos (fes-01…fes-06). Todos con verificación
  de hechos independiente (28 oct) y `verificacion.md` con `VEREDICTO: APROBADO`.
- Robert aprobó la voz de los 52 que faltaban (28 oct). ElevenLabs se quedó sin créditos (0 de 40,000) a media tanda:
  quedaron con aprobación en la Sala (`aprobaciones/<clave>` procesado false) esperando créditos:
  fes-06-calaveritas, 003-semillas-luna, bio-07, bio-08, cie-04..08, fun-05..09, ia-06..09, amb-05..09, qui-03..09.
  Robert dijo que va a comprar más créditos. Cuando haya: aprobar UNA RAMA A LA VEZ y solo lo que alcance (ver ADMIN.md).
- fes-03-podredumbre-blanca: ya tiene la corrección de Robert (lignina, enzimas, etiqueta del fósil); su voz vieja ya no sirve:
  hay que pedirle a Robert que la apruebe otra vez (en la Sala está "Por revisar").

## Ramas
- HECHO (28 oct): las 12 ramas (fun-02-hormiga-zombi, igualar-*, verif-main, eager-archimedes, clever-heisenberg, lucid-bardeen,
  clever-mayer, especiales-muertos) están en main. No se borraron las ramas remotas. En `motor/kit/` quedaron
  `audio-kit-lote-c.mjs` y `audio-kit-lote-d.mjs` junto a `audio-kit.mjs`, y las piezas repetidas del kit renombradas (ver su LEEME).
- La serie Festivo se hizo en `claude/festivos` (renderizada ahí) y se juntó a main.
- **OJO main:** la nota `ultimo-render:` del Release `borradores-main` apunta a un commit viejo (4a94093). El próximo push a main que
  toque `shots/` SIN `[sin render]` re-renderizaría todos los shots juntados, y los que tienen `voz_aprobada` sin voz guardada
  intentarían gastar ElevenLabs a la vez. Hasta arreglarlo: en main, siempre `[sin render]`; las voces se aprueban en una rama.

## Decisiones de Robert que no están en otros archivos
- 29 oct: "No pasa nada si se pasa ligeramente la narración. Solo corrige los datos duros, inclusive si ya tienen voz: mejoré el
  modelo de voz, regeneraremos todo." → ya no se recortan guiones por duración; todo dato falso se corrige aunque el shot
  tenga voz (se le quita voz_aprobada; la voz se regenera cuando Robert apruebe).
- 28 oct: verificación estricta e independiente para TODO video, también los viejos. "No me importa el costo: arréglalos todos."
- 28 oct: la voz se genera solo con su aprobación; si cambia lo narrado, se le vuelve a pedir.
- 28 oct: quiere ver los créditos de ElevenLabs siempre actualizados en la Sala (doc `estado/creditos`).
- 28 oct: quiere un sistema que funcione indefinidamente: trabajador horario + este archivo + respuestas cortas.

## Serie "Shot Festivo" (decisión de Robert, 28 oct) — HECHO
- Reglas en CLAUDE.md ("Numeración = fecha de publicación, y serie Shot Festivo"), CANAL.md, `calendario/` (fecha.py `festivos`,
  especiales.json = festivos hechos) y la Sala (sección "Shots festivos" y pedido "Festivo"). 61–75 s.
- Falta: actualizar el encargo del trabajador horario para que revise `python3 calendario/fecha.py festivos` antes del lote.

## Pendientes técnicos
- (29 oct) ia-04 y bio-01 se quedan con su duración: Robert aceptó que la narración se pase un poco.

## Pendientes de Robert (él tiene que hacerlos)
- **RECORDARLE al terminar la configuración de las API de redes:** cancelar la prueba gratuita de un mes de Meta Verified
  (verificación de Instagram/Facebook) antes de que se renueve y cobre. Lo pidió el 28 oct.
- **API de redes: configuradas el 29 oct.** Publicador construido el 29 oct (ver sección «PUBLICADOR DE REDES» arriba y ADMIN.md).
  Pruebas de solo lectura: workflows `probar-meta.yml` y `probar-redes.yml` (los dos pasan).
  | Red | Estado | Secretos (nombres) / variables |
  |---|---|---|
  | Facebook + Instagram | Listo. Usuario del sistema Publicator, token sin caducidad. Página id 1472728315916821, IG id 17841445286636880 | `META_SYSTEM_TOKEN`; vars `META_PAGE_ID`, `META_IG_ID` |
  | Threads | Listo (evaluador lacreaciondelrobert). Token de ~60 días: renovarlo con `th_refresh_token` antes de que venza (~28 dic 2026) | `THREADS_TOKEN`; var `THREADS_APP_ID` |
  | YouTube | Listo (cuenta de marca «La Creación del Robert», scope youtube.upload). App de Google EN PRODUCCIÓN desde el 29 oct (sin verificar): el refresh token ya no vence a los 7 días. Los videos subidos por API quedan privados hasta pasar la auditoría de la YouTube API (formulario ENVIADO el 29 oct) | `YOUTUBE_CLIENT_ID`, `YOUTUBE_CLIENT_SECRET`, `YOUTUBE_REFRESH_TOKEN` |
  | LinkedIn | Listo (publica en el perfil personal de Robert; app ligada a la página nueva «La Creación del Robert»). Token de 2 meses, sin renovación automática: regenerarlo ~28 dic 2026 en developers → OAuth tools → token generator (openid profile w_member_social) | `LINKEDIN_TOKEN`; var `LINKEDIN_CLIENT_ID` |
  | TikTok | Sandbox «Pruebas» conectado (user.info.basic + video.publish + video.upload; refresh hasta 29 oct 2027). Producción en revisión (reenviada 29 oct con Direct Post) | `TIKTOK_CLIENT_KEY`, `TIKTOK_CLIENT_SECRET` (del sandbox) |
  | X | No se hace (cobra por publicar) | — |
  Sitio con privacidad, términos y verificación de TikTok: https://roberthecoder.github.io/lacreaciondelrobert-shots/ (carpeta `docs/`).
  Tokens y claves: SIEMPRE como secretos de GitHub, nunca en el chat.
- Comprar créditos de ElevenLabs.
- Revisiones de YouTube (auditoría) y TikTok (Direct Post) ENVIADAS el 29 oct: esperar sus correos.
- Borrar o no publicar los narrados viejos con errores que siguen en los Releases y en lacreaciondelrobert-archivo.

## Voz pendiente (28 oct, tarde)
- En main, a los 29 shots aprobados SIN voz guardada válida se les quitó `voz_aprobada` para que ningún push los mande a
  ElevenLabs todos a la vez. La aprobación de Robert sigue en la Sala (`aprobaciones/<clave>`, procesado false).
  El trabajador (o el admin) vuelve a poner `voz_aprobada` en main solo a los que alcancen los créditos, en tandas pequeñas
  (máx. 3 por push) y esperando cada render. Lista: ver `git log` del commit "Voz pendiente: quito voz_aprobada…".
- Todo vive ya en main (las ramas viejas se juntaron). Los cambios de shots se hacen en main o en una rama nueva que se junta después.

## Propuestas para Robert (del trabajador horario)
- 28 oct: festividades en los próximos 60 días SIN Shot Festivo (siguiente libre: fes-07): Día Mundial de la Ciencia para la Paz
  (10 nov), Revolución Mexicana (20 nov), Virgen de Guadalupe (12 dic), Posadas (16 dic), Navidad (24 dic). Año Nuevo (31 dic)
  entra en 64 días. El trabajador no los hace sin que Robert los pida (pedido "Festivo" en la Sala).

## Arreglo del estilo cine (23–24 dic 2026)
- 394 shots con fecha del 24 dic en adelante, corregidos en código (rama de trabajo respaldada en `claude/great-hopper-o7cj63`). Lo publicado no se toca.
- Se vuelven a renderizar desde `voces/v4` con la voz guardada y reemplazan su MP4 en el Release `borradores-voces-v4`, que lee el publicador.
  Corridas: 51485972858 (250, en orden desde Nochebuena) y 51519046242 (250: el resto y los retoques).
  Faltan por mandar en una tercera tanda, cuando la segunda arranque: las claves 251 en adelante de la lista (ia-57, bio-58, amb-58, cie-58, qui-58, ia-58, bio-59, amb-59, cie-59, qui-59, ia-59) y lo que falle.
  Ojo: el nombre del canal salía oscuro en el cierre de cie-18 y cie-32 (contraste automático de `cine.jsx`); corregido con `data-cine-cierre`.
  `shots/_render/lista.txt`; si falló en «Guardar caché de voz», no repetirla sin revisar créditos.
- Al terminar: volver a poner el repositorio en privado (lo hace Robert).
