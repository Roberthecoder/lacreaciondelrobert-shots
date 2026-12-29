// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=60.1f; // segundo en que entra el logo (el fondo se oscurece)
static const Tramo TR[]={{0,5.0f,esc_duelo},{4.65f,14.35f,esc_tablero},{14.0f,19.6f,esc_gente},{19.2f,26.45f,esc_red},{26.1f,28.65f,esc_pregunta},{28.3f,32.35f,esc_viejo},{31.95f,36.4f,esc_libro},{36.0f,40.5f,esc_biblio},{40.15f,43.55f,esc_calle},{43.2f,50.45f,esc_casilla},{50.1f,55.7f,esc_califica},{55.35f,64.f,esc_cierre}};
static float expo(float t){return 1.f-.62f*ss(60.0f,60.9f,t);}
static void prepara(){AT.lee("rot/atlas.raw",768,3072);PG.lee("rot/pagina.raw",1000,1400);PB.lee("rot/cajas.raw",1000,1400);}
