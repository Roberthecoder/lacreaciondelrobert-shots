// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=65.15f;
static const Tramo TR[]={{0,4.85f,esc_gancho},{4.55f,7.40f,esc_gente},{7.05f,20.75f,esc_mesa},{20.35f,23.85f,esc_grano},{23.5f,25.95f,esc_colores},{25.6f,28.1f,esc_noalcanza},{27.8f,35.25f,esc_buller},{34.9f,41.8f,esc_repisa},{41.45f,46.4f,esc_bejin},{46.05f,50.0f,esc_caida},{49.65f,55.3f,esc_loteria},{54.95f,59.1f,esc_libreta},{58.75f,64.45f,esc_mancha},{64.1f,72.f,esc_cierre}};
static float expo(float t){(void)t;return 1.f;}
static void prepara(){TXL.lee("rot/libro.raw",590,820);TXN.lee("rot/libreta.raw",1036,1344);TXB.lee("rot/boleto.raw",1240,328);}
