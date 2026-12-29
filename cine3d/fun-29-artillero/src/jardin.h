#pragma once
namespace art {
// El reflejo de la calle recorre el esmalte al mover la cámara.
static V3 esmalte(V3 p,float dia){
    vf y=p.y+.048f*vsin(3.f*p.x)+.27f*p.x;
    vf brillo=sst(-.4f,.33f,vsin(3.f*y+dia));
    return mix(rgb(.35f,.47f,.52f),rgb(.91f,.90f,.76f),brillo);
}
struct Puerta:Exterior{
    float llega=0;
    Puerta(){luz.lsom=.84f;luz.c={1.83f,1.65f,1.48f};eps=.00077f;pasos=100;}
    vf lamina(V3 p)const{
        vf z=-p.z+.048f*p.y*p.y+.015f*vsin(p.y*7.f);
        vf hueco=elip(p-v3(0,.57f,-.09f),.64f,.29f,.21f);
        return smax(z,-hueco,.046f);
    }
    vf manija(V3 p)const{
        V3 q=p-v3(0,.6f,-.228f);q.z-=.24f*q.x*q.x;
        return smin(caja(q,.795f,.097f,.083f,.075f),
            caja(q-v3(.63f,0,.062f),.18f,.122f,.12f,.06f),.035f);
    }
    vf mancha0(V3 p)const{
        V3 q=p-v3(0,0,-.004f-(1-llega)*.39f);
        return elip(q,.012f,.011f,.011f-.004f*llega);
    }
    vf d(V3 p)const{
        return vmin(vmin(lamina(p),manija(p)),vmin(mancha0(p),caja(p-v3(0,1.63f,0),4,.047f,.072f,.027f)));
    }
    vf df(V3 p)const{return d(p);}
    Mat mat(V3 p,V3,V3)const{
        vf x=p.x*4.7f,z=p.y*4.7f;
        vf k=noise(vfloor(x),vfloor(z)),j=noise(vfloor(x)+11.f,vfloor(z));
        vf luna=radio(fract(x)-.18f-.64f*k,fract(z)-.16f-.68f*j);
        vf puntos=sst(.068f,.042f,luna)*sst(.41f,.53f,k);
        V3 base=esmalte(p*.34f,.32f);
        base=mix(base,rgb(.014f,.009f,.006f),puntos);
        base=mix(base,rgb(.02f,.048f,.064f),sst(1.55f,1.6f,p.y));
        base=mix(base,rgb(.027f,.036f,.051f),sst(.016f,.008f,vabs(p.x-.99f)));
        Mat m=mate(base,.26f,.079f);
        Mat h=mate(mix(rgb(.82f,.81f,.71f),rgb(.017f,.02f,.027f),
           sst(.012f,.006f,vabs(p.x-.52f))),.23f,.12f);
        m=elige(manija(p)<lamina(p),h,m);
        return elige(mancha0(p)<vmin(manija(p),lamina(p)),gleba(p*36.f),m);
    }
};
struct Impacto:Exterior{
    float seco=0,raspa=0,sol=0;
    bool hoja=false;
    Impacto(){luz.lsom=1.6f;luz.c={1.52f,1.26f,1.f};pasos=145;}
    vf gota(V3 p)const{
        vf y=p.y-.94f*raspa;
        V3 q=v3(p.x,y,p.z+.12f+.2f*raspa);
        return elip(q,.51f,.47f,.31f-.117f*seco);
    }
    vf pala(V3 p)const{
        if(!hoja)return F(20);
        V3 q=rx(p-v3(0,-1.98f+2.67f*raspa,-.032f),.38f);
        return caja(q-v3(0,-1.28f,-.045f),.76f,1.28f,.048f,.023f);
    }
    vf d(V3 p)const{return vmin(vmin(gota(p),pala(p)),-p.z);}
    vf df(V3 p)const{return d(p)+.0025f*noise3(p*64.f);}
    Mat mat(V3 p,V3,V3)const{
        vf r=radio(p.x,p.y*1.08f);
        vf k=grano(p);
        vf halo=sst(.66f,.51f,r+.045f*k);
        V3 a=mix(esmalte(p*.34f,sol),rgb(.194f,.061f,.018f)*(.45f+k),
                 halo*(.22f+.68f*raspa));
        vf marcas=sst(.71f,.64f,vabs(p.x))*sst(-.6f,-.4f,p.y)*sst(.65f,.45f,p.y)
            *sst(.64f,.87f,noise(p.x*85.f,p.y*1.2f))*ss(.6f,.95f,raspa);
        Mat m=mate(mix(a,rgb(.09f,.117f,.117f),marcas),.33f,.048f);
        Mat g=gleba(p);g.rug+=.30f*seco;g.esp*=1.f-.55f*seco;
        m=elige(gota(p)<-p.z,g,m);
        Mat metal=mate(rgb(.23f,.31f,.37f)*(.65f+.36f*noise(p.x*100.f,p.y*2.f)),.32f,.51f);
        metal.a=mix(metal.a,rgb(.96f,.93f,.77f),sst(.076f,.02f,vabs(p.y+1.98f-2.67f*raspa)));
        return elige(pala(p)<vmin(-p.z,gota(p)),metal,m);
    }
};
struct Astillas:Exterior{
    float cae=0;
    Astillas(){luz.lsom=4;lejos=28;pasos=142;paso=.78f;}
    V3 centro(V3 p)const{return rz(ry(p-v3(.25f,.46f+.96f*cae,-.08f),-.36f+.35f*cae),-.1f-.32f*cae);}
    vf chips(V3 p,vf& id,V3& q)const{
        vf b=vround(p.z/1.39f);p.x+=.92f*vsin(b*37.f);
        vf a=vround(p.x/2.34f);
        id=h2f(hashi(toi(a),toi(b)));
        q=v3(p.x-2.34f*a,p.y-.21f*id,p.z-1.39f*b);
        q.x+=.34f*(id-.5f)*q.z;
        q.z+=.53f*(id-.5f)*q.x+.037f*vsin(9.f*q.x+id*33.f);
        q.y+=.28f*(id-.51f)*q.x+.038f*vsin(q.z*18.f);
        q.z*=.87f+.29f*id+.37f*q.x*q.x;
        q.x*=.995f+.07f*vsin(24.f*q.z+id*26.f);
        return caja(q,.981f,.175f,.405f,.055f);
    }
    vf d(V3 p)const{
        vf i;V3 q;
        vf a=chips(p,i,q);
        V3 m=centro(p);
        vf b=caja(m,1.26f,.176f,.48f,.061f);
        vf h=vmin(len(m-v3(-.34f,.29f,-.048f))-.135f,len(m-v3(-.052f,.258f,.015f))-.09f);
        return vmin(vmin(a,p.y+.145f),vmin(b,h));
    }
    vf df(V3 p)const{return d(p)+.013f*noise(p.x*6.f,p.z*43.f);}
    Mat mat(V3 p,V3,V3)const{
        V3 q,m=centro(p);vf id;
        vf a=chips(p,id,q),b=caja(m,1.26f,.176f,.48f,.061f);
        Mat s=elige(a<p.y+.145f,madera(q,id),mate(rgb(.068f,.021f,.013f)*grano(p)));
        s=elige(b<vmin(a,p.y+.145f),madera(m,F(.96f)),s);
        vf h=vmin(len(m-v3(-.34f,.29f,-.048f))-.135f,len(m-v3(-.052f,.258f,.015f))-.09f);
        return elige(h<vmin(a,b),mate(rgb(.88f,.54f,.11f)*(.57f+grano(m*5.f)),.64f,.038f,.16f),s);
    }
};
} // namespace art
static void esc_marca(Buf& b,float t,Cam& c){
    using namespace art;
    bool fin=t>50;float u=fin?t-58.58f:t;
    Puerta e;e.llega=mx(.34f,1.f,ss(-.05f,.375f,u));
    float retro=mx(fin?0.f:.40f,1.f,ss(.21f,2.53f,u)),acerca=ss(3.32f,5.14f,u);
    float d=.53f+4.18f*retro-(fin?2.55f:4.49f)*acerca;
    float h=.54f*retro*(1-acerca);
    c=mira({d*(.15f-.31f*retro),h+.06f*d,-d},{0,h,0},53,0,.009f);
    traza(b,e,c);dof(b,c);
}
static void esc_astillas(Buf& b,float t,Cam& c){
    art::Astillas e;e.cae=1-ss(5.11f,6.47f,t);
    float u=ss(5.28f,9.26f,t);
    c=mira(mx(f3{1.08f,5.9f,-4.92f},f3{-.25f,1.63f,-1.06f},u),
           mx(f3{0,.44f,0},f3{-.07f,.72f,.01f},u),60,0,.028f);
    traza(b,e,c);dof(b,c);
}
static void esc_pintura(Buf& b,float t,Cam& c){
    art::Impacto e;e.hoja=true;e.seco=ss(40.44f,41.69f,t);e.raspa=ss(42.28f,43.88f,t);
    float j=ss(40.25f,45,t);
    c=mira({1.3f-1.98f*j,.37f,-2.97f-.35f*j},{0,.29f*e.raspa,0},58,0,.018f);
    traza(b,e,c);dof(b,c);
}
static void esc_tiempo(Buf& b,float t,Cam& c){
    art::Impacto e;e.seco=1;e.sol=6.1f*(t-54.76f);
    e.luz.L={.74f*std::sin(e.sol),.46f,-.72f};
    float s=.57f+.41f*std::cos(e.sol);
    e.luz.c=mx(f3{.17f,.22f,.45f},f3{1.99f,1.45f,.82f},s);
    float u=ss(54.76f,58.76f,t);
    c=mira({-1.54f+1.96f*u,.29f,-2.12f-.96f*u},{0,0,0},55,0,.022f);
    traza(b,e,c);dof(b,c);
}
namespace art {
struct Calle:Exterior{
    bool arco=false;
    f3 bala{0,0,0};
    Calle(){lejos=36;pasos=146;luz.lsom=5.3f;luz.niebla=.024f;luz.pen=7;}
    static V3 autoLocal(V3 p){return p-v3(2,0,0);}
    static V3 rueda(V3 q){return v3(vabs(q.x)-1.31f,q.y-.357f,vabs(q.z)-.812f);}
    static vf coche(V3 q){
        V3 w=rueda(q);
        vf a=caja(q-v3(0,.652f,0),2.12f,.382f,.92f,.22f);
        V3 h=q-v3(.21f,1.11f,0);
        h.x*=1.f+.68f*h.y;h.z*=1.f+.31f*h.y;
        vf techo=caja(h,1.31f,.45f,.824f,.177f)*.76f;
        vf guardabarros=vmax(radio(w.x,w.y)-.405f,vabs(w.z)-.241f);
        return vmax(smin(a,techo,.06f),-guardabarros);
    }
    static vf llanta(V3 w){return smax(radio(w.x,w.y)-.351f,vabs(w.z)-.13f,.046f);}
    static vf casa(V3 p){
        V3 q=p-v3(2.6f,0,4.75f);
        vf fachada=caja(q-v3(0,1.66f,0),4.44f,1.73f,1.6f,.033f);
        vf tejado=caja(rz(v3(vabs(q.x)-2.31f,q.y-4.12f,q.z),.32f),2.57f,.145f,1.96f,.041f);
        vf fronton=vmax(vabs(q.x)-4.44f,vmax(q.y-4.88f+vabs(q.x)*.333f,vabs(q.z)-1.59f));
        return vmin(tejado,vmin(fachada,fronton));
    }
    static vf arbusto(V3 p){
        V3 arb=p-v3(-2.02f,.31f,1.27f);
        return vmin(elip(arb,1.01f,.85f,.85f),elip(arb-v3(-1.25f,.16f,.23f),.83f,1.31f,1.f));
    }
    static vf espejo(V3 q){
        V3 r=v3(q.x+.735f,q.y-1.126f,vabs(q.z)-.962f);
        return smin(elip(r,.145f,.073f,.106f),cap(r,{0,0,0},{.052f,-.078f,-.151f},.03f),.018f);
    }
    vf d(V3 p)const{
        V3 q=autoLocal(p);
        vf veh=vmin(coche(q),llanta(rueda(q)));
        vf d=vmin(p.y,vmin(veh,casa(p)));
        d=vmin(d,vmin(arbusto(p),espejo(q)));
        return arco?vmin(d,len(p-v(bala))-.118f):d;
    }
    vf df(V3 p)const{return d(p);}
    Mat mat(V3 p,V3,V3)const{
        V3 q=autoLocal(p),w=rueda(q);
        vf dr=llanta(w),dc=coche(q),dh=casa(p);
        vf a=radio(w.x,w.y);
        vf radial=sst(.62f,.81f,vcos(7.f*vatan2(w.y,w.x)));
        V3 cubo=mix(rgb(.012f,.021f,.028f),rgb(.39f,.45f,.46f),
                  sat(radial+sst(.189f,.22f,a)+sst(.086f,.065f,a)));
        Mat goma=elige((a<.243f)&(vabs(w.z)>.119f),mate(cubo,.31f,.28f),mate(rgb(.014f,.017f,.025f),.78f));
        vf lineas=sst(.012f,.004f,vabs(q.x-.17f))*sst(.24f,.48f,q.y);
        vf ventanas=sst(1.014f,1.029f,q.y)*sst(1.498f,1.453f,q.y)*sst(.059f,.089f,vabs(q.x-.17f));
        V3 pintura=mix(rgb(.85f,.93f,.98f),rgb(.061f,.086f,.099f),lineas);
        vf manilla=sst(.032f,.021f,vabs(q.y-.894f))*sst(.119f,.09f,vabs(vabs(q.x-.486f)-.555f));
        pintura=mix(pintura,rgb(.078f,.11f,.13f),manilla);
        pintura=mix(pintura,rgb(.61f,.014f,.006f),sst(1.71f,1.81f,q.x)*sst(.79f,.85f,q.y));
        vf faro=sst(-1.67f,-1.92f,q.x)*sst(.11f,.08f,vabs(q.y-.758f))*sst(.41f,.67f,vabs(q.z));
        pintura=mix(pintura,rgb(.158f,.203f,.19f),sst(.045f,.021f,vabs(q.y-.44f)));
        pintura=mix(pintura,rgb(.79f,.43f,.111f),faro);
        Mat car=elige(ventanas>.52f,mate(rgb(.016f,.057f,.081f),.18f,.29f),mate(pintura,.27f,.093f));
        car=elige(dr<dc,goma,car);
        vf tx=vabs(fract((p.x+.44f)*.47f)-.5f),ty=vabs(p.y-2.24f);
        vf cristal=sst(.31f,.296f,tx)*sst(.71f,.68f,ty);
        vf marco=sst(.025f,.01f,tx)+sst(.059f,.029f,ty);
        V3 fachada=rgb(.91f,.696f,.377f)*(.88f+.11f*sst(.04f,.16f,fract(p.y*5.f)));
        fachada=mix(fachada,mix(rgb(.044f,.119f,.17f),rgb(.88f,.78f,.58f),sat(marco)),cristal);
        fachada=mix(fachada,rgb(.25f,.053f,.027f),sst(3.22f,3.31f,p.y)*sst(3.24f,3.14f,p.z));
        Mat suelo=mate(mix(rgb(.24f,.227f,.21f),rgb(.098f,.16f,.038f),sst(-.84f,-.86f,p.x))*(.55f+grano(p*2.f)));
        Mat medio=elige(dh<p.y,mate(fachada),suelo);
        Mat m=elige(vmin(dr,dc)<vmin(dh,p.y),car,medio);
        vf limite=vmin(vmin(dr,dc),vmin(dh,p.y));
        m=elige(arbusto(p)<limite,mate(rgb(.111f,.246f,.043f)*grano(p*3.f)),m);
        m=elige(espejo(q)<limite,mate(rgb(.033f,.055f,.064f),.25f,.13f),m);
        if(arco){
            Mat g=gleba((p-v(bala))*5.f);
            g.ce=rgb(.41f,.137f,.008f);g.emi=F(.15f);
            m=elige(len(p-v(bala))-.118f<vmin(limite,vmin(arbusto(p),espejo(q))),g,m);
        }
        return m;
    }
    V3 fondo(V3 r)const{
        return mix(rgb(.86f,.78f,.52f),rgb(.05f,.28f,.455f),sst(-.16f,.58f,r.y))+
            rgb(2.4f,1.85f,.91f)*vpow(sat(dot(r,norm(v3(-.6f,.57f,1)))),25.f);
    }
};
static f3 trayecto(float u){
    return {-4.3f+6.f*u,.11f+.63f*u+8.23f*u*(1-u),-2.16f+1.12f*u};
}
// Tres columnas por nueve filas. Cada celda representa un tipo, no una réplica experimental.
struct Campo:Exterior{
    float avance=0;
    Campo(){luz.lsom=3.7f;pasos=178;eps=.0019f;paso=.83f;lejos=38;}
    static V3 celda(V3 p,vf& id){
        vf i=clamp(vround(p.x/1.68f),-1,1),j=clamp(vround(p.z/1.10f),-4,4);
        id=i+1.f+(j+4.f)*3.f;
        return v3(p.x-i*1.68f,p.y,p.z-j*1.1f);
    }
    static vf panel(V3 q){return caja(q-v3(0,.57f,.368f),.648f,.324f,.036f,.021f);}
    static vf cama(V3 q){return caja(q-v3(0,.125f,0),.754f,.156f,.482f,.038f);}
    vf d(V3 p)const{
        vf id;V3 q=celda(p,id);
        return vmin(p.y,vmin(cama(q),panel(q)));
    }
    vf df(V3 p)const{
        vf id;V3 q=celda(p,id);
        return vmin(p.y,vmin(cama(q)+.022f*noise(q.x*16.f,q.z*13.f),panel(q)));
    }
    Mat mat(V3 p,V3,V3)const{
        vf id;V3 q=celda(p,id);
        vf chips=noise(vfloor(q.x*8.f),vfloor(q.z*13.f)+id);
        Mat w=madera(ry(q,.46f),fract(id*.139f)+chips*.3f);
        w.a=w.a*(.65f+chips*.76f);
        vf marco=sst(.672f,.687f,vabs(q.x))+sst(.385f,.41f,vabs(q.z))+sst(.24f,.2f,p.y);
        w.a=mix(w.a,rgb(.13f,.092f,.052f),sat(marco));
        vf muestra=sst(.092f,.068f,radio(q.x,q.z+.04f))*sst(.002f,.07f,F(avance)-id*.009f);
        w.a=mix(w.a,rgb(.86f,.64f,.29f),muestra);
        vf x=q.x*6.5f,y=q.y*6.5f;
        vf k=noise(vfloor(x)+id*18.f,vfloor(y));
        vf j=noise(vfloor(y)+12.f,vfloor(x)-id*6.f);
        vf puntos=sst(.179f,.092f,radio(fract(x)-.18f-.64f*k,fract(y)-.79f+.58f*j));
        puntos*=sst(.17f,.27f,j+.13f*vsin(id*3.f));
        vf tinta=sst(.02f,.08f,F(avance)-.34f-.53f*k)*puntos;
        Mat a=mate(mix(rgb(.73f,.82f,.76f),rgb(.026f,.008f,.004f),tinta));
        Mat s=elige(panel(q)<cama(q),a,w);
        return elige(p.y<vmin(panel(q),cama(q)),mate(rgb(.052f,.139f,.057f)*grano(p)),s);
    }
};
} // namespace art

