#pragma once
#include "com.h"
// ================= OJO DERECHO EN CORTE. 1 unidad = 4 mm. Eje óptico = +y (la persona mira hacia arriba); -x = arriba de la cabeza; +z = nariz (hacia adentro de la pantalla)
// Esclera 24 mm · córnea r 7.8 mm, 11.3 mm de diámetro · largo axial 23.7 mm · cristalino 9.5 × 4.3 mm · punto nodal a 17 mm de la retina · disco óptico 4.7 mm del lado de la nariz (Gray 869; PMC9905050; NBK11533)
static const float RET=2.62f,NOD=1.60f;
static V3 retina(V3 q,vf&bri){ // color del fondo del ojo derecho; q en la superficie. u = arriba/abajo, w = hacia la nariz, medidos desde la fóvea (sobre el arco)
  vf r=vmax(len(q),.1f);vf w=q.z/r*2.62f+.23f,u=-q.x/r*2.62f;vf hon=sst(-.2f,-1.9f,q.y);V3 c=mix(rgb(.60f,.17f,.060f),rgb(.80f,.27f,.095f),gran(q*1.2f)*.8f+.1f);
  vf ma=vexp(-(u*u+w*w)*5.0f);c=mixc(c,rgb(.36f,.075f,.030f),ma*.75f*hon);
  float dw=1.17f;vf y=w-dw;vf ru=vsqrt(u*u+y*y);
  auto rama=[&](vf d,float g){return sst(g,g*.35f,vabs(d));};vf wa=noise(u*3.f+4.f,w*3.f)*.16f-.08f;vf au=vabs(u);vf k=sst(-.1f,.3f,ru);
  vf v1=rama((y+.78f*au*au*(1.f-.12f*au)+wa-.02f)/(1.f+1.4f*au),.034f)*sst(2.7f,1.6f,au);vf v2=rama((y+.50f*au*au+.03f+wa*1.3f)/(1.f+1.0f*au),.022f)*sst(2.7f,1.5f,au);
  vf v3_=rama((y-.55f*au*au+wa)/(1.f+1.1f*au),.026f)*sst(2.6f,1.4f,au);vf v4=rama((au-.30f*y+wa*.8f-.02f)/1.1f,.017f)*sst(.0f,.25f,y);
  vf q1=vabs(noise(u*2.3f+wa*6.f+11.f,w*2.3f)-.5f),q2=vabs(noise(u*4.6f+3.f+wa*5.f,w*4.6f+7.f)-.5f);vf fi=(sst(.022f,.006f,q1)*.55f+sst(.022f,.006f,q2)*.32f)*(1.f-ma*1.4f);fi=vmax(fi,0.f);
  c=mixc(c,rgb(.33f,.030f,.022f),(vmax(v1,v3_)*.92f)*k*hon);c=mixc(c,rgb(.55f,.060f,.030f),vmax(v2,v4)*.8f*k*hon);c=mixc(c,rgb(.42f,.050f,.028f),fi*sst(1.3f,.6f,q.y));
  vf di=sst(.235f,.205f,ru);c=mixc(c,rgb(.95f,.66f,.36f),di);c=mixc(c,rgb(1.05f,.90f,.66f),sst(.11f,.06f,ru));c=mixc(c,rgb(.45f,.05f,.03f),di*sst(.035f,.012f,vabs(y+.25f*au))*.7f);
  bri=di;return c;}
