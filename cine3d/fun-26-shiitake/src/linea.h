static const float T_LOGO=59.85f;
static const Tramo TR[]={{0,2.75f,esc_tabla},{2.38f,9.65f,esc_espalda},{9.3f,11.0f,esc_tronco},{10.7f,18.88f,esc_dias},{18.6f,19.75f,esc_entra},{19.4f,20.6f,esc_hifa},{20.25f,22.2f,esc_molec},{21.85f,23.8f,esc_hifa},{23.45f,26.85f,esc_macro},{26.5f,32.6f,esc_piel},{32.25f,36.5f,esc_sarten},{36.15f,38.45f,esc_molec},{38.2f,41.2f,esc_francia},{40.85f,44.85f,esc_censo},{44.5f,48.85f,esc_dura},{48.65f,53.3f,esc_cena},{52.95f,56.25f,esc_sarten},{55.9f,63.5f,esc_final}};
static float expo(float t){return 1.f;}
static void prepara(){TA.lee("rot/fr_alt.raw",1200,1091);TM.lee("rot/fr_mas.raw",1200,1091);TT.lee("rot/fr_tie.raw",1200,1091);}
