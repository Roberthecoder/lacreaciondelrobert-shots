// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=60.75f; // segundo en que entra el logo (el fondo se oscurece)
static const Tramo TR[]={{0,4.5f,esc_cielo},{4.15f,6.4f,esc_dentro},{6.05f,8.8f,esc_ojo},{8.45f,12.4f,esc_corte},{12.0f,21.6f,esc_fibras},{21.2f,24.5f,esc_luz},{24.1f,27.85f,esc_sombra},{27.5f,30.15f,esc_mueve},{29.8f,38.6f,esc_escapa},{38.25f,40.7f,esc_celu},{40.35f,47.15f,esc_gente},{46.8f,52.6f,esc_alerta},{52.25f,55.2f,esc_consulta},{54.85f,57.65f,esc_cielo2},{57.35f,59.55f,esc_dentro2},{59.2f,64.2f,esc_final}};
static float expo(float t){return 1.f-.62f*ss(60.65f,61.5f,t);}
static void prepara(){haceMoscas();haceSi();PAN.lee("rot/pantalla.raw",544,1160);}
