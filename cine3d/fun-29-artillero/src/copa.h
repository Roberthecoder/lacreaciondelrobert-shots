#pragma once
// Escala natural de macro: 1 unidad = 1 mm. El corte y la repetición
// usan la misma superficie y el mismo centro de apoyo que la vista entera.
namespace art {
static inline vf radio(vf x,vf y){return vsqrt(x*x+y*y);}
static inline vf grano(V3 p){
    return noise3(p*4.f)*.46f+noise3(p*15.f)*.31f+noise3(p*52.f)*.23f;
}
static inline Mat madera(V3 p,vf id){
    vf u=p.x+2.f*id,w=p.z+p.y*.6f;
    vf h=w*8.f+noise(u*.72f,w*3.f)*1.6f+noise(u*1.8f,w*4.f)*.38f;
    vf a=fbm(u*1.4f,h*1.8f,3),b=noise(u*.4f,h*3.f);
    vf e=sat(.44f*a+.36f*b+.22f*noise(u*8.f,h*2.f)+.12f*vsin(h*4.f));
    V3 c=mix(rgb(.052f,.014f,.006f),rgb(.54f,.239f,.079f),e*e);
    return mate(c*(.65f+.65f*fract(id*7.2f)),.83f,.024f);
}
struct Exterior:Base{
    Exterior(){
        luz.L={-.55f,.95f,-.62f}; luz.c={2.75f,2.35f,1.85f};
        luz.cielo={.37f,.41f,.51f}; luz.suelo={.18f,.125f,.09f};
        luz.cL={.8f,.35f,.6f}; luz.contra={.58f,.46f,.33f};
        luz.lsom=3.2f; luz.pen=7; luz.grosor=.22f; pasos=164;
    }
    V3 fondo(V3 r)const{
        vf h=fbm(r.x*5.f+3.f,r.y*6.f,3);
        return mix(rgb(.011f,.047f,.045f),rgb(.48f,.72f,.27f),h*h)
            +rgb(1.1f,1.f,.61f)*sst(.68f,.92f,h);
    }
    V3 reflejo(V3 r)const{
        vf a=sst(.4f,.52f,r.y)*sst(.79f,.73f,r.y)*sst(.72f,.6f,vabs(r.x+.2f));
        vf b=sst(.94f,.99f,dot(r,norm(v3(.7f,.21f,-.56f))));
        return mix(rgb(.023f,.032f,.042f),rgb(.35f,.52f,.73f),sat(r.y))
               +rgb(2.7f,2.6f,2.4f)*a+rgb(4.6f,3.1f,1.4f)*b;
    }
};
static void barra(const Cam& c,float mm,float a){
    BARpx=HT*.5f*mm/(c.tv*c.foco); BARa=a;
}
static Mat gleba(V3 p){
    vf k=grano(p*1.35f);
    Mat m=mate(mix(rgb(.008f,.002f,.001f),rgb(.155f,.032f,.008f),k*k),.245f,.07f,.018f);
    m.rug=.16f+.19f*k;
    return m;
}
// El borde de la membrana es fijo. El centro cruza el plano del borde y se hace convexo.
static inline vf membrana(vf r,vf y,float h,float flecha,float R,float esp){
    vf u=vmin(r/R,1.f);
    vf f=y-h-flecha*(1.f-u*u);
    return vmax((vabs(f)-esp)/std::sqrt(1.f+4.f*flecha*flecha/(R*R)),r-R);
}
struct Copa:Exterior{
    float abre=0,agua=0,giro=0,vuelo=0;
    bool corte=false;
    Copa(){luz.lsom=1.75f; eps=.0013f; pasos=205; paso=.74f; lejos=19;}
    float curv()const{return -.51f+.048f*agua+1.07f*giro;}
    f3 centro()const{return {.33f*vuelo,1.12f+curv()+.53f+vuelo,0};}
    vf exterior(V3 p,vf r)const{
        vf y=p.y-.94f;
        vf t=vatan2(p.z,p.x);
        vf lob=1.f-vabs(fract(t*(7.f/(2.f*PI))+.085f*vsin(t*3.f))-.5f)*2.f;
        vf punta=1.07f+.46f*lob+.083f*vsin(t*5.f+.6f)+.036f*vsin(9.f*t);
        vf top=mix(F(2.04f),punta,F(abre));
        vf lev=sst(.9f,1.7f,p.y);
        vf rr=r-.027f*vsin(3.f*t+1.1f)*sst(.2f,.7f,r)-.014f*vsin(11.f*t+y*4.f);
        vf esfera=radio(rr,y)-.983f;
        vf labio=rr-.985f-(p.y-1.f)*.326f;
        vf forma=mix(esfera,labio,lev*abre);
        vf grosor=.185f-.088f*lev;
        vf cascaron=vmax(forma,-forma-grosor);
        cascaron=smax(cascaron,(p.y-top)*.61f,.034f);
        return smin(cascaron,elip(p-v3(0,.22f,0),.74f,.29f,.74f),.08f);
    }
    struct Partes{vf pared,mem,bola,base;};
    Partes partes(V3 p)const{
        vf r=radio(p.x,p.z);
        vf pared=exterior(p,r);
        vf mem=membrana(r,p.y,1.12f,curv(),.91f,.049f+.022f*agua);
        vf bola=len(p-v(centro()))-.46f;
        if(corte){pared=vmax(pared,-p.z);mem=vmax(mem,-p.z);bola=vmax(bola,-p.z);}
        vf piso=p.y+.048f+.028f*vsin(p.x*3.f+p.z*5.f);
        return{pared,mem,bola,piso};
    }
    vf d(V3 p)const{
        auto q=partes(p);
        return vmin(vmin(q.pared,q.mem),vmin(q.bola,q.base));
    }
    vf df(V3 p)const{
        auto q=partes(p);
        vf gr=noise3(p*42.f)-.5f;
        vf lab=q.pared+.009f*gr+.012f*(noise3(p*12.f)-.5f);
        vf suelo=q.base+.012f*noise(p.x*4.f,p.z*57.f);
        return vmin(vmin(lab,q.mem),vmin(q.bola+gr*.0019f,suelo));
    }
    Mat mat(V3 p,V3,V3)const{
        auto q=partes(p);
        vf k=grano(p),r=radio(p.x,p.z);
        vf dentro=sst(.92f,.72f,r-.35f*vmax(p.y-1.f,0.f));
        vf vello=sat((k-.34f)*1.8f+.36f*sst(1.27f,.55f,p.y)-dentro*.76f);
        V3 ambar=mix(rgb(.66f,.239f,.018f),rgb(.99f,.75f,.33f),vello);
        ambar=ambar*(.62f+.62f*noise3(p*78.f));
        Mat m=mate(ambar,.61f,.04f,.21f);
        vf banda=sst(.32f,.46f,vabs(fract(vatan2(p.x,p.y-1.2f)*9.f)-.5f));
        V3 a=mix(rgb(.86f,.357f,.039f),rgb(.96f,.684f,.168f),sat(r*.62f+k*.29f));
        if(corte){
            // El azul recorre el espesor, sin llenar de líquido el hueco.
            vf entra=sst(-.04f,.08f,F(agua)-(.86f-r)*.95f);
            a=mix(a,rgb(.042f,.64f,.73f),entra*.76f)*(1.f-.42f*banda);
        }
        Mat aguaM=mate(a,.22f,.079f,.24f);
        aguaM.ce=a;aguaM.emi=F(.15f);
        m=elige(q.mem<q.pared,aguaM,m);
        Mat g=gleba(p-v(centro()));
        if(corte){
            vf u=p.x*17.f+1.37f*p.y,w=(p.y-centro().y)*19.f+vsin(12.f*p.x);
            vf s=noise(vfloor(u),vfloor(w)),j=noise(vfloor(w)+27.f,vfloor(u));
            vf motas=sst(.325f,.15f,radio(fract(u)-.21f-.58f*s,fract(w)-.75f+.53f*j))*(.44f+.56f*s);
            g.a=mix(g.a,rgb(.46f,.21f,.058f),motas*sst(.04f,.007f,p.z));
        }
        m=elige(q.bola<vmin(q.mem,q.pared),g,m);
        Mat b=madera(p,F(.84f));
        b.a=mix(b.a,rgb(.57f,.491f,.32f),sst(1.36f,.55f,r)*sat(k*1.25f));
        return elige(q.base<vmin(q.bola,vmin(q.mem,q.pared)),b,m);
    }
};
// Grosor mínimo de muestreo para no oscurecer el suelo con pelos subpíxel.
// Se conserva la cobertura reduciendo la opacidad. Prueba de profundidad en trazo().
static void fibra(Buf& b,const Cam& c,const std::vector<f3>& curva,float mm,f3 color,float op){
    for(size_t i=1;i<curva.size();i++){
        float x,y,z,u,w,v;
        if(!proy(c,curva[i-1],x,y,z)||!proy(c,curva[i],u,w,v))continue;
        float radio=mm*HT/(c.tv*(z+v))*(1.f-.64f*i/curva.size());
        float r=std::max(1.13f,radio);
        trazo(b,x,y,u,w,r,color,op*radio/r,(z+v)*.5f);
    }
}
static void filamentos(Buf& b,const Cam& c){
    for(int i=0;i<330;i++){
        float a=azar(i,2)*2*PI,r=.35f+azar(i,8)*.64f;
        f3 q{r*std::cos(a),.013f,r*std::sin(a)};
        std::vector<f3> linea{q};
        for(int j=1;j<=9;j++){
            a+=1.36f*(azar(i,j+20)-.5f);
            q=q+f3{.082f*std::cos(a),.003f*std::sin(j*1.6f),.082f*std::sin(a)};
            linea.push_back(q);
        }
        fibra(b,c,linea,.005f,{.85f,.74f,.56f},.57f);
    }
}
static void pelusa(Buf& b,const Cam& c,float abre){
    for(int i=0;i<2900;i++){
        float az=2*PI*azar(i,400),h=1.3f*azar(i,401)-.98f;
        float ra=std::sqrt(1-h*h),l=.013f+.059f*azar(i,404);
        f3 n{ra*std::cos(az),h,ra*std::sin(az)};
        f3 p=f3{0,.94f,0}+n*(.976f+.021f*std::sin(3*az+1.1f));
        if(p.y>1.04f+.22f*(1-abre))continue;
        fibra(b,c,{p,p+n*l+f3{l*.4f,l*.25f,0}},.0027f,{.97f,.79f,.45f},.48f);
    }
}
} // namespace art

