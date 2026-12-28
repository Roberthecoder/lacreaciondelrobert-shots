// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=69.10f;
static const Tramo TR[]={{0,3.05f,esc_gancho},{2.62f,5.0f,esc_estrella},{4.55f,9.55f,esc_cohete},{9.12f,16.85f,esc_colores},{16.45f,18.55f,esc_estallar},{18.0f,26.2f,esc_pozo},{25.7f,31.1f,esc_pozos},{30.6f,34.05f,esc_pregunta},{33.6f,40.95f,esc_azul},{40.5f,47.2f,esc_aparato},{46.75f,50.1f,esc_huellas},{49.65f,53.15f,esc_cesio},{52.7f,55.65f,esc_cesio2},{55.2f,62.35f,esc_dato},{61.9f,72.1f,esc_cierre}};
static float expo(float t){(void)t;return 1.f;}
static void prepara(){}
