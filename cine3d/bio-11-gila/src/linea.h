// Línea de tiempo: cada escena entra en a y sale en b; donde se traslapan hay fundido.
static const float T_LOGO=65.45f;
static const Tramo TR[]={{0,5.95f,esc_gancho},{5.6f,10.1f,esc_sonora},{9.75f,13.55f,esc_intestino},{13.2f,16.75f,esc_pancreas},{16.4f,20.15f,esc_tijera},{19.8f,21.95f,esc_mitad},{21.6f,25.3f,esc_pregunta},{24.95f,31.6f,esc_lab},{31.25f,33.4f,esc_exendina},{33.05f,37.65f,esc_cerradura},{37.3f,39.75f,esc_amino},{39.4f,42.0f,esc_resbala},{41.65f,47.3f,esc_relojes},{47.0f,48.95f,esc_cubeta},{48.6f,50.9f,esc_matraz},{50.55f,56.2f,esc_ozempic},{55.85f,60.0f,esc_huevos},{59.65f,70.f,esc_cierre}};
static float expo(float t){return 1.f-.45f*ss(65.4f,66.3f,t);}
static void prepara(){VD.lee("rot/dpp.raw","rot/dpp2.raw",116);VR.lee("rot/rec.raw","rot/rec2.raw",124);}
