static const float T_LOGO=71.35f;
static const Tramo TR[]={{0,4.85f,esc_rosca},{4.45f,10.1f,esc_biz},{9.75f,14.55f,esc_mapa},{14.2f,17.2f,esc_dentro},{16.85f,19.25f,esc_agua},{18.95f,24.3f,esc_corte},{23.95f,29.75f,esc_cazo},{29.4f,37.15f,esc_osm},{36.8f,43.6f,esc_arranca},{43.2f,50.4f,esc_crece},{50.05f,55.9f,esc_ley},{55.55f,61.3f,esc_receta},{60.95f,69.0f,esc_rosca2},{68.55f,74.1f,esc_fin}};
static float expo(float t){(void)t;return 1.f;}
static void prepara(){TAN.lee("rot/anios.raw",1100,1180);TP.lee("rot/pais.raw",1560,1040);TR_.lee("rot/relieve.raw",1560,1040);TZ.lee("rot/zona.raw",1560,1040);}
