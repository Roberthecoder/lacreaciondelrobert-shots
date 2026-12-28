// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=62.45f; // segundo en que entra el logo
static const Tramo TR[]={{0,5.55f,esc_tambor},{5.15f,10.75f,esc_malla},{10.3f,15.75f,esc_fibra},{15.4f,18.0f,esc_colad},{17.65f,21.5f,esc_planta},{21.1f,31.4f,esc_corte},{31.0f,33.55f,esc_campo},{33.1f,38.35f,esc_lodo},{37.95f,45.35f,esc_frascos},{44.95f,51.05f,esc_lava},{50.65f,56.55f,esc_filtro},{56.15f,59.6f,esc_puesto},{59.15f,65.7f,esc_fin}};
static float expo(float t){(void)t;return 1.f;}
static void prepara(){TReg.lee("rot/regla.raw",1800,900);TPan.lee("rot/panel.raw",1800,450);}
