#pragma once
#include "celu.h"
// ================= CÁMARA DEL CELULAR en corte: seis lentes de plástico en su barril, bobina de enfoque, filtro infrarrojo, sensor y placa
struct Modulo:Base{
  Modulo(){cerca=2;lejos=40;eps=.003f;pasos=150;paso=.8f;luz.L={-.45f,.65f,-.75f};luz.c={2.3f,2.2f,2.1f};luz.cielo={.35f,.42f,.55f};luz.suelo={.14f,.12f,.12f};luz.lsom=4;luz.contra={.5f,.9f,1.4f};luz.cL={.8f,.5f,.2f};}
  static vf lente(int i,vf r,vf y){auto L=[&](vf t,vf b,float R){return vmax(vmax(y-t,b-y)*.75f,r-R);};vf q=r*r;switch(i){
    case 0:return L(3.66f-q*.46f,3.06f-q*.05f,.90f);case 1:return L(2.96f-q*.10f,2.72f+q*.14f*(1.25f-q*.45f),.98f);case 2:return L(2.52f+q*.03f,2.16f-q*.10f,1.10f);
    case 3:return L(1.96f-q*.13f+q*q*.03f,1.66f-q*.20f+q*q*.045f,1.30f);case 4:return L(1.42f-q*.02f-q*q*.028f,1.06f-q*.10f,1.46f);default:return L(.78f-q*.34f+q*q*.115f,.52f-q*.10f+q*q*.018f,1.66f);}}
  static vf rin(vf y){vf k=vmax(3.35f-y,0.f);return .92f+k*k*.115f;}
  vf d2(V3 p,vf&id)const{vf r=rho2(p.x,p.z);id=F(0);vf d=F(99);for(int i=0;i<6;i++)cual(d,id,lente(i,r,p.y),i+1);
    vf ba=vmax(vmax(r-1.98f+sst(2.9f,3.9f,p.y)*.55f+vsin(p.y*26.f)*.012f,rin(p.y)-r),vabs(p.y-2.15f)-1.75f);ba=vmin(ba,vmax(vmax(r-1.4f,.70f-r),vabs(p.y-3.86f)-.08f));cual(d,id,ba,10);
    vf yb=vabs(p.y-1.9f)-.62f;vf cb=vmax(vmax(vabs(r-2.22f)-.15f,yb),F(-9));vf cx=fract((r-2.07f)/.075f)-.5f,cy=fract(p.y/.075f)-.5f;cb=cb+.018f-vmax(.25f-(cx*cx+cy*cy),0.f)*.08f;cual(d,id,cb,11);
    V3 a=v3(vabs(p.x),p.y,p.z);cual(d,id,vmax(vmax(caja(a-v3(2.72f,1.9f,0),.24f,.72f,1.7f,.03f),F(-9)),-9.f),12);
    vf ca=caja(p-v3(0,1.65f,0),3.15f,2.35f,3.15f,.12f);ca=vmax(ca,-caja(p-v3(0,1.55f,0),3.02f,2.32f,3.02f,.05f));ca=vmax(ca,1.55f-r+(p.y<3.f?F(9):F(0))*0.f);ca=vmax(ca,-vmax(r-1.62f,3.f-p.y));cual(d,id,ca,13);
    cual(d,id,caja(p-v3(0,.10f,0),1.95f,.045f,1.8f,.01f),14);cual(d,id,vmin(caja(v3(a.x-2.25f,p.y+.05f,p.z),.35f,.12f,2.3f,.02f),vmax(caja(p-v3(0,-.05f,2.2f),2.5f,.12f,.4f,.02f),F(-9))),10);
    cual(d,id,caja(p-v3(0,-.50f,0),1.62f,.10f,1.35f,.01f),15);cual(d,id,caja(p-v3(0,-.76f,0),3.15f,.15f,3.15f,.02f),16);
    {vf z=vround(p.z/.22f)*.22f;vf t=sat((a.x-1.55f)/.55f);vf y=-.40f+vsin(t*3.14159f)*.17f-t*.19f;cual(d,id,vmax(rho2(p.y-y,p.z-z)-.018f,vabs(a.x-1.82f)-.29f)*.7f,17);}
    return vmax(d,-p.z);}
  vf d(V3 p)const{vf i;return d2(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;d2(p,id);vi cara=(n.z<-.9f)&(p.z<.02f);Mat m=mate(rgb(.028f,.029f,.034f),.42f,.05f);m.a=sel(cara,rgb(.055f,.057f,.066f),m.a);
    vf r=rho2(p.x,p.z);vf bd=F(0);for(int i=0;i<6;i++){vf e=lente(i,vabs(p.x),p.y);bd=(id==(float)(i+1))?e:bd;}vf al=fract(id*.5f)*2.f;V3 vi_=mix(rgb(.10f,.34f,.52f),rgb(.16f,.46f,.50f),al);Mat l=mate(vi_*.5f,.08f,.06f);vf or_=sst(-.055f,-.012f,bd);l.ce=mix(vi_*.55f,rgb(.65f,1.05f,1.25f),or_)*sel1f(cara,1.f,.45f);l.emi=F(.72f);m=elige((id>.5f)&(id<6.5f),l,m);
    m=elige(id==11.f,mate(rgb(.85f,.36f,.13f),.35f,.35f),m);m=elige(id==12.f,mate(rgb(.42f,.44f,.48f),.32f,.35f),m);m=elige(id==13.f,mate(rgb(.24f,.25f,.28f),.38f,.25f),m);
    Mat f=mate(rgb(.05f,.18f,.20f),.08f,.10f);f.ce=mix(rgb(.10f,.42f,.40f),rgb(.55f,.12f,.28f),sst(-.2f,.9f,vsin(p.x*1.1f+1.f)));f.emi=F(.50f);m=elige(id==14.f,f,m);
    V3 ir=v3(vsin(p.x*2.2f+p.z*1.4f)*.5f+.5f,vsin(p.x*2.2f+p.z*1.4f+2.1f)*.5f+.5f,vsin(p.x*2.2f+p.z*1.4f+4.2f)*.5f+.5f);vi act=(n.y>.5f)&(vabs(p.x)<1.45f);Mat s=mate(sel(act,mix(rgb(.10f,.14f,.16f),ir*.4f,F(.55f)),rgb(.20f,.21f,.25f)),.22f,.12f);s.ce=ir;s.emi=act?F(.28f):F(0);m=elige(id==15.f,s,m);
    m=elige(id==16.f,mate(mix(rgb(.03f,.14f,.09f),rgb(.05f,.22f,.13f),sst(.45f,.55f,fract(p.x*4.f))),.4f,.05f),m);m=elige(id==17.f,mate(rgb(.95f,.66f,.22f),.25f,.5f),m);(void)rd;(void)r;return m;}
  static vf sel1f(vi c,float a,float b){return c?F(a):F(b);}
  V3 fondo(V3 d)const{return mix(rgb(.022f,.030f,.055f),rgb(.060f,.070f,.11f),sat(d.y*1.5f+.5f));}
};
// la luz de tres puntos de la escena entra por el frente y cada una se junta en un punto del sensor
static void rayosLente(Buf&B,const Cam&c,float k){const float H[3]={-1.05f,0,1.05f};const f3 C[3]={{1.0f,.62f,.20f},{.95f,.95f,.85f},{.30f,.80f,1.f}};for(int a=0;a<3;a++)for(int j=-3;j<=3;j++){float x0=j*.20f,h=H[a];std::vector<f3> p;const float Y[]={9,3.6f,3.06f,2.4f,1.8f,1.25f,.62f,-.39f};const float w[]={1,1,.90f,.78f,.62f,.47f,.30f,0};const float g[]={-1.75f,0,.05f,.14f,.29f,.46f,.70f,1};
    float L=0;for(int i=0;i<8;i++)p.push_back({x0*w[i]+h*g[i],Y[i],-.05f});float ym=mx(9,-.39f,k);std::vector<f3> q;for(int i=0;i<8;i++){if(p[i].y>=ym)q.push_back(p[i]);else{if(i){float u=(p[i-1].y-ym)/(p[i-1].y-p[i].y);q.push_back(mx(p[i-1],p[i],u));}break;}}if(q.size()>1)linea3(B,c,q,.016f,.016f,C[a],.75f,true);(void)L;}}
// ================= PIXELES: microlente, filtro de color y pozo de silicio. Cada bolita dorada es luz ya atrapada. 1 = un pixel
struct Pix:Base{ alignas(64) float ct[16]={0};float foto=0,lx=26,lz=69;
  Pix(){cerca=.6f;lejos=160;eps=.003f;pasos=150;paso=.8f;luz.L={-.40f,.85f,-.55f};luz.c={1.5f,1.5f,1.7f};luz.cielo={.40f,.48f,.68f};luz.suelo={.10f,.08f,.10f};luz.lsom=4;luz.contra={.5f,.7f,1.2f};luz.cL={.6f,.5f,.6f};luz.niebla=.012f;}
  vf d2(V3 p,vf&id,vf&ix,vf&iz)const{ix=clamp(vround(p.x),-lx,lx);iz=clamp(vfloor(p.z),0,lz);V3 q=v3(p.x-ix,p.y,p.z-iz-.5f);id=F(0);vf ex=vmax(vmax(vabs(p.x)-lx-.5f,-p.z),p.z-lz-1.f);vf d=vmax(vmax(p.y-.60f,-2.3f-p.y),ex);
    vf fi=vmax(vmax(vabs(q.x)-.455f,vabs(q.z)-.455f),p.y-.93f);fi=vmax(fi,.58f-p.y);cual(d,id,vmax(fi,ex),1);vf re=vmax(vmax(p.y-.86f,.58f-p.y),ex);cual(d,id,re,2);
    vf le=(len(v3(q.x,(p.y-.90f)*1.55f,q.z))-.50f)*.85f;le=vmax(vmax(le,.92f-p.y),vmax(vabs(q.x),vabs(q.z))-.492f);cual(d,id,vmax(le,-p.z),3);
    if(any((p.z<.4f)&(p.y<.6f)&(p.y>-1.9f))){vf c=recoge(ct,toi(clamp(ix,-7,7))+7);for(int k=0;k<9;k++){float x=-.25f+.25f*(k%3)+.05f*(azar(k,5)-.5f),y=-1.22f+.26f*(k/3);vf r=vmin(vmax(c-(float)k,0.f)*.11f,.105f);cual(d,id,len(v3(q.x-x,p.y-y,p.z+.03f))-r+(r<.01f?F(.3f):F(0)),4);}}
    return d;}
  vf d(V3 p)const{vf i,a,b;return d2(p,i,a,b);} vf df(V3 p)const{return d(p);}
  static V3 filtro(vf ix,vf iz){vi a=(toi(ix)+1000)&1,b=(toi(iz)+1000)&1;return sel(a==b,rgb(.10f,.75f,.16f),sel(b==0,rgb(.95f,.10f,.07f),rgb(.08f,.22f,1.f)));}
  Mat mat(V3 p,V3 n,V3)const{vf id,ix,iz;d2(p,id,ix,iz);vf qx=p.x-ix;V3 c=mix(rgb(.13f,.10f,.17f),rgb(.24f,.18f,.27f),sat(p.y*.35f+.75f));c=c*(.85f+.3f*fbm(p.x*3.f,p.y*3.f,3));vi met=p.y<-1.55f;vf ca=vmax(sst(.06f,.04f,vabs(fract(p.y*3.4f)-.5f)-.10f)*sst(.03f,.0f,vabs(fract(qx*1.5f+vfloor(p.y*3.4f)*.37f)-.5f)-.36f),0.f);c=sel(met,mix(rgb(.05f,.055f,.08f),rgb(.75f,.36f,.13f),ca),c);c=sel((vabs(qx)>.465f)&~met,rgb(.012f,.012f,.018f),c);vf ct_=recoge(ct,toi(clamp(ix,-7,7))+7);Mat m=mate(c,.45f,.06f);m.ce=rgb(1.f,.62f,.18f);m.emi=~met&(vabs(qx)<.465f)?ct_*.022f*sst(-.1f,-1.3f,p.y):F(0);
    V3 f=filtro(ix,iz);Mat fi=mate(f*.55f,.35f,.05f,.4f);fi.ce=f;fi.emi=F(.16f);m=elige(id==1.f,fi,m);m=elige(id==2.f,mate(rgb(.06f,.065f,.08f),.4f,.15f),m);
    Mat l=mate(mix(rgb(.45f,.50f,.55f),f,F(.45f))*.5f,.10f,.06f,.3f);l.ce=f;l.emi=F(.10f);if(foto>0){vf u=ix/53.f*.86f+.47f,w=.90f-iz/70.f*.86f;V3 g=GAT.en(clamp(u,.002f,.998f),clamp(w,.002f,.998f))*F(.7f);vi a=toi(ix),b=toi(iz);vf s=vsqrt(vmax(lum3(g).x,.0f))*.34f+.07f;g=v3(vmax(g.x+s*(h2f(hashi(a+3,b*5))+h2f(hashi(a*7,b+2))-1.f),0.f),vmax(g.y+s*(h2f(hashi(a+31,b*3))+h2f(hashi(a*5,b+22))-1.f),0.f),vmax(g.z+s*(h2f(hashi(a+17,b*9))+h2f(hashi(a*11,b+5))-1.f),0.f));l.a=l.a*F(1-.85f*foto);l.ce=mix(l.ce*.10f,g*1.25f,F(foto));l.emi=F(1);}m=elige(id==3.f,l,m);
    Mat e=mate(rgb(.9f,.5f,.1f),.3f,.05f);e.ce=rgb(2.6f,1.45f,.35f);e.emi=F(1);return elige(id==4.f,e,m);}
  V3 fondo(V3 d)const{return mix(rgb(.012f,.016f,.034f),rgb(.035f,.045f,.09f),sat(d.y+.6f));}
};
// ================= EL CELULAR ABIERTO: placa, chips, batería y cámara; se busca dónde está la IA
struct Placa:Base{ f3 fp{0,0,0};float fa=0,bx=0,by=0,chip=0,pul=0;
  Placa(){cerca=1.5f;lejos=40;eps=.0025f;pasos=130;luz.L={-.45f,.6f,-.75f};luz.c={.75f,.80f,1.0f};luz.cielo={.20f,.25f,.38f};luz.suelo={.06f,.06f,.08f};luz.lsom=2;luz.contra={.3f,.6f,1.f};luz.cL={.6f,.6f,.4f};}
  vf d2(V3 p,vf&id)const{id=F(0);vf d=vmax(caja(p-v3(0,0,.12f),2.2f,4.6f,.30f,.28f),-caja(p-v3(0,0,-.10f),2.08f,4.48f,.24f,.18f));cual(d,id,caja(p-v3(0,1.95f,.02f),2.0f,2.3f,.05f,.03f),1);
    cual(d,id,caja(p-v3(-.1f,-2.3f,-.04f),1.55f,1.75f,.16f,.08f),2);
    cual(d,id,caja(p-v3(-.35f,1.35f,-.10f),.72f,.72f,.10f,.02f),3);cual(d,id,caja(p-v3(1.25f,1.55f,-.08f),.42f,.62f,.08f,.02f),4);cual(d,id,caja(p-v3(-1.55f,2.9f,-.07f),.30f,.62f,.07f,.02f),4);cual(d,id,caja(p-v3(.15f,3.05f,-.06f),.42f,.34f,.05f,.01f),4);cual(d,id,caja(p-v3(1.2f,.35f,-.09f),.55f,.30f,.09f,.03f),5);cual(d,id,caja(p-v3(-1.55f,.55f,-.07f),.30f,.5f,.07f,.02f),4);
    {vf cx=vfloor(p.x/.17f),cy=vfloor(p.y/.17f);V3 q=v3(p.x-(cx+.5f)*.17f,p.y-(cy+.5f)*.17f,p.z);vf h=h2f(hashi(toi(cx)+90,toi(cy)+70));vi si=(h>.42f)&(vabs(p.x)<1.85f)&(vabs(p.y-1.95f)<2.15f);vf g=h>.75f?F(1):F(0);vf e=caja(q-v3(0,0,-.055f),.035f,.055f,.035f,.008f);vf e2=caja(q-v3(0,0,-.055f),.055f,.035f,.035f,.008f);e=mix(e,e2,g);e=si?e:vmax(vabs(p.z)-.0f,.03f);e=vmin(e,F(.075f)-vmax(vabs(q.x),vabs(q.y))+.03f);cual(d,id,vmax(e,caja(p-v3(0,1.95f,0),1.9f,2.2f,.2f,.02f)),6);}
    {vf r=rho2(p.x-1.15f,p.y-3.35f);vf c=caja(p-v3(1.15f,3.35f,-.14f),.62f,.62f,.24f,.06f);cual(d,id,vmin(c,vmax(r-.46f,vabs(p.z+.36f)-.10f)),5);cual(d,id,vmax(r-.33f,vabs(p.z+.36f)-.115f),7);}
    if(fa>0){cual(d,id,caja(p-v(fp),.36f*fa,.48f*fa,.012f,.01f),10);}return d*.95f;}
  vf d(V3 p)const{vf i;return d2(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3)const{vf id;d2(p,id);Mat m=mate(rgb(.16f,.17f,.19f),.35f,.2f);
    {vf a=vabs(fract(p.x*3.1f+vfloor(p.y*1.3f)*.31f)-.5f),b=vabs(fract(p.y*2.7f+vfloor(p.x*1.7f)*.43f)-.5f);vf tr=vmax(sst(.045f,.025f,a),sst(.045f,.025f,b));Mat q=mate(mix(rgb(.012f,.050f,.060f),rgb(.06f,.16f,.15f),tr),.35f,.07f);vf r=rho2(p.x+.35f,p.y-1.35f);q.ce=rgb(1.f,.62f,.2f);q.emi=tr*(sst(.35f,.0f,vabs(r-pul*4.f))*(pul>0&&pul<1?1.2f:0.f));m=elige(id==1.f,q,m);}
    m=elige(id==2.f,mate(mix(rgb(.035f,.037f,.043f),rgb(.05f,.052f,.06f),noise(p.x*30.f,p.y*30.f)),.5f,.05f),m);
    {vf x=vabs(p.x+.35f),y=vabs(p.y-1.35f);vf bo=sst(.02f,.0f,vabs(vmax(x,y)-.60f)-.012f);Mat c=mate(rgb(.030f,.032f,.040f),.30f,.08f);c.a=mixc(c.a,rgb(.30f,.32f,.36f),bo);vf g=vmin(vabs(fract(p.x*4.6f)-.5f),vabs(fract(p.y*4.6f)-.5f));c.ce=mix(rgb(1.f,.55f,.16f),rgb(1.6f,1.1f,.5f),sst(.08f,.02f,g));c.emi=sst(.62f,.50f,vmax(x,y))*sst(.10f,.02f,g)*(chip*1.3f)+bo*chip*.8f;m=elige(id==3.f,c,m);}
    m=elige(id==4.f,mate(rgb(.028f,.029f,.034f),.32f,.07f),m);m=elige(id==5.f,mate(rgb(.40f,.41f,.44f)*(.9f+.2f*noise(p.x*4.f,p.y*60.f)),.35f,.3f),m);{vf h=h2f(hashi(toi(vfloor(p.x/.17f))+13,toi(vfloor(p.y/.17f))+7));vi pu=vmax(vabs(fract(p.x/.17f)-.5f),vabs(fract(p.y/.17f)-.5f))>.22f;m=elige(id==6.f,mate(sel(pu,rgb(.55f,.55f,.55f),sel(h<.5f,rgb(.24f,.15f,.08f),rgb(.05f,.05f,.06f))),.4f,.1f),m);}
    {Mat l=mate(rgb(.01f,.01f,.02f),.06f,.08f);l.ce=rgb(.2f,.12f,.5f)*sst(.3f,.0f,rho2(p.x-1.22f,p.y-3.25f))+rgb(.7f,.9f,1.f)*sst(.07f,.04f,rho2(p.x-1.03f,p.y-3.49f));l.emi=F(1);m=elige(id==7.f,l,m);}
    {V3 q=p-v(fp);Mat h=mate(rgb(.02f,.02f,.02f),.4f,.03f);h.ce=FOT.en(clamp(q.x/(.72f*fa+1e-3f)+.5f,.002f,.998f),clamp(.5f-q.y/(.96f*fa+1e-3f),.002f,.998f));h.emi=F(1.f);m=elige(id==10.f,h,m);}
    vf r=rho2(p.x-bx,p.y-by);vf lu=sst(1.35f,.75f,r);m.ce=m.ce*m.emi+m.a*rgb(3.4f,3.3f,2.9f)*lu*(sat(n.z*-.8f+.2f));m.emi=F(1);return m;}
  V3 fondo(V3 d)const{return rgb(.016f,.022f,.040f)*(.6f+sat(d.y+.5f));}
};