struct Globo:Base{ float zc=-.28f,gir=0,gf=0,pup=.42f,alt=1.f,gelv=1,sube=0,es=1.f,lz=0; bool ventana=false,lente=true,tejido=true,adentro=false; int nm=14; float gm=1;
  Globo(){cerca=.2f;lejos=30;eps=.0035f;pasos=150;paso=.85f;psom=30;luz.L={-.32f,.80f,-.62f};luz.c={2.3f,2.2f,2.05f};luz.cielo={.55f,.66f,.85f};luz.suelo={.30f,.17f,.12f};luz.lsom=5;luz.grosor=.18f;luz.cL={.3f,.9f,.4f};luz.contra={.7f,.9f,1.2f};hayVidrio=true;}
  V3 E(V3 p)const{return rz(p,gir);} V3 Fl(V3 p)const{return rz(p,gf);}
  // manchita i: flota a 1–3 mm de la retina, sobre la línea que va del punto nodal al sitio donde cae su sombra
  f3 lugar(int i)const{const Mosca&m=MO[i];if(ventana){float R=std::sqrt(m.c.x*m.c.x+m.c.y*m.c.y),e=std::max(1.75f,.46f/R);return f3{m.c.x*e,-1.30f+.11f*(i%5),-m.c.y*e};}f3 s{m.c.y*2.6f,-2.3f,m.c.x*1.2f+.62f}; /* imagen invertida: lo que se ve arriba cae abajo; lo que se ve a la derecha, del lado de la nariz */f3 u=nrm(s-f3{0,NOD,0});float L=2.55f+NOD-.22f-(i<5?.28f+.12f*i:.35f+.09f*(i-5))-(alt-1)*1.2f;f3 r=f3{0,NOD,0}+u*L;return r;}
  vf flot(V3 p)const{V3 q=Fl(p);vf b=len(q-v3(0.f,-1.3f,.35f))-1.75f;if(!any(b<.3f))return b+.05f;vf d=F(9e3f);for(int i=0;i<nm;i++){f3 c=lugar(i);c.y+=.03f*std::sin(T*.9f+i*2);c.x+=.03f*std::sin(T*.7f+i*1.3f);V3 w=q-v(c);d=vmin(d,tubos(ventana?v3(w.x,-w.z,w.y):v3(w.z,w.x,w.y),i,i<5?1.45f:1.8f,gm));}return d;}
  vf casc(V3 q,vf&id)const{vf r=len(q),ro=rho2(q.x,q.z);id=F(0);vf d=vmax(r-3.f,2.60f-r);d=smax(d,-vmax(ro-1.42f,2.2f-q.y),.05f);
    vf ir=vmax(vmax(vabs(q.y-2.33f+.05f*(ro-pup))-.05f,ro-1.66f),r-2.95f);ir=smax(ir,pup-ro,.05f);cual(d,id,ir,1);
    vf an=vatan2(q.z,q.x);vf pl=vcos(an*70.f)*sst(1.2f,1.7f,ro);V3 w=v3(ro,q.y,F(0));vf ci=cono(w,{1.80f,2.10f,0},{2.32f,1.38f,0},.24f,.04f)-pl*.035f;ci=vmax(ci,r-2.95f);cual(d,id,ci*.7f,2);
    if(lente){vf a=len(q-v3(0,-.16f,0))-2.5f,b=len(q-v3(0,2.77f,0))-1.5f;vf l=smax(a,b,.16f);cual(d,id,l,3);
      if(any(vabs(ro-1.4f)<.5f)){vf aa=an*(60/6.2831853f);aa=(aa-vround(aa))*(6.2831853f/60)*ro;vf zo=vmin(cap(v3(ro,q.y,aa),{1.14f,2.10f,0},{1.72f,2.05f,0},.008f),cap(v3(ro,q.y,aa),{1.14f,1.88f,0},{1.74f,1.95f,0},.008f));cual(d,id,zo*.9f,4);}}
    return d;}
  vf carne(V3 p,V3 q)const{vf r=len(p);vf fu=smin(p.y-1.55f,r-3.52f,.7f);vf ti=vmax(fu,3.02f-r);return smax(ti,vmin(1.55f-vabs(p.x),p.y-.4f),.22f);}
  vf d2(V3 p,vf&id)const{V3 q=E(p);vf d=casc(q,id);if(tejido)cual(d,id,carne(p,q)*.9f,5);d=vmax(d,zc-p.z);cual(d,id,flot(p),6);return d;}
  vf d(V3 p)const{vf id;return d2(p,id);} vf df(V3 p)const{vf id;vf x=d2(p,id);vf g=gran(p*2.5f);return x-(id==5.f?g*.035f:id==1.f?g*.02f:F(0));}
  vf ds(V3 p)const{return adentro?flot(p):vmin(flot(p),F(9));}
  vf vidrio(V3 p)const{if(gelv<=0)return F(1e3f);V3 q=E(p);vf r=len(q),ro=rho2(q.x,q.z);vf ge=smax(r-2.59f,-(vmax(len(q-v3(0,-.16f,0))-2.5f,len(q-v3(0,2.77f,0))-1.5f)-.02f),.05f);ge=vmax(ge,q.y-2.0f+.0f*ro);vf co=vmax(len(q-v3(0,1.30f,0))-1.95f,2.40f-q.y);vf dd=vmin(ge,co);return vmax(dd,zc+.015f-p.z);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{V3 q=E(p);vi co=q.y>2.2f;vf he=vabs(len(q-v3(0,1.30f,0))-1.88f);vf cara=sst(-.8f,-.95f,n.z);V3 g=c*v3(vexp(gr*-.045f),vexp(gr*-.020f),vexp(gr*-.012f))+rgb(.030f,.055f,.070f)*(1.f-vexp(gr*-.35f));vf br=noise(p.x*1.1f+T*.10f,p.y*1.1f)*.5f+noise(p.x*3.f,p.y*3.f+T*.13f)*.2f;g=g+rgb(.20f,.30f,.36f)*(cara*(.05f+.10f*sst(.45f,.75f,br)));vf bo=vabs(len(q)-2.57f);g=g+rgb(.8f,.95f,1.05f)*(sst(.05f,.0f,bo)*cara*.35f);
    V3 k=c*v3(.93f,.97f,1.f)+rgb(.05f,.08f,.10f)*F(.5f);k=mixc(k,rgb(.62f,.78f,.90f),sst(.075f,.055f,he)*cara*.85f);V3 o=sel(co,k,g);o=o+rgb(1.f,1.f,1.f)*(sp*.8f)+rgb(.45f,.65f,.9f)*(fr*.5f*(1.f-cara));return mix(c,o,F(gelv));}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;d2(p,id);V3 q=E(p);vf r=len(q),ro=rho2(q.x,q.z);vf cara=sst(.03f,.012f,p.z-zc);vf g=gran(q*3.f);Mat m;
    vf bri;V3 re=retina(q,bri);V3 pars=mix(rgb(.10f,.045f,.030f),rgb(.22f,.10f,.06f),g);vf an=vatan2(q.z,q.x);vf ora=q.y-1.38f+.05f*vabs(vsin(an*24.f));re=mix(re,pars,sst(-.02f,.05f,ora));
    V3 ext=mix(rgb(.86f,.80f,.72f),rgb(.98f,.94f,.88f),g);vf ve=sst(.030f,.008f,vabs(noise(an*5.f+q.y,q.y*3.f)-.5f))*sst(2.6f,1.0f,q.y);ext=mixc(ext,rgb(.65f,.12f,.08f),ve*.5f);
    V3 cap_=mix(rgb(.82f,.76f,.68f),rgb(.96f,.92f,.85f),vsin(r*90.f+g*7.f)*.5f+.5f);cap_=mix(cap_,rgb(.20f,.045f,.030f),sst(2.775f,2.755f,r));cap_=mix(cap_,rgb(.88f,.55f,.30f),sst(2.695f,2.675f,r)*sst(.05f,.0f,ora));
    V3 s=sel(r<2.72f,re,ext);s=mix(s,cap_,cara);m=mate(s,.42f,.045f,.10f);
    vf fi=noise(an*26.f,ro*3.f)*.6f+noise(an*60.f,ro*5.f)*.4f;V3 ic=mix(rgb(.13f,.050f,.018f),rgb(.44f,.20f,.07f),fi);ic=mix(ventana?rgb(.17f,.065f,.035f)*(.7f+.6f*fi):rgb(.05f,.018f,.012f),ic,sst(2.27f,2.33f,q.y));ic=mix(ic,rgb(.24f,.095f,.045f),cara*.8f);m=elige(id==1.f,mate(ic,.6f,.03f),m);
    V3 cc=mix(rgb(.24f,.075f,.045f),rgb(.50f,.20f,.13f),g*.8f+vcos(an*70.f)*.2f);cc=mix(cc,rgb(.62f,.22f,.17f)*(.7f+.5f*g),cara);m=elige(id==2.f,mate(cc,.45f,.04f,.25f),m);
    vf ca=vsin(len(v3(q.x*.80f,(q.y-1.86f)*1.75f,F(0)))*34.f)*.5f+.5f;V3 le=mix(rgb(.60f,.58f,.47f),rgb(.74f,.72f,.61f),ca*cara+(1.f-cara)*.7f);m=elige(id==3.f,mate(le,.16f,.05f,.75f),m);
    m=elige(id==4.f,mate(rgb(.95f,.93f,.88f),.4f,.04f,.5f),m);
    // tejido: piel de los párpados, grasa en lobulillos, músculos rectos
    vf rp=len(p);V3 gz=p*2.3f;vf ce=noise3(gz)*.6f+noise3(gz*2.1f)*.4f;vf li=sst(.055f,.0f,vabs(ce-.5f));V3 gs=mix(rgb(.86f,.55f,.17f),rgb(.98f,.74f,.32f),g);gs=mixc(gs,rgb(.62f,.24f,.09f),li*.6f);
    vf eb=.23f+.0f*g;vf ax=rho2(p.x,p.z);vf mu=sst(.17f,.13f,p.y>-.3f?vabs(rp-3.25f+.12f*sst(.2f,1.3f,p.y)):vabs(ax-3.236f-.16f*(p.y+.3f))*.987f)*sst(1.35f,1.0f,p.y);/* recto superior e inferior: del globo hacia el fondo de la órbita */V3 mc=mix(rgb(.38f,.050f,.035f),rgb(.66f,.13f,.08f),vsin((rp+g*.1f)*85.f)*.5f+.5f);gs=mix(gs,mc,mu);
    vf fu=smin(p.y-1.55f,rp-3.52f,.7f);vf piel=sst(-.30f,-.24f,fu);gs=mix(gs,mix(rgb(.72f,.20f,.13f),rgb(.86f,.36f,.24f),g),piel);vf epi=sst(-.10f,-.07f,fu);V3 pc=mix(rgb(.50f,.25f,.14f),rgb(.66f,.36f,.21f),g);gs=mix(gs,pc,epi);gs=mix(pc,gs,cara);m=elige(id==5.f,mate(gs,.50f,.035f,.22f),m);
    vf nv=sat(-dot(n,rd));Mat f=mate(ventana?rgb(.40f,.38f,.34f):adentro?rgb(.56f,.33f,.17f):rgb(.55f,.62f,.60f),.22f,.05f,.45f);f.ce=v3(.62f,.74f,.74f);f.emi=(1.f-nv)*(1.f-nv)*(adentro?.42f:.65f);m=elige(id==6.f,f,m);(void)eb;(void)ext;return m;}
  V3 fondo(V3 d)const{if(adentro){V3 k=v3(d.x,d.y*.62f-d.z*.78f,d.y*.78f+d.z*.62f);return cielo(v3(k.x,vabs(k.y),k.z))*F(1.25f);}V3 k=norm(v3(d.x,d.y*.7f+.62f,d.z));return cielo(k);}
};
// luz del cielo: cada rayo cruza el punto nodal y llega a la retina; el que topa con una manchita se queda ahí
static void rayos(Buf&B,const Cam&c,const Globo&e,float av,float al){std::vector<float> zz(B.z.size(),1e9f);zz.swap(B.z);int N=11;for(int k=0;k<2;k++)for(int i=0;i<N;i++){float x=(i-(N-1)/2.f)/((N-1)/2.f)*.62f,z=.02f+k*.16f;f3 u=nrm(f3{x,-1,z});f3 n{0,NOD,0};float b=dot(n,u),L1=-b+std::sqrt(b*b-dot(n,n)+RET*RET);float tope=L1;bool cor=false;for(float s=1.2f;s<L1;s+=.02f){f3 p=n+u*s;vf d=e.flot(v(p));if(d[0]<.035f){tope=s;cor=true;break;}}
    float ini=-3.6f,fin=ini+(tope-ini)*lin(0,1,av*1.25f-.02f*i);if(fin<=ini+.01f)continue;std::vector<f3> p;for(int j=0;j<=14;j++)p.push_back(n+u*(ini+(fin-ini)*j/14.f));linea3(B,c,p,.010f,.010f,f3{1.10f,.98f,.62f},al*(k==0?.60f:.32f),true);
    if(!cor&&fin>=tope-.02f){float sx,sy,z2;f3 q=n+u*(tope-.04f);if(proy(c,q,sx,sy,z2))mancha(B,sx,sy,.055f/z2/c.tv*HT*.5f,f3{.9f,.75f,.42f}*(al*.8f),z2);}}zz.swap(B.z);}
