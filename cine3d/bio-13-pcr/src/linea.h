// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=67.95f;
static const Tramo TR[]={{0,5.95f,esc_gancho},{5.6f,8.8f,esc_hisopo},{8.45f,11.5f,esc_virus},{11.1f,13.35f,esc_maquina},{13.0f,30.3f,esc_ciclo},{29.8f,36.8f,esc_duplica},{36.35f,44.45f,esc_klenow},{44.05f,48.75f,esc_manantial},{48.35f,53.3f,esc_bacterias},{52.95f,57.0f,esc_taq},{56.65f,63.05f,esc_camino},{62.7f,72.f,esc_cierre}};
static float expo(float t){return 1.f-.40f*ss(67.9f,68.8f,t);}
static void prepara(){VTA.lee("fuente/taqadn.bin",LTAQ);VTQ.lee("fuente/taq.bin",LTQ);KL.resize((size_t)NKL*KKL*3);FILE*q=fopen("fuente/klenow.bin","rb");if(!q||fread(KL.data(),4,KL.size(),q)!=KL.size()){fprintf(stderr,"falta klenow\n");exit(2);}fclose(q);armaHelice();armaVirus();}