static void esc_luz(Buf& b,float t,Cam& c){
    using namespace art;
    Calle e;
    float k=ss(29,33.5f,t),v=ss(32.9f,35.95f,t);
    e.luz.L={-.91f,1,-.64f};e.luz.c=mx(f3{.65f,.74f,.89f},f3{2.18f,1.91f,1.38f},ss(30.9f,32.56f,t));
    c=mira({-3.6f+4.8f*k,.27f+1.17f*k+v,-6.32f-1.93f*v},{1.55f+.38f*k,1.05f+1.08f*v,0},57,0,.01f);
    traza(b,e,c);dof(b,c);
}
static void esc_vuelo(Buf& b,float t,Cam& c){
    using namespace art;
    Calle e;e.arco=true;
    float u=lin(35.93f,40.25f,t);
    e.bala=trayecto(u);
    float k=ss(35.85f,37.24f,t),z=ss(39.28f,40.34f,t);
    f3 a=mx(e.bala,f3{-1.22f,1.47f,-1.5f},k*(1-z));
    c=mira(a+f3{-.46f,.91f,-3.57f-7.01f*k*(1-z)},a,64);
    traza(b,e,c);
    std::vector<f3> pista;
    for(int i=0;i<=64;i++)pista.push_back(trayecto(u*i/64.f));
    linea3(b,c,pista,.009f,.027f,{1.f,.43f,.061f},.84f);
}
static void esc_campo(Buf& b,float t,Cam& c){
    art::Campo e;
    e.avance=.336f*ss(47.91f,50.29f,t)+.664f*ss(50.4f,54.6f,t);
    float a=ss(45.15f,48.88f,t),v=ss(51.51f,54.97f,t);
    f3 pos=mx(f3{-2.3f,2.36f,-6.42f},f3{0,9.36f,-6.76f},a);
    f3 miraA=mx(f3{-.25f,.35f,-3.51f},f3{0,.32f,-.69f},a);
    c=mira(mx(pos,f3{.78f,1.74f,-6.42f},v),mx(miraA,f3{0,.48f,-4.19f},v),57,0,.012f*(1-a+v));
    traza(b,e,c);dof(b,c);
}
