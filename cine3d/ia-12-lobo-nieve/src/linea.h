// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=63.0f; // segundo en que entra el logo (el fondo se oscurece)
static const Tramo TR[]={{0,4.62f,esc_gancho},{4.3f,12.4f,esc_fotos},{12.05f,17.75f,esc_regla},{17.4f,26.6f,esc_aula},{26.25f,29.55f,esc_marca},{29.2f,41.25f,esc_hosp},{40.9f,46.35f,esc_ficha},{46.0f,51.35f,esc_lunar},{51.0f,54.85f,esc_discos},{54.5f,57.25f,esc_recorte},{56.9f,60.95f,esc_datos},{60.6f,67.f,esc_final}};
static float expo(float t){return 1.f-.62f*ss(62.9f,63.75f,t);}
static void prepara(){haceFotos();haceRX();}
