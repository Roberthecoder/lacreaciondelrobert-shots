// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=60.55f;
static const Tramo TR[]={{0,6.2f,esc_gancho},{5.85f,8.05f,esc_machaca},{7.75f,11.85f,esc_celulas},{11.5f,17.75f,esc_enzima},{17.4f,22.15f,esc_melanina},{21.8f,25.7f,esc_corte},{25.3f,28.3f,esc_sinox},{27.95f,37.1f,esc_estudio},{36.8f,39.45f,esc_limon},{39.15f,42.25f,esc_acido},{41.95f,45.4f,esc_plastico},{45.1f,51.25f,esc_hueso},{50.95f,55.55f,esc_cobre},{55.25f,66.f,esc_final}};
static float expo(float t){return 1.12f-.50f*ss(60.4f,61.3f,t);}
static void prepara(){VP.lee("rot/ppo.raw","rot/ppo2.raw",LPPO);NOM.lee("rot/nom.raw",1032,864);trozos();golfP();}
