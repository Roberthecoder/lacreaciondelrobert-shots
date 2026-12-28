// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=69.25f; // segundo en que entra el logo (el fondo se oscurece)
static const Tramo TR[]={{0,6.55f,esc_cocina},{6.25f,11.5f,esc_hoja},{11.15f,15.4f,esc_pelusa},{14.95f,20.05f,esc_espo},{19.82f,22.45f,esc_entra},{21.75f,24.6f,esc_bosque},{24.35f,29.5f,esc_pared},{29.1f,34.9f,esc_parien},{34.4f,44.0f,esc_irl},{43.5f,51.2f,esc_herb},{50.85f,63.0f,esc_mapa},{62.5f,72.4f,esc_cocina}};
static float expo(float t){(void)t;return 1.f;}
static void prepara(){TJ.lee("rot/tarjeta.raw",1640,940);TI.lee("rot/tierra.raw",1900,2400);SI.lee("rot/sierra.raw",1900,2400);}
