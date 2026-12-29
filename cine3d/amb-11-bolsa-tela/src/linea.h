// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=58.45f;
static const Tramo TR[]={{0,7.75f,esc_gancho},{7.3f,13.15f,esc_muelle},{12.75f,18.3f,esc_algodon},{17.9f,24.75f,esc_clima},{24.35f,27.8f,esc_pilas},{27.4f,30.85f,esc_ozono},{30.45f,36.35f,esc_londres},{35.95f,39.95f,esc_playa},{39.5f,46.15f,esc_fosa},{45.75f,53.35f,esc_cocina},{52.95f,56.3f,esc_regreso},{55.85f,61.6f,esc_persona}};
static float expo(float t){(void)t;return 1.f;}
static void prepara(){TB.lee("rot/bolsa.raw",1000,720);TK.lee("rot/ticket.raw",400,640);}
