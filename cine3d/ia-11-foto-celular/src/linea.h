// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=61.35f; // segundo en que entra el logo (el fondo se oscurece)
static const Tramo TR[]={{0,9.0f,esc_uno},{8.7f,10.95f,esc_modulo},{10.6f,14.3f,esc_pixel},{13.95f,17.3f,esc_barrida},{17.0f,21.15f,esc_rafaga},{20.75f,26.55f,esc_pila},{26.2f,29.1f,esc_placa},{28.75f,33.1f,esc_ondas},{32.7f,38.85f,esc_muro},{38.45f,43.95f,esc_lux},{43.6f,47.95f,esc_reja},{47.6f,51.1f,esc_temblor},{50.75f,54.75f,esc_red},{54.4f,64.7f,esc_final}};
static float expo(float t){return 1.f-.62f*ss(61.25f,62.1f,t);}
static void prepara(){haceFotos();haceRenglon();}
