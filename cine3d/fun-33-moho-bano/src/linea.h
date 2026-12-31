// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=64.3f;
static const Tramo TR[]={{0,5.65f,esc_gancho},{5.35f,8.35f,esc_aire},{8.0f,10.35f,esc_germina},{10.05f,11.6f,esc_hisopo},{11.3f,15.75f,esc_cien},{15.4f,17.75f,esc_clado},{17.4f,20.3f,esc_cola},{19.95f,23.4f,esc_baci},{23.05f,25.9f,esc_tabla},{25.55f,27.95f,esc_stachy},{27.6f,30.85f,esc_tabla2},{30.5f,34.75f,esc_hoja},{34.4f,36.6f,esc_tres},{36.25f,39.35f,esc_nariz},{39.0f,41.95f,esc_bronq},{41.6f,47.95f,esc_osaka},{47.6f,53.4f,esc_sirve},{53.05f,59.25f,esc_tallar},{58.9f,64.55f,esc_cierre},{64.0f,72.f,esc_limpio}};
static float expo(float t){return .80f+.18f*ss(15.4f,15.8f,t)*(1-ss(17.4f,17.8f,t))+.18f*ss(23.1f,23.4f,t)*(1-ss(27.6f,28.f,t));}
static void prepara(){TXD.lee("rot/dial.raw",512,512);TXH.lee("rot/hoja.raw",1056,896);}
