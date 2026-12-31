// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=58.55f;
static const Tramo TR[]={{0,6.35f,esc_gancho},{5.95f,9.25f,esc_nido},{8.9f,10.35f,esc_almar},{9.95f,12.1f,esc_huevo},{11.75f,14.4f,esc_cromo},{14.0f,18.5f,esc_tercio},{18.1f,25.2f,esc_pivote},{24.85f,27.85f,esc_pregunta},{27.4f,33.9f,esc_arrecife},{33.5f,39.2f,esc_cien},{38.85f,42.65f,esc_laud},{42.2f,48.4f,esc_vivero},{48.0f,53.05f,esc_sombra},{52.7f,61.7f,esc_salida}};
static float expo(float t){(void)t;return 1.f;}
static void prepara(){TE.lee("rot/termo.raw",1120,204);TN.lee("rot/nido.raw",320,200);}
