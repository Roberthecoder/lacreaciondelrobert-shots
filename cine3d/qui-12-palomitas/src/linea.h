// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=61.0f;
static const Tramo TR[]={{0,5.2f,esc_gancho},{4.85f,11.05f,esc_corte},{10.7f,15.55f,esc_dentro},{15.2f,17.75f,esc_expres},{17.4f,21.85f,esc_revienta},{21.5f,23.05f,esc_espuma},{22.7f,25.85f,esc_mesa},{25.5f,28.4f,esc_pregunta},{28.1f,32.3f,esc_estudio},{32.0f,34.8f,esc_cuadros},{34.5f,38.0f,esc_170},{37.7f,40.35f,esc_180},{40.05f,45.3f,esc_brinco},{45.0f,50.95f,esc_sonido},{50.6f,56.15f,esc_viejitas},{55.8f,65.f,esc_final}};
static float expo(float t){return 1.f-.45f*ss(60.9f,61.8f,t);}
static void prepara(){prepVol();}
