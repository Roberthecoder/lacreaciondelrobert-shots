// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=64.0f; // segundo en que entra el logo (el fondo se oscurece)
static const Tramo TR[]={{0,5.85f,esc_gancho},{5.5f,10.1f,esc_nombre},{9.75f,12.05f,esc_bolsa},{11.75f,14.0f,esc_aire},{13.65f,19.15f,esc_mice},{18.9f,24.05f,esc_calor},{23.75f,27.6f,esc_abre},{27.3f,28.8f,esc_espor},{28.5f,33.55f,esc_perro},{33.2f,36.0f,esc_estom},{35.65f,38.45f,esc_quita},{38.1f,41.2f,esc_munich},{40.85f,43.35f,esc_matraz},{43.0f,46.9f,esc_molec},{46.55f,52.6f,esc_huella},{52.25f,55.95f,esc_queda},{55.65f,58.15f,esc_fungi},{57.8f,68.f,esc_cierre}};
static float expo(float t){(void)t;return 1.f;}
static void prepara(){TB.lee("rot/bolsa.raw",590,920);TF.lee("rot/etiqueta.raw",760,920);}
