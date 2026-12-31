// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=61.55f;
static const Tramo TR[]={{0,2.80f,esc_pareja},{2.45f,5.65f,esc_levadura},{5.35f,10.95f,esc_cuerpo},{10.6f,14.5f,esc_vecinas},{14.2f,15.9f,esc_capsula},{15.6f,18.8f,esc_antib},{18.45f,24.5f,esc_formas},{24.15f,30.4f,esc_corte},{30.05f,34.0f,esc_lab},{33.65f,37.15f,esc_toxina},{36.85f,39.1f,esc_membrana},{38.8f,41.95f,esc_raton},{41.65f,47.65f,esc_placas},{47.35f,49.3f,esc_bebe},{49.0f,53.4f,esc_buro},{53.1f,56.05f,esc_algodon},{55.75f,61.35f,esc_calma},{61.0f,66.f,esc_final}};
static float expo(float t){return 1.f-.40f*ss(61.5f,62.4f,t);}
static void prepara(){hacePiel();}
