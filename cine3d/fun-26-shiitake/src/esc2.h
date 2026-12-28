#pragma once
#include "esc1.h"
// ================= PIEL CON RAYAS (ref. fotos PMC12984211, PMC12055308, PMC8222744): líneas de ronchitas rojas, juntas y paralelas, un poco curvas
struct Raya{float x0,y0,x1,y1,cur,t0,w;};
struct Rayas{std::vector<Raya> r;
  // k = avance 0..1 de cada raya; regresa enrojecimiento y relieve
  vf en(vf x,vf y,float k,float esc,vf&rel)const{vf m=F(0),re=F(0);vf wob=(noise(x*(9/esc),y*(9/esc))-.5f)*(.055f*esc);vf xr=x*.79f+y*.61f,yr=y*.79f-x*.61f,xs=x*.38f-y*.92f,ys=y*.38f+x*.92f;vf gr=noise(xr*(115/esc)+3.f,yr*(115/esc))*.42f+noise(xs*(190/esc),ys*(190/esc)+9.f)*.33f+noise(xr*(330/esc)+1.f,ys*(330/esc))*.25f,mo=noise(x*(38/esc)+7.f,y*(38/esc));
    for(auto&a:r){float q=lin(a.t0,a.t0+.14f,k);if(q<=0)continue;float dx=a.x1-a.x0,dy=a.y1-a.y0,L=std::sqrt(dx*dx+dy*dy);dx/=L;dy/=L;vf u=(x-a.x0)*dx+(y-a.y0)*dy,v=(y-a.y0)*dx-(x-a.x0)*dy;vf s=u*(1/L);v=v-a.cur*L*4.f*s*(1.f-s)+wob;vf fu=vmax(vmax(-u,u-L*q),0.f);vf ex=sst(0.f,.12f,s)*sst(1.0f,.80f,s*(1/std::max(.05f,q)))*.45f+.55f;float w=a.w*esc;vf d2=(v*v+fu*fu)*(1/(w*w));vf g=vexp(-d2)*ex;ex=ex*(.55f+.65f*mo);vf hal=vexp(-d2*.13f)*.20f*ex;vf g2=vexp(-d2*.45f);vf pa=g*(.42f+.35f*sst(.28f,.66f,gr))+g2*ex*.50f*sst(.48f,.74f,gr);m=1.f-(1.f-m)*(1.f-vmin(pa+hal,1.f)*F(sat1(q*3)));re=re+((g*.45f+g2*ex*.60f*sst(.36f,.76f,gr))*F(sat1(q*3)));}
    rel=vmin(re,1.2f);return m;}
  static float sat1(float a){return std::min(1.f,std::max(0.f,a));}
};
static Rayas espalda(){Rayas R;auto A=[&](float x0,float y0,float x1,float y1,float c,float t,float w=.0095f){R.r.push_back({x0,y0,x1,y1,c,t,w});};
  // torso (metros, persona de espaldas)
  A(-.145f,1.375f,-.020f,1.245f,.05f,.00f,.0115f);A(.030f,1.400f,.150f,1.290f,-.06f,.12f,.0115f);A(-.120f,1.410f,.010f,1.290f,.05f,.24f,.0085f);A(.155f,1.235f,.030f,1.335f,.08f,.34f);A(-.150f,1.205f,-.030f,1.165f,-.10f,.42f,.0100f);
  A(.020f,1.225f,.135f,1.120f,.07f,.50f,.0110f);A(-.125f,1.160f,-.015f,1.095f,-.08f,.56f,.0085f);A(.045f,1.250f,.150f,1.165f,.07f,.60f,.0075f);A(-.140f,1.315f,-.045f,1.215f,.05f,.64f,.0070f);A(-.10f,1.085f,.020f,1.060f,-.12f,.68f,.0080f);A(.125f,1.085f,.045f,1.040f,.10f,.72f,.0075f);A(.075f,1.415f,.165f,1.335f,-.05f,.75f,.0070f);
  // brazos y piernas
  A(-.245f,1.330f,-.215f,1.215f,.06f,.80f,.0085f);A(.232f,1.330f,.255f,1.200f,-.06f,.80f,.0085f);A(-.275f,1.060f,-.262f,.950f,.05f,.83f,.0075f);A(-.250f,1.200f,-.225f,1.150f,.05f,.84f,.007f);
  A(-.135f,.415f,-.085f,.280f,.07f,.86f,.0090f);A(.080f,.440f,.135f,.300f,-.07f,.86f,.0090f);A(-.120f,.330f,-.090f,.230f,.05f,.90f,.0075f);A(.095f,.330f,.130f,.215f,.06f,.90f,.0075f);A(.070f,.560f,.125f,.500f,.05f,.92f,.0075f);A(-.125f,.565f,-.070f,.515f,-.05f,.92f,.0075f);return R;}
