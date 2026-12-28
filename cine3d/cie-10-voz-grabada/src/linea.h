// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=63.25f; // segundo en que entra el logo (el fondo se oscurece)
static const Tramo TR[]={{0,6.6f,esc_gancho},{6.2f,9.75f,esc_dos},{9.4f,13.05f,esc_aire},{12.75f,14.2f,esc_timpano},{13.9f,15.45f,esc_demas},{15.1f,17.8f,esc_laringe},{17.45f,20.95f,esc_craneo},{20.6f,22.65f,esc_coclea},{22.35f,25.7f,esc_pared},{25.35f,29.15f,esc_llena},{28.85f,31.3f,esc_micro},{30.95f,33.75f,esc_demas2},{33.45f,36.25f,esc_pregunta},{35.9f,41.2f,esc_ochenta},{40.85f,45.55f,esc_voces},{45.2f,49.95f,esc_calif},{49.6f,54.2f,esc_tapa},{53.85f,56.8f,esc_oclu},{56.45f,66.6f,esc_final}};
static float expo(float t){(void)t;return 1.f;}
static void prepara(){VOZ.lee("rot/voz.raw",3192,2);}
