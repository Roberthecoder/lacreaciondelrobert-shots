// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=64.2f;
static const Tramo TR[]={{0,6.85f,esc_gancho},{6.55f,9.05f,esc_conid},{8.7f,11.5f,esc_tallo},{11.15f,16.3f,esc_yale},{16.0f,18.85f,esc_enzima},{18.55f,21.5f,esc_oxi},{21.2f,24.15f,esc_tiradero},{23.85f,25.85f,esc_zoom},{25.4f,27.7f,esc_gotas},{27.4f,29.4f,esc_bolsa},{29.05f,31.55f,esc_asper},{31.2f,35.85f,esc_matraz},{35.5f,40.25f,esc_fichas},{39.9f,43.15f,esc_peli},{42.8f,45.2f,esc_super},{44.85f,49.7f,esc_balanza},{49.35f,53.15f,esc_cocina},{52.85f,54.75f,esc_separa},{54.45f,58.3f,esc_pista},{57.95f,67.9f,esc_cierre}};
static float expo(float t){(void)t;return 1.f;}
static void prepara(){leeEnz();hacePUR();}
