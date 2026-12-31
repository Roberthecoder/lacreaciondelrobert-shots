// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=61.75f;
static const Tramo TR[]={{0,8.25f,esc_gancho},{7.9f,11.8f,esc_cultivo},{11.45f,15.9f,esc_entra},{15.55f,19.8f,esc_querat},{19.45f,23.15f,esc_dano},{22.8f,31.05f,esc_raiz},{30.7f,37.0f,esc_estudio},{36.65f,42.95f,esc_mes},{42.6f,46.5f,esc_tiempo},{46.15f,51.45f,esc_regresa},{51.1f,55.95f,esc_sirve},{55.6f,66.f,esc_final}};
static float expo(float t){return 1.f-.40f*ss(61.7f,62.6f,t);}
static void prepara(){}
