#pragma once
static const float T_LOGO=63.75f;
// Adelanto mudo. El mismo peridiolo pasa del macro al esquema de vuelo
// y termina en la pintura. Se conserva el reloj del audio desde f240.
static void esc_adelanto(Buf& b,float t,Cam& c){
    using namespace art;
    if(t<1.875f){
        Copa e;
        e.abre=.58f+.42f*ss(0,.68f,t);
        e.agua=1;
        e.giro=ss(1.04f,1.3125f,t);
        float u=std::max(0.f,t-1.2708333f);
        e.vuelo=5.1f*u-.64f*u*u;
        float k=ss(0,1.47f,t),s=ss(1.16f,1.82f,t);
        f3 foco=mx(f3{0,1.08f,0},e.centro(),.86f*s);
        f3 ojo=mx(f3{1.32f,3.38f,-3.63f},f3{-.61f,1.24f,-3.92f},k);
        c=mira(foco+ojo,foco,63,0,.014f);
        traza(b,e,c);filamentos(b,c);pelusa(b,c,e.abre);dof(b,c);
        barra(c,1,ss(0,.15f,t)*(1-ss(1.08f,1.32f,t)));
    }else if(t<4.25f){
        esc_vuelo(b,35.94f+4.31f*lin(1.875f,4.25f,t),c);
    }else{
        esc_marca(b,.21f+.61f*(t-4.25f),c);
    }
}

static const Tramo TR[]={
    {0,5.10f,esc_adelanto}, {4.92f,9.15f,esc_astillas},
    {8.87f,19.47f,esc_estrella}, {19.19f,25.06f,esc_corte},
    {25.06f,26.73f,esc_goma}, {26.73f,29.25f,esc_disparo},
    {29.01f,35.82f,esc_luz}, {35.82f,40.25f,esc_vuelo},
    {40.25f,45.14f,esc_pintura}, {44.98f,54.96f,esc_campo},
    {54.76f,58.76f,esc_tiempo}, {58.58f,66.75f,esc_marca}
};
static float expo(float){return 1.f;}
static void prepara(){}
