// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=60.15f; // segundo en que entra el logo (el fondo se oscurece)
static const Tramo TR[]={{0,5.95f,esc_gancho},{5.6f,10.05f,esc_reactor},{9.7f,12.95f,esc_37},{12.65f,17.3f,esc_oscuros},{16.95f,21.2f,esc_piel},{20.85f,22.85f,esc_arbol},{22.4f,28.05f,esc_pared},{27.7f,37.1f,esc_lab},{36.8f,42.3f,esc_colonias},{41.95f,49.1f,esc_hipo},{48.8f,52.0f,esc_iss},{51.6f,55.4f,esc_sensor},{55.05f,63.8f,esc_cierre}};
static float expo(float t){(void)t;return 1.f;}
static void prepara(){}
