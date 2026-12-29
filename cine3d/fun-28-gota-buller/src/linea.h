// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=66.95f;
static const Tramo TR[]={{0,4.95f,esc_gancho},{4.6f,10.15f,esc_basidio},{9.8f,34.45f,esc_gota},{34.15f,37.85f,esc_lab},{37.5f,39.65f,esc_lev},{39.35f,41.0f,esc_oreja},{40.7f,43.35f,esc_tira},{43.05f,47.15f,esc_fuerza},{46.85f,54.6f,esc_caida},{54.3f,57.85f,esc_frena},{57.55f,61.3f,esc_especies},{60.95f,72.f,esc_cierre}};
static float expo(float t){(void)t;return 1.f;}
static void prepara(){}
