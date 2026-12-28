// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=64.05f;
static const Tramo TR[]={{0,3.0f,esc_olla},{2.62f,4.62f,esc_micro},{4.28f,7.08f,esc_cuaja},{6.78f,11.25f,esc_becerro},{10.92f,14.5f,esc_filas},{14.15f,15.38f,esc_gota},{15.05f,17.8f,esc_enzima},{17.48f,22.2f,esc_micelas},{21.88f,26.7f,esc_choque},{26.35f,32.4f,esc_corte},{32.08f,34.9f,esc_pegan},{34.55f,36.3f,esc_red},{35.98f,39.15f,esc_pregunta},{38.8f,41.35f,esc_anillo},{41.0f,44.4f,esc_fabrica},{44.05f,49.85f,esc_planta},{49.45f,54.45f,esc_banda},{54.1f,56.3f,esc_leva},{55.95f,59.15f,esc_moho},{58.8f,67.4f,esc_queso}};
static float expo(float t){(void)t;return 1.f;}
static void prepara(){TE.lee("rot/etiqueta.raw",900,740);TE2.lee("rot/etiqueta2.raw",900,740);TQ.lee("rot/quimo.raw",96,9216);Tex b;b.lee("rot/quimo2.raw",96,9216);for(size_t i=0;i<b.d.size();i++)TQ.d[i]=((TQ.d[i]*255*256+b.d[i]*255)-32768.f)*(12.f/32767.f);}