// ================= OJO POR FUERA (ojo derecho visto de frente: nariz a la derecha). Misma escala: 1 = 4 mm; globo en (0,0,3)
struct Afuera:Base{ float ab=1,pup=.46f,bri=1;
  Afuera(){cerca=1;lejos=40;eps=.004f;pasos=130;luz.L={-.42f,.72f,-.70f};luz.c={2.2f,2.1f,1.95f};luz.cielo={.55f,.66f,.85f};luz.suelo={.22f,.14f,.10f};luz.lsom=5;luz.grosor=.25f;luz.contra={.25f,.3f,.4f};luz.cL={.8f,.3f,-.2f};}
  static vf sup(vf x,float a){vf s=sat(1.f-(x*x)/(3.55f*3.55f));vf y=vpow(s,.62f);return y*(-.62f+(1.38f+.62f)*a)+x*-.045f+(1.f-a)*-.0f;} static vf inf(vf x){vf s=sat(1.f-(x*x)/(3.55f*3.55f));return vpow(s,.80f)*-1.12f+x*-.045f;}
  vf glob(V3 p)const{V3 q=p-v3(0,0,3.f);return smin(len(q)-3.f,len(q-v3(0,0,-1.30f))-1.95f,.06f);}
  vf cara(V3 p)const{V3 q=p-v3(0,0,3.f);vf s=len(v3(q.x*.86f,q.y,q.z))-3.27f;vf pl=1.55f-p.z+p.x*p.x*.004f-.0f;pl=pl-sst(3.0f,7.f,p.x)*1.7f*sst(-9.f,2.f,p.y);vf ce=elip(p-v3(-.3f,5.2f,2.2f),6.2f,1.5f,1.9f);vf d=smin(s*.95f,pl,1.6f);d=smin(d,ce,1.5f);
    vf yy=p.y-(sup(p.x,1)*1.22f+.62f);d=d+vexp(-yy*yy*55.f)*.11f*sst(4.3f,2.6f,vabs(p.x))*(.35f+.65f*ab);vf y2=p.y-(inf(p.x)*1.3f-.55f);d=d+vexp(-y2*y2*30.f)*.035f*sst(4.0f,2.6f,vabs(p.x));
    vf ho=vmax(p.y-sup(p.x,ab),inf(p.x)-p.y);ho=vmax(ho,vabs(p.x)-3.5f);d=smax(d,-ho*.85f,.17f);return d;}
  vf d2(V3 p,vf&id)const{id=F(0);vf d=cara(p);cual(d,id,glob(p),1);cual(d,id,elip(p-v3(2.95f,-.28f,.95f),.42f,.36f,.34f),2);return d*.85f;}
  vf d(V3 p)const{vf id;return d2(p,id);} vf df(V3 p)const{vf id;vf x=d2(p,id);vf a=noise3(p*9.f)*.5f+noise3(p*21.f)*.35f;vf po=sst(.62f,.80f,noise3(p*13.f+v3(4,2,1)));vf ar=vsin(p.y*26.f+noise(p.x*2.f,p.y*2.f)*7.f+p.x*2.f);return x+(id==0.f?a*.008f+po*.007f+ar*.003f:F(0));}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;d2(p,id);vf g=gran(p*1.3f),g2=noise3(p*17.f);V3 c=mix(rgb(.40f,.175f,.090f),rgb(.60f,.315f,.185f),g*.7f+g2*.3f);vf bo=vmin(vabs(p.y-sup(p.x,ab)),vabs(p.y-inf(p.x)));c=mixc(c,rgb(.62f,.24f,.17f),sst(.30f,.03f,bo)*.65f);vf so=sst(2.2f,.2f,vabs(p.y-1.9f))*.25f;c=c*(1.f-so);
    // ceja
    Mat m=mate(c,.42f,.035f,.38f);
    V3 q=p-v3(0,0,3.f);vf ro=rho2(q.x,q.y);V3 es=mix(rgb(.72f,.67f,.62f),rgb(.86f,.82f,.78f),g);vf an0=vatan2(q.y,q.x);vf ve=sst(.030f,.006f,vabs(noise(ro*2.2f+7.f,an0*5.f+noise(ro*4.f,an0*7.f)*1.3f)-.5f))*sst(1.6f,2.7f,ro);es=mixc(es,rgb(.66f,.12f,.08f),ve*.6f);es=mixc(es,rgb(.75f,.36f,.28f),sst(1.9f,3.2f,vabs(q.x))*.6f);vf ao=sst(.55f,.0f,sup(p.x,ab)-p.y);es=es*(1.f-ao*.45f);
    V3 r2=norm(rd-n*(.28f*dot(n,rd)*1.f)*F(1));r2=norm(rd*F(.75f)+n*F(-.25f));vf t=(.70f-p.z)/vmax(r2.z,.2f);vf ix=p.x+r2.x*t,iy=p.y+r2.y*t;vf ir=rho2(ix,iy),an=vatan2(iy,ix);vf u=sat((ir-pup)/(1.45f-pup));vf f1=noise(an*9.f+20.f,u*2.f),f2=noise(an*24.f+50.f+f1*2.f,u*3.5f),f3_=noise(an*52.f+90.f,u*5.f);vf fb=f1*.3f+f2*.42f+f3_*.28f;
    V3 ic=mix(rgb(.085f,.030f,.010f),rgb(.56f,.265f,.085f),sst(.25f,.75f,fb));vf co=u-.30f-.05f*vsin(an*23.f)-.04f*vsin(an*11.f);ic=mix(ic*v3(1.25f,1.0f,.75f),ic*v3(.72f,.72f,.80f),sst(-.05f,.07f,co));ic=mixc(ic,rgb(.05f,.018f,.008f),sst(.62f,.78f,noise(an*7.f,u*4.f+9.f))*.7f);ic=mixc(ic,rgb(.022f,.012f,.009f),sst(.80f,1.0f,u));ic=ic*sst(0.f,.05f,ir-pup);ic=ic*(1.f-ao*.5f);
    vf li=sst(1.40f,1.50f,ro);V3 oj=mix(ic,es,li);Mat e=mate(oj,.10f,.045f,.05f);V3 rf=rd-n*(2.f*dot(n,rd));vf nv=sat(-dot(n,rd));vf fr=.045f+.6f*vexp(vlog(vmax(1.f-nv,1e-5f))*5.f);V3 kk=norm(v3(rf.x,rf.y*.8f-rf.z*.25f,-rf.z));V3 ce=cielo(v3(kk.x,vabs(kk.y),kk.z));vf arr=sst(-.02f,.06f,rf.y+.12f*noise(rf.x*9.f,F(2)));ce=mix(rgb(.03f,.06f,.02f),ce,arr);vf ta=sst(.05f,.30f,sup(p.x,ab)-p.y);e.ce=ce;e.emi=fr*(.55f+.9f*(1.f-li))*ta*1.5f;m=elige(id==1.f,e,m);
    m=elige(id==2.f,mate(mix(rgb(.70f,.24f,.18f),rgb(.86f,.42f,.34f),g),.20f,.05f,.4f),m);return m;}
  V3 fondo(V3)const{return rgb(.30f,.14f,.08f);}
};
static void pestanas(Buf&B,const Cam&c,const Afuera&e){auto S=[&](float x){vf y=Afuera::sup(F(x),e.ab);return y[0];};auto I=[&](float x){vf y=Afuera::inf(F(x));return y[0];};auto zs=[&](float x,float y){float a=3.27f*3.27f-x*x*.74f-y*y;return 3-std::sqrt(std::max(.2f,a));};
  for(int i=0;i<112;i++){float u=-3.35f+6.35f*(i+.7f*azar(i,1))/112.f,y=S(u)+.02f,L=(.95f+.55f*azar(i,2))*(.6f+.4f*std::sin(PI*(u+3.5f)/7.f)),dx=u*.16f+(azar(i,3)-.5f)*.28f-.10f;float z=std::min(1.45f,zs(u,y))-.02f;std::vector<f3> p;float cae=1-e.ab;for(int j=0;j<=8;j++){float k=j/8.f;p.push_back({u+dx*k*L,y+L*(-.16f*k+(.85f*k*k)*(1-cae)-.45f*k*cae),z-L*(.95f*k-.35f*k*k)});}linea3(B,c,p,.026f,.004f,f3{.012f,.008f,.006f},.96f);}
  for(int i=0;i<62;i++){float u=-3.1f+5.7f*(i+.7f*azar(i,4))/62.f,y=I(u)-.03f,L=.45f+.35f*azar(i,5),dx=u*.13f+(azar(i,6)-.5f)*.35f;float z=std::min(1.45f,zs(u,y))-.02f;std::vector<f3> p;for(int j=0;j<=6;j++){float k=j/6.f;p.push_back({u+dx*k*L,y+L*(.05f*k-.55f*k*k),z-L*.8f*k});}linea3(B,c,p,.018f,.003f,f3{.020f,.012f,.009f},.9f);}
  for(int i=0;i<520;i++){float u=-4.6f+8.6f*azar(i,11),v_=azar(i,12);float cy=4.25f+.55f*std::cos((u+1.f)*.42f)-.10f*u*0,an=.42f-.10f*u*0;float y=cy+(v_-.5f)*(.95f-.10f*std::fabs(u+.6f));float dir=-1;std::vector<f3> p;float L=.75f+.35f*azar(i,13);vf z0;float zz=1.6f;{f3 q{u,y,-3.f};float t=0;for(int s=0;s<40;s++){vf d=e.cara(v3(q.x,q.y,q.z+t));t+=d[0]*.9f;}zz=q.z+t;}for(int j=0;j<=4;j++){float k=j/4.f;p.push_back({u+dir*L*k*.93f,y+L*(.42f*k-.40f*k*k)*(v_<.6f?1:.2f),zz-.03f-.10f*std::sin(k*2.6f)});}(void)an;(void)z0;linea3(B,c,p,.022f,.006f,f3{.016f,.010f,.007f},.9f);}}
