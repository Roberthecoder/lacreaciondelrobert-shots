// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=58.10f;
static const Tramo TR[]={{0,5.75f,esc_gancho},{5.4f,8.15f,esc_cien},{7.8f,13.45f,esc_burb},{13.05f,19.5f,esc_colu},{19.15f,24.2f,esc_facil},{23.85f,25.75f,esc_mapa},{25.4f,30.35f,esc_gdl},{30.05f,31.75f,esc_costa},{31.45f,33.95f,esc_cancun},{33.6f,39.75f,esc_mesa},{39.4f,46.2f,esc_expres},{45.9f,48.55f,esc_ever},{48.2f,51.6f,esc_cima},{51.25f,70.f,esc_cierre}};
static float expo(float t){return 1.f-.58f*ss(57.9f,58.9f,t);}
static void prepara(){ESC.lee("rot/esc.raw",288,1424);DF.lee("df",2140,1000);CI.lee("ci",1280,1100);EV.lee("ev",2048,1024);OR_.lee("or",1600,640);TP_.lee("rot/pais.raw",1560,1040);TR2.lee("rot/relieve.raw",1560,1040);}
