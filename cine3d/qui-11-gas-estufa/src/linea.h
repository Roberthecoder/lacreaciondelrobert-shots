// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=63.35f;
static const Tramo TR[]={{0,5.1f,esc_gancho},{4.75f,6.3f,esc_tanque},{5.9f,15.8f,esc_moleculas},{15.5f,17.65f,esc_nariz},{17.3f,20.9f,esc_epitelio},{20.5f,28.15f,esc_piso},{27.8f,33.2f,esc_escuela},{32.85f,34.85f,esc_sotano},{34.5f,37.75f,esc_lija},{37.45f,40.8f,esc_ceno},{40.45f,44.3f,esc_ducto},{43.95f,48.2f,esc_bolsas},{47.85f,53.7f,esc_alberca},{53.35f,58.55f,esc_aviso},{58.2f,60.5f,esc_cierre},{60.1f,67.f,esc_final}};
static float expo(float t){return 1.f-.55f*ss(63.2f,64.1f,t);}
static void prepara(){}
