// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=58.65f; // segundo en que entra el logo (el fondo se oscurece)
static const Tramo TR[]={{0,4.75f,esc_gancho},{4.35f,9.55f,esc_liquido},{9.2f,14.4f,esc_jalas},{14.0f,17.7f,esc_cavidad},{17.35f,24.45f,esc_estudio},{24.1f,27.7f,esc_video},{27.4f,30.65f,esc_otra},{30.3f,33.05f,esc_disuelve},{32.7f,35.2f,esc_reloj},{34.85f,42.45f,esc_modelo},{42.1f,48.6f,esc_medico},{48.25f,53.95f,esc_manos},{53.6f,62.2f,esc_final}};
static float expo(float t){return 1.f-.62f*ss(58.55f,59.4f,t);}
static void prepara(){DIP.lee("rot/diploma.raw",890,630);}
