// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=58.55f;
static const Tramo TR[]={{0,7.3f,esc_gancho},{6.95f,11.55f,esc_lab},{11.2f,15.0f,esc_luna},{14.65f,23.65f,esc_caja},{23.3f,30.85f,esc_corte},{30.5f,38.0f,esc_mesa},{37.65f,42.4f,esc_litros},{42.0f,48.1f,esc_cuenta},{47.8f,50.85f,esc_bote},{50.55f,52.0f,esc_ventana},{51.6f,53.05f,esc_campana},{52.85f,54.15f,esc_fachada},{53.9f,63.f,esc_cierre}};
static float expo(float t){return 1.f-.45f*ss(58.4f,59.3f,t);}
static void prepara(){}
