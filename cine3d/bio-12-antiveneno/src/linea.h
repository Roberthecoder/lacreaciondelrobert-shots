// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=65.45f;
static const Tramo TR[]={{0,5.75f,esc_gancho},{5.4f,10.15f,esc_dosis},{9.8f,13.25f,esc_sangre},{12.9f,16.95f,esc_plasma},{16.6f,21.5f,esc_anti},{21.15f,26.15f,esc_pepsina},{25.8f,40.55f,esc_hosp},{40.2f,52.9f,esc_mapa},{52.5f,59.6f,esc_velas},{59.25f,62.35f,esc_centro},{62.0f,70.f,esc_cierre}};
static float expo(float t){return 1.f-.40f*ss(65.4f,66.3f,t);}
static void prepara(){VF.lee("rot/fab.raw","rot/fab2.raw",LFAB);VC.lee("rot/fc.raw","rot/fc2.raw",LFC);VT.lee("rot/tox.raw","rot/tox2.raw",LTOX);VP.lee("rot/pep.raw","rot/pep2.raw",LPEP);LIG.lee("rot/fabc.raw",96,9216);
  ETI.lee("rot/eti.raw",1024,512);CEN.lee("rot/cen.raw",1408,296);TP_.lee("rot/pais.raw",1560,1040);TR2.lee("rot/relieve.raw",1560,1040);EH.lee("rot/edo_h.raw",1560,1040);EB.lee("rot/edo_b.raw",1560,1040);EJ.lee("rot/edo_j.raw",1560,1040);ES.lee("rot/edo_s.raw",1560,1040);{Tex q;q.lee("rot/edo_t.raw",1560,1040);for(size_t i=0;i<q.d.size();i++)ES.d[i]+=q.d[i]*(1/255.f);}}
