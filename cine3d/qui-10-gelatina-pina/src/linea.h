// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=61.2f;
static const Tramo TR[]={{0,5.35f,esc_gancho},{5.0f,8.95f,esc_hueso},{8.6f,11.2f,esc_fibra},{10.85f,17.85f,esc_red},{17.5f,19.9f,esc_pina},{19.42f,23.1f,esc_enzima},{22.75f,28.2f,esc_corta},{27.9f,30.9f,esc_pregunta},{30.5f,40.1f,esc_lab},{39.8f,41.45f,esc_apaga},{41.1f,44.0f,esc_lata},{43.65f,46.6f,esc_intacta},{46.25f,53.7f,esc_kiwi},{53.35f,66.f,esc_cierre}};
static float expo(float t){return 1.f-.55f*ss(61.1f,62.f,t);}
static void prepara(){TE.lee("rot/etiqueta.raw",1200,600);TE2.lee("rot/p40.raw",560,184);TE3.lee("rot/p80.raw",560,184);TQ.lee("rot/brome.raw",96,9216);Tex b;b.lee("rot/brome2.raw",96,9216);for(size_t i=0;i<b.d.size();i++)TQ.d[i]=((TQ.d[i]*255*256+b.d[i]*255)-32768.f)*(12.f/32767.f);}