static const Rayas RE=espalda();
static inline V3 pielc(V3 p,float esc,float tono){vf n=fbm(p.x*(7/esc)+p.z*(4/esc),p.y*(7/esc),4),f=noise3(p*(95/esc)),l=noise(p.x*(26/esc)+5.f,p.y*(26/esc)+p.z*(14/esc));V3 a=mx1(rgb(.300f,.150f,.092f),rgb(.140f,.066f,.040f),tono),b=mx1(rgb(.400f,.222f,.142f),rgb(.205f,.103f,.064f),tono);V3 c=mix(a,b,n);c=c*(.93f+.12f*f);return mixc(c,c*v3(1.12f,.88f,.85f),sst(.55f,.8f,l)*.6f);}
// ================= 2. PERSONA de espaldas. 1 unidad = 1 metro
struct Cuerpo{float rasca=0,tono=0; // rasca: el brazo derecho se dobla y se rasca la espalda
  static vf hueso(V3 q,f3 a,f3 b,float r0,float r1){return cono(q,a,b,r0,r1);}
  // partes: 0 piel, 1 pantalón corto, 2 pelo
  vf d(V3 p,vf&id,float t,bool det)const{
    V3 s=v3(vabs(p.x),p.y,p.z);
    vf d=elip(s-v3(0,1.265f,.005f),.158f,.215f,.108f);d=smin(d,elip(s-v3(0,1.07f,.0f),.128f,.16f,.092f),.09f);d=smin(d,elip(s-v3(0,.94f,.005f),.158f,.125f,.112f),.08f);
    d=smin(d,elip(s-v3(.072f,1.33f,-.035f),.085f,.115f,.062f),.05f); // omóplatos
    d=smin(d,cap(s,{0,1.425f,.0f},{.150f,1.405f,.0f},.052f),.07f);d=smin(d,cono(s,{.085f,1.425f,-.005f},{.018f,1.530f,.005f},.050f,.046f),.05f); // hombros y trapecio
    vf cu=cap(s,{0,1.46f,.005f},{0,1.60f,.022f},.060f);d=smin(d,cu,.045f);
    {vf r=vmax(vabs(s.y-1.18f)-.10f,0.f)*.35f;vf ca=vsqrt(p.x*p.x*1.0f+r*r*.5f);vf z=sst(.02f,-.05f,p.z);d=d+z*.0135f*vexp(-ca*ca*(1/(.024f*.024f)));d=d+z*.004f*vexp(-(s.x-.05f)*(s.x-.05f)*900.f)*sst(.12f,.02f,vabs(s.y-1.12f));}
    // piernas
    vf g=elip(s-v3(.078f,.915f,-.045f),.088f,.098f,.082f);vf pi=cono(s,{.088f,.90f,.0f},{.098f,.50f,.002f},.092f,.056f);pi=smin(pi,elip(s-v3(.100f,.365f,-.022f),.053f,.125f,.055f),.05f);pi=smin(pi,cono(s,{.098f,.50f,.0f},{.104f,.085f,.0f},.050f,.034f),.045f);pi=smin(pi,cap(s,{.106f,.035f,-.030f},{.125f,.030f,.150f},.034f),.04f);
    vf ba=smin(d,smin(g,pi,.04f),.05f);
    // brazos: el izquierdo cuelga; el derecho puede doblarse
    auto brazo=[&](V3 q,f3 h,f3 c,f3 m,f3 mano,float cu2){vf b=cono(q,h,c,.054f,.040f);b=smin(b,elip(q-v(h),.060f,.070f,.060f),.03f);b=smin(b,elip(q-v(mx(h,c,.45f)),.047f,.105f,.050f),.03f);f3 mc=mx(c,m,.28f);b=smin(b,cono(q,c,mc,.040f,.043f),.02f);b=smin(b,cono(q,mc,m,.042f,.0265f),.02f);
      f3 dm=nrm(mano-m),la=nrm(cruz(dm,f3{0,0,1}));f3 pal=m+dm*.055f;b=smin(b,cono(q,m+dm*.02f,pal,.028f,.036f),.02f);if(det)for(int i=0;i<4;i++){float ab=cu2>.9f?(i-1.5f)*.20f:(i-1.5f)*.05f;f3 df=nrm(dm+la*ab);f3 a=pal+la*((i-1.5f)*.0190f)+dm*.028f;float L=.042f-.004f*std::fabs(i-1.3f);f3 b1=a+df*L+f3{0,0,cu2>.9f?-.004f:.008f},c1=b1+df*(L*(cu2>.9f?.45f:.75f))+f3{0,0,cu2>.9f?.034f:.015f};b=smin(b,vmin(cono(q,a,b1,.0098f,.0088f),cono(q,b1,c1,.0088f,.0072f)),.007f);}
      f3 pu=m+dm*.035f-la*.030f;b=smin(b,cono(q,pu,pu+dm*.045f-la*.022f,.012f,.009f),.012f);return b;};
    vf bi=brazo(p,{-.192f,1.385f,0},{-.250f,1.115f,-.012f},{-.272f,.875f,.045f},{-.280f,.70f,.065f},.7f);
    f3 h={.192f,1.385f,0};float k=rasca;f3 os={.012f*std::sin(t*17.f)*k,.016f*std::sin(t*17.f+.6f)*k,0};f3 c=mx(f3{.250f,1.115f,-.012f},f3{.345f,1.150f,-.085f},k)+os*.4f,ar=f3{.10f,0,-.13f}*std::sin(PI*k),m=mx(f3{.272f,.875f,.045f},f3{.190f,1.045f,-.180f},k)+os+ar,ma=mx(f3{.280f,.70f,.065f},f3{.02f,1.115f,-.172f},k)+os+ar*1.2f;
    if(k>0&&k<1){f3 e=h+nrm(c-h)*.277f;c=e;m=c+nrm(m-c)*.250f;}vf bd=brazo(p,h,c,m,ma,k>.5f?1.f:.7f);
    vf br=vmin(bi,bd);vf piel=smin(ba,br,.030f);id=F(0);
    // pantalón corto de tela
    vf so=smin(smin(d,g,.05f),pi-.012f,.04f)-.010f;vf an=vatan2(p.z,p.x);so=so-.003f*vsin(an*9.f+p.y*22.f)*sst(1.0f,.7f,p.y);vf te=smax(so,vmax(p.y-1.005f,.615f-p.y),.008f)*.9f;id=te<piel?F(1):id;vf r=vmin(piel,te);
    // cabeza y pelo
    vf ca=elip(p-v3(0,1.662f,.030f),.073f,.108f,.092f);ca=smin(ca,elip(p-v3(0,1.597f,.052f),.058f,.055f,.060f),.03f);ca=smin(ca,elip(s-v3(.078f,1.645f,.026f),.010f,.030f,.018f),.010f);vf pe=elip(p-v3(0,1.678f,.024f),.0805f,.108f,.098f);if(det)pe=pe-noise3(p*v3(150.f,46.f,150.f))*.0035f;pe=smax(pe,smax(1.585f+vabs(p.x)*.55f-p.y,(p.z-.05f)-(p.y-1.69f)*.9f,.02f),.030f);id=pe<vmin(r,ca)?F(2):id;id=(ca<r)&(ca<pe)?F(0):id;r=smin(r,ca,.020f);return vmin(r,pe)*.80f;}
};
struct Persona:Base{ Cuerpo K; float ray=0,rub=1; bool fila=false; int NX=3,NZ=3; bool censo=false; float noche=0; float sx=.74f,sz=.95f,pinta=1; float alt[128];
  Persona(){luz.L={-.80f,.62f,-.42f};luz.c={2.75f,2.45f,2.10f};luz.cielo={.16f,.20f,.26f};luz.suelo={.075f,.060f,.055f};luz.cL={.75f,.35f,.6f};luz.contra={.75f,.72f,.70f};luz.lsom=.9f;luz.pen=8;luz.grosor=.030f;cerca=.15f;lejos=16;eps=.0008f;paso=.88f;pasos=130;}
  // grupo en cuadrícula: k = número de persona; sin censo solo la del frente tiene rayas; con censo, 59 de 125
  V3 cel(V3 p,vf&k)const{k=F(0);if(!fila)return p;float x00=(NX-1)*.5f;vf iz=clamp(vround(p.z/sz),0.f,NZ-1.f);vf x0=x00+(censo?F(0):(iz-2.f*vfloor(iz*.5f))*.5f);vf ix=clamp(vround(p.x/sx+x0),0.f,NX-1.f);k=iz*(float)NX+ix;vi h=hashi(toi(k)*7+3,CERO+11);vf a=h2f(h),b=h2f(h*5+7),c=h2f(h*11+3);vf e=1.f/(.93f+.11f*c);vf m=censo?F(1):(iz+vabs(ix-x0)>.5f?F(1):F(0));V3 q=v3(p.x-(ix-x0)*sx-(a-.5f)*.10f*m,p.y,p.z-iz*sz-(b-.5f)*.16f*m);e=m>.5f?e:F(1);return q*e;}
  vf mala(vf k)const{if(!censo)return vabs(k-(NX-1)*.5f)<.5f?F(1):F(0);vf v0=recoge(alt,toi(clamp(k,0.f,127.f)));return v0*(k<124.5f?F(1):F(0));}
  void sortea(){int id[125];for(int i=0;i<125;i++)id[i]=i;for(int i=124;i>0;i--){int j=(int)(azar(i,26)*(i+1));std::swap(id[i],id[j]);}for(int i=0;i<128;i++)alt[i]=0;for(int i=0;i<59;i++)alt[id[i]]=1;}
  vf dd(V3 p,vf&id,bool det)const{vf k;V3 q=cel(p,k);vf bo=vmax(vsqrt(q.x*q.x*.9f+q.z*q.z)-.40f,q.y-1.86f);vf r;if(censo)bo=k<124.5f?bo:F(1.5f);if(!any(bo<.10f)){id=F(0);r=vmax(bo,.10f);}else{r=K.d(q,id,T,det);r=bo<.10f?r:bo;r=(censo&&true)?(k<124.5f?r:F(1.5f)):r;}if(fila){vf bx=vmin(sx*.5f-vabs(q.x),sz*.5f-vabs(q.z));r=vmin(r,vmax(vmax(bx,0.f)+.10f,q.y-1.88f));}vf s=p.y;id=s<r?F(3):id;return vmin(r,s);}
  vf d(V3 p)const{vf i;return dd(p,i,!censo);}
  vf ds(V3 p)const{if(!fila)return d(p);vf k;V3 q=cel(p,k);vf i;vf r=K.d(q,i,T,false);if(censo)r=k<124.5f?r:F(1);vf bx=vmin(sx*.5f-vabs(q.x),sz*.5f-vabs(q.z));return vmin(vmin(r,vmax(bx,0.f)+.30f),p.y+.02f);}
  vf mask(V3 q,vf k,vf&rel)const{rel=F(0);if(ray<=0)return F(0);vf m=RE.en(q.x,q.y,ray,1.f,rel);vf z=sst(.03f,-.01f,q.z);z=vmax(z,vabs(q.x)>.2f?sst(.06f,.02f,q.z):F(0))*(K.rasca>.02f?sel((q.x>.0f)&((q.z<-.128f)|(q.x>.262f)|((q.x>.19f)&(q.y<1.2f))),v3(0,0,0),v3(1,1,1)).x:F(1));vf s=z*(fila?mala(k)*rub:F(rub));rel=rel*s;return m*s;}
  vf df(V3 p)const{vf i,k;vf x=dd(p,i,true);V3 q=cel(p,k);vf rel;mask(q,k,rel);vf po=noise3(q*260.f)*.00035f+noise3(q*80.f)*.00022f;vf te=(vsin(q.x*900.f)*vsin(q.y*900.f))*(.0004f*(fila?1-ss(5.3f,6.0f,T):1));return x-sel(i<.5f,v3(rel*.0013f+po,F(0),F(0)),sel(i<1.5f,v3(te,F(0),F(0)),v3(0,0,0))).x;}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id,k;dd(p,id,true);V3 q=cel(p,k);vf rel;vf m=mask(q,k,rel);float to=K.tono;V3 c=pielc(q,1.f,to);if(fila){vf h=h2f(hashi(toi(k)*3+1,CERO+77));V3 c2=pielc(q,1.f,.95f),c1=pielc(q,1.f,.35f);vi ma=censo?F(0)>F(1):mala(k)>.5f;c=sel(ma,c,mix(c1,c2,h));}
    if(censo)c=mixc(c,rgb(.62f,.045f,.030f),mala(k)*F(.62f*rub));
    c=mixc(c,rgb(.43f,.070f,.052f),m*.88f);Mat P=mate(c,.46f,.035f,.42f);P.rug=.44f-.08f*rel;V3 tl=mix(rgb(.045f,.070f,.095f),rgb(.075f,.11f,.145f),noise3(q*55.f));if(fila){vf h=h2f(hashi(toi(k)+40,CERO+5)),h2=h2f(hashi(toi(k)+9,CERO+55));tl=tl*mix(v3(1,1,1),v3(1.9f,.80f,.50f),sst(.45f,.55f,censo?h:h*(1.f-mala(k))))*(censo?.6f+.8f*h2:mix(.6f+.8f*h2,F(1),mala(k)));}Mat Te=mate(tl,.85f,.03f,.05f),Pe=mate(rgb(.020f,.013f,.010f)*(.5f+1.3f*noise3(q*v3(170.f,50.f,170.f))),.60f,.05f);Mat S=mate(rgb(.105f,.095f,.090f)*(.8f+.35f*fbm(p.x*3.f,p.z*3.f,3)),.55f,.04f);if(censo&&pinta>0){vf rr=vsqrt(q.x*q.x+q.z*q.z);(void)rr;S.emi=F(0)*rr*vmin(sat(F(pinta*1.6f)-k*(1/125.f)*.6f),1.f);S.ce=rgb(1.6f,.13f,.07f);}return elige(id<.5f,P,elige(id<1.5f,Te,elige(id<2.5f,Pe,S)));}
  V3 fondo(V3 r)const{vf n=fbm(r.x*2.f+3.f,r.y*2.f,3);vf c=vexp(-(r.x*r.x*1.6f+(r.y+.05f)*(r.y+.05f)*1.1f));return mix(rgb(.012f,.018f,.026f),rgb(.085f,.115f,.145f),c*.75f+n*.18f)*mix(v3(1,1,1),v3(.12f,.17f,.34f),F(noche));}
};