static void esc_estrella(Buf& b,float t,Cam& c){
    using namespace art;
    Copa e;e.abre=ss(14.15f,15.73f,t);
    float k=ss(8.9f,13.7f,t),j=ss(13.48f,16.83f,t);
    float az=mx(-.56f,.46f,lin(8.87f,19.47f,t)),el=.29f+.86f*j-.27f*ss(17,19.5f,t);
    f3 a{0,.85f+.22f*j,0};
    float d=6.35f-1.92f*k-.32f*ss(15.7f,19.5f,t);
    c=mira(a+f3{std::sin(az)*std::cos(el),std::sin(el),-std::cos(az)*std::cos(el)}*d,a,63,0,.024f);
    traza(b,e,c);filamentos(b,c);pelusa(b,c,e.abre);dof(b,c);
    barra(c,1,ss(9.2f,9.45f,t)*(1-ss(18.85f,19.1f,t)));
}
static void esc_corte(Buf& b,float t,Cam& c){
    using namespace art;
    Copa e;e.corte=true;e.abre=1;e.agua=ss(19.75f,22.12f,t);
    e.giro=ss(23.8f,24.48f,t);e.vuelo=.56f*ei(24.25f,25.1f,t);
    float k=ss(22,25.2f,t);
    c=mira({.32f-.52f*k,1.85f,-4.25f-.45f*k},{0,1.04f+.42f*k,0},62);
    traza(b,e,c);
}
static void esc_disparo(Buf& b,float t,Cam& c){
    using namespace art;
    Copa e;e.abre=e.agua=1;e.giro=ss(26.82f,26.985f,t);
    float u=std::max(0.f,t-26.958333f);
    e.vuelo=std::max(0.f,7.1f*u-.65f*u*u);
    float m=ss(27.1f,28.92f,t);
    c=mira({.93f-1.65f*m,3.19f+.78f*m,-4.52f+.83f*m},{0,1.41f-.30f*m,0},65,0,.012f);
    traza(b,e,c);filamentos(b,c);pelusa(b,c,1);dof(b,c);
    barra(c,1,ss(26.74f,26.95f,t)*(1-ss(28.75f,29.f,t)));
}
struct Saltador:art::Exterior{
    float giro=0,y=0;
    vf goma(V3 p)const{
        vf r=art::radio(p.x,p.z);
        return art::membrana(r,p.y-y,.52f,giro,.95f,.067f);
    }
    vf d(V3 p)const{return vmin(p.y,goma(p));}
    vf df(V3 p)const{return d(p);}
    Mat mat(V3 p,V3,V3)const{
        return elige(p.y<goma(p),mate(rgb(.024f,.14f,.14f)*(.57f+.51f*art::grano(p)),.5f),
                    mate(rgb(.91f,.084f,.026f),.32f,.06f,.07f));
    }
};
static void esc_goma(Buf& b,float t,Cam& c){
    Saltador e;float f=ss(26.05f,26.16f,t),u=lin(26.15f,26.87f,t);
    e.giro=mx(-.45f,.45f,f);e.y=-.45f*f+1.57f*4*u*(1-u);
    c=mira({1.3f,2.15f,-4.15f},{0,.69f+.62f*u,0},55,0,.025f);
    traza(b,e,c);dof(b,c);
}
