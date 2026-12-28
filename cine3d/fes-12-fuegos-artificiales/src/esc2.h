#pragma once
#include "esc1.h"
static const f3 ROJO={1.f,.055f,.040f},VERDE={.10f,1.f,.17f},AZUL={.085f,.24f,1.f},AMAR={1.f,.68f,.045f},NARA={1.f,.27f,.025f};
// Fuego en volumen: envuelve una bolita en P (radio R) y se estira en la dirección w
static void fuego(Buf&B,const Cam&c,f3 P,float R,f3 w,float largo,f3 col,f3 nuc,float al,float t,float vel=3.2f){if(al<=0)return;V3 W=v(nrm(w)),Pv=v(P),C0=v(c.C);
  #pragma omp parallel for schedule(dynamic,4)
  for(int y=0;y<HT;y++){alignas(64) float ix[16],r[16],g[16],b[16],zf[16];for(int x=0;x<WD;x+=16){for(int j=0;j<16;j++){ix[j]=x+j+.5f;zf[j]=x+j<WD?B.z[(size_t)y*WD+x+j]:0;}vf u=(carga(ix)/(float)WD*2.f-1.f)*(c.tv*c.asp),q=F((1.f-(y+.5f)/HT*2.f)*c.tv);V3 rd=norm(v3(u*c.r.x+q*c.u.x+c.f.x,u*c.r.y+q*c.u.y+c.f.y,u*c.r.z+q*c.u.z+c.f.z));V3 ce=Pv+W*(R*largo*.45f)-C0;vf tc=dot(ce,rd);V3 cl=ce-rd*tc;float Rb=R*(1.6f+largo*.62f);vf b2=dot(cl,cl);vi den=b2<Rb*Rb;if(!any(den))continue;vf hw=vsqrt(vmax(Rb*Rb-b2,0.f));vf zm=carga(zf)/vmax(dot(rd,v(c.f)),.1f);vf a0=vmax(tc-hw,.05f),a1=vmin(tc+hw,zm);const int N=40;vf dt=vmax(a1-a0,0.f)/(float)N;V3 ac=v3(0,0,0);vf ji=h2f(hashi(toi(carga(ix))+y*911,toi(F(t*48))))*.6f;
      for(int k=0;k<N;k++){V3 p=(rd*(a0+dt*(ji+(float)k))+C0-Pv)*(1.f/R);vf s=dot(p,W);V3 pe=p-W*s;vf ra=len(pe);V3 n=p*1.25f-W*F(t*vel);vf n1=noise3(n)-.5f,n2=noise3(n*2.3f+v3(3,1,7))-.5f,n3=noise3(n*4.9f+v3(1,5,2))-.5f;vf tu=n1*1.15f+n2*.62f+n3*.36f;vf es=sat(s/largo);vf an=1.32f+es*.35f-es*es*1.45f;vf ds=s<0.f?len(p)-1.34f:ra-an;ds=ds+tu*(.32f+1.05f*es);vf de=sst(.18f,-.45f,ds)*sst(1.05f,.55f,s/largo+tu*.25f);vf ca=sat(1.25f-es*1.5f+n2*.8f)*de;ac=ac+(v(col)*(de*(1.f-.5f*es))+v(nuc)*(ca*ca*.10f))*(dt*(1.f/R)*al);}
      guarda16(r,ac.x);guarda16(g,ac.y);guarda16(b,ac.z);for(int j=0;j<16&&x+j<WD;j++){float*o=B.at(x+j,y);o[0]+=r[j];o[1]+=g[j];o[2]+=b[j];}}}}
// ================= BOLITA («estrella») encendida: brasa granulosa
struct Brasa:Base{ f3 col=ROJO;float ard=1; 
  Brasa(){luz.L={-.5f,.7f,-.6f};luz.c={.5f,.4f,.45f};luz.cielo={.05f,.05f,.09f};luz.suelo={.08f,.02f,.02f};luz.lsom=1.2f;cerca=.2f;lejos=30;eps=.004f;paso=.75f;pasos=110;}
  vf d(V3 p)const{vf b=len(p)-1.f;if(!any(b<.3f))return b;return b-(noise3(p*3.1f+v3(5,2,1))-.5f)*.16f-(noise3(p*8.f)-.5f)*.085f;}
  vf df(V3 p)const{return d(p)-(noise3(p*21.f)-.5f)*.030f;}
  Mat mat(V3 p,V3 n,V3)const{vf g=noise3(p*21.f),k=noise3(p*4.2f+v3(0,-T*1.1f,2))*.6f+noise3(p*9.f+v3(1,-T*1.7f,0))*.4f;Mat m=mate(rgb(.10f,.085f,.080f)*(.5f+g),.9f,.03f);vf e=sst(.40f,.68f,k)*ard;m.ce=mix(v(col),rgb(1.f,.42f,.16f),e*.55f);m.emi=.06f*ard+e*e*(1.5f+1.4f*g);return m;}
  V3 fondo(V3 r)const{return Pueblo::noche(r)*.8f+v(col)*(.030f*ard);}
};
// ================= COHETE de vara en corte (ref. «Diagram of a rocket», Make: vol. 85): vara, tubo de papel, cabeza con bolitas y pólvora
struct Cohete:Base{ float corte=3.2f,prende=0,chispa=-1; static constexpr int NB=9;float glo[NB]={};
  struct Bo{float x,y,z,r;int c;}; Bo b[NB]={{-.27f,2.18f,.05f,.150f,0},{.14f,2.26f,.06f,.140f,1},{-.02f,1.90f,.02f,.155f,2},{.33f,1.93f,.10f,.145f,3},{-.32f,1.70f,.08f,.145f,4},{.06f,1.50f,.03f,.150f,0},{.33f,1.52f,.08f,.140f,2},{-.24f,1.30f,.05f,.145f,1},{.13f,1.13f,.05f,.140f,4}};
  Cohete(){luz.L={-.55f,.65f,-.75f};luz.c={1.55f,1.28f,1.02f};luz.cielo={.08f,.10f,.18f};luz.suelo={.10f,.06f,.04f};luz.cL={.8f,.35f,.5f};luz.contra={.42f,.50f,.95f};luz.lsom=1.6f;luz.pen=9;luz.grosor=.05f;cerca=.5f;lejos=40;eps=.0016f;paso=.80f;pasos=170;hayVidrio=true;}
  static constexpr float R1=.56f,R0=.27f;
  static vf cil(V3 p,float r,float y0,float y1){vf q=vsqrt(p.x*p.x+p.z*p.z)-r,h=vabs(p.y-(y0+y1)*.5f)-(y1-y0)*.5f;return vmin(vmax(q,h),0.f)+vsqrt(vmax(q,0.f)*vmax(q,0.f)+vmax(h,0.f)*vmax(h,0.f));}
  vf quita(V3 p)const{return vmax(p.z+.015f,F(corte)-p.y+(noise(p.x*7.f,F(1.f))-.5f)*.10f);} // zona abierta: el frente, hasta donde va el corte
  vf papel(V3 p)const{vf an=vatan2(p.z,p.x);vf ar=(noise(an*4.f+2.f,p.y*2.6f)-.5f)*.022f*sst(1.0f,.6f,vabs(p.y-1.7f)/1.f);
    vf cab=vmax(cil(p,R1+.035f,1.00f,2.42f)+ar,-cil(p,R1-.012f,1.045f,2.375f));vf hom;{vf rr=vsqrt(p.x*p.x+p.z*p.z);hom=vmax(vabs(rr-(.30f+.27f*sst(.60f,1.06f,p.y)))*.8f-.016f,vabs(p.y-.83f)-.215f);}
    vf r=vsqrt(p.x*p.x+p.z*p.z);vf yy=p.y-2.42f;vf mo=(.50f*(1.f-sst(-.02f,.17f,yy))+.085f+.13f*sst(.24f,.46f,yy))*(1.f+.13f*vcos(an*9.f));vf co=vmax(vmax(r-mo,-yy),yy-.46f)*.6f;
    vf tu=vmax(cil(p,R0+.035f,-1.55f,.98f),-cil(p,R0-.004f,-1.7f,1.05f));return vmin(vmin(cab,co),vmin(tu,hom*.8f));}
  vf hilos(V3 p)const{auto an=[&](float y,float r){vf q=vsqrt(p.x*p.x+p.z*p.z)-r;vf h=p.y-y;return vsqrt(q*q+h*h)-.017f;};return vmin(vmin(vmin(an(2.62f,.105f),an(2.655f,.105f)),vmin(an(.70f,.312f),an(.735f,.314f))),vmin(vmin(an(1.12f,.60f),an(2.32f,.60f)),vmin(an(-.55f,.316f),an(-.51f,.316f))));}
  vf bolas(V3 p,vi&id)const{vf m=F(9);id=CERO;for(int i=0;i<NB;i++){vf d=len(p-v3(b[i].x,b[i].y,b[i].z))-b[i].r;id=d<m?CERO+i:id;m=vmin(m,d);}return m;}
  vf polvo(V3 p)const{vf g=(noise3(p*34.f)-.5f)*.028f+(noise3(p*13.f)-.5f)*.030f;return vmax(cil(p,R1-.015f,1.04f,2.38f),-(p.z-.045f)+g)*.8f;}
  vf carga2(V3 p)const{return vmax(cil(p,R0-.006f,-1.25f,.93f),-(p.z-.02f));}
  vf barro(V3 p)const{vf r=vsqrt(p.x*p.x+p.z*p.z);vf a=vmax(cil(p,R0-.006f,-1.54f,-1.25f),-(r-.075f-.10f*sst(-1.33f,-1.54f,p.y)));return vmax(a,-(p.z-.02f));}
  vf mecha(V3 p)const{return vmin(cap(p,{0,-1.05f,.05f},{0,-1.62f,0},.034f),vmin(cap(p,{0,-1.62f,0},{-.18f,-1.92f,-.10f},.034f),cap(p,{-.18f,-1.92f,-.10f},{-.48f,-2.05f,-.16f},.034f)));}
  vf vara(V3 p)const{return caja(p-v3(R0+.035f+.062f,-2.55f,.0f),.060f,3.45f,.060f,.012f);}
  static constexpr float YP=-6.02f; 
  vf botella(V3 p)const{V3 q=p-v3(.365f,YP,0);vf r=vsqrt(q.x*q.x+q.z*q.z);vf pr=.52f-.36f*sst(1.35f,2.05f,q.y);return vmax(vmax(r-pr,-q.y),q.y-2.75f)-.02f;}
  vf vidrio(V3 p)const{vf b0=botella(p);return vmax(b0,-(b0+.07f))*.8f;}
  vf pretil(V3 p)const{return caja(p-v3(0,YP-1.f,1.0f),30.f,1.f,2.0f,.05f);}
  vf d(V3 p)const{vf bb=vmax(vsqrt(p.x*p.x+p.z*p.z)-.80f,vmax(p.y-3.0f,-2.3f-p.y));vf x=vmin(vara(p),pretil(p));if(!any(bb<.25f))return vmin(x,vmax(bb,.1f));vf q=quita(p);vi id;vf y=vmax(vmin(papel(p),hilos(p)),-q);y=vmin(y,vmin(polvo(p),bolas(p,id)));y=vmin(y,vmin(carga2(p),vmin(barro(p),mecha(p))));return vmin(x,y);}
  vf df(V3 p)const{return d(p)-(noise3(p*30.f)-.5f)*.003f;}
  Mat mat(V3 p,V3 n,V3)const{vi id;vf bo=bolas(p,id),pp=papel(p),hi=hilos(p),po=polvo(p),ca=carga2(p),ba=barro(p),me=mecha(p),va=vara(p),pe=pretil(p);vf an=vatan2(p.z,p.x);vf g=noise3(p*40.f),f=fbm(an*5.f+p.y*2.f,p.y*7.f,4);
    // papel kraft con franjas de papel de china rojo y dorado por fuera
    vf r=vsqrt(p.x*p.x+p.z*p.z);V3 k=mix(rgb(.40f,.25f,.115f),rgb(.60f,.42f,.22f),f);vi fu=r>R1+.01f;vf fr=vabs(p.y-1.71f);V3 ro=rgb(.60f,.035f,.045f)*(.75f+.5f*f);vf zg=vabs(fract(an*(9.f/6.2831853f)*1.f)-.5f)*2.f;vf dz=vabs(p.y-1.71f-(zg-.5f)*.30f);k=sel(fu&(fr<.50f),ro,k);k=sel(fu&(((fr<.50f)&(fr>.44f))|((dz<.045f)&(fr<.42f))),rgb(.85f,.60f,.18f),k);k=sel(p.y>2.44f,ro,k);Mat m=mate(k,.62f,.045f,.10f);float e=.010f;(void)e;
    vf mn=pp;auto pon=[&](vf d2,const Mat&q){m=elige(d2<mn,q,m);mn=vmin(mn,d2);};pon(hi,mate(rgb(.40f,.35f,.27f),.8f,.03f));
    Mat P=mate(rgb(.016f,.016f,.020f)*(.5f+1.2f*g),.62f,.05f);P.ce=v3(0,0,0);for(int i=0;i<NB;i++){f3 cc[5]={ROJO,VERDE,AZUL,AMAR,NARA};vf d2=len(p-v3(b[i].x,b[i].y,b[i].z))-b[i].r;P.ce=P.ce+v(cc[b[i].c])*(vexp(-vmax(d2,0.f)*13.f)*(glo[i]*.34f));}P.emi=F(1);pon(po,P);
    V3 cb=v3(0,0,0);V3 ce=v3(0,0,0);for(int i=0;i<NB;i++){static const f3 cc[5]={{.50f,.050f,.045f},{.10f,.40f,.12f},{.07f,.17f,.48f},{.58f,.42f,.06f},{.56f,.20f,.035f}};static const f3 em[5]={ROJO,VERDE,AZUL,AMAR,NARA};vi q=id==i;cb=sel(q,v(cc[b[i].c]),cb);ce=sel(q,v(em[b[i].c])*F(glo[i]),ce);}Mat BO=mate(cb*(.45f+.95f*g),.78f,.04f,.12f);BO.ce=ce;BO.emi=.9f+2.4f*sst(.35f,.8f,noise3(p*16.f));pon(bo,BO);
    pon(ca,mate(mix(rgb(.12f,.050f,.036f),rgb(.21f,.090f,.060f),noise3(p*22.f)),.8f,.03f));pon(ba,mate(rgb(.42f,.40f,.37f)*(.8f+.4f*g),.9f,.02f));
    Mat ME=mate(rgb(.12f,.30f,.10f)*(.7f+.6f*vsin(p.y*90.f+p.x*60.f)*.5f+.2f),.8f,.03f);if(chispa>=0){vf q=vexp(-len(p-v3(mx(-.48f,-.18f,chispa),mx(-2.05f,-1.92f,chispa),-.14f))*9.f);ME.ce=rgb(1.f,.6f,.2f);ME.emi=q*4.f;}pon(me,ME);
    vf ve=fbm(p.x*26.f+p.z*19.f,p.y*1.6f,4);pon(va,mate(mix(rgb(.50f,.34f,.17f),rgb(.74f,.57f,.35f),ve),.6f,.04f));vf gp=fbm(p.x*2.2f,p.z*2.2f+p.y*2.f,5);pon(pe,mate(mix(rgb(.30f,.13f,.075f),rgb(.44f,.23f,.13f),gp),.85f,.03f));return m;}
  V3 fondo(V3 r)const{V3 c=Pueblo::noche(r);vf a=vatan2(r.x,r.z);V3 s=v3(0,0,0);for(int k=0;k<2;k++){float es=k?15.f:9.f;vf gx=a*es+k*3.7f,gy=(r.y+.05f)*es;vf ix=vround(gx),iy=vround(gy);vi H=hashi(toi(ix)+k*57,toi(iy)*3+k);vf h=h2f(H),h2=h2f(H*5+3),h3=h2f(H*9+1);vf dx=gx-ix-(h2-.5f)*.36f,dy=gy-iy-(h3-.5f)*.36f;vf rr=vsqrt(dx*dx+dy*dy);vf R=.15f+.09f*h2;vf di=sst(0.f,-.035f,rr-R)*(.65f+.6f*sst(-.08f,.0f,rr-R));V3 co=mix(rgb(1.f,.42f,.12f),rgb(1.f,.74f,.42f),h3);co=sel(h2>.86f,rgb(.35f,.65f,1.f),co);s=s+co*((h>.45f+sat((r.y+.10f)*3.2f)*.55f?di:F(0))*(k?.16f:.22f));}return c*(.45f+.55f*sst(-.25f,.05f,r.y))+s;}
  V3 pasaVidrio(V3 c,V3,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{V3 re=reflejo(rd-n*(2.f*dot(n,rd)));V3 t=c*mix(rgb(.80f,.93f,.84f),rgb(.42f,.66f,.50f),1.f-nv);return t+re*(fr*.55f)+rgb(1,1,1)*(sp*.5f)+rgb(.02f,.05f,.03f)*(1.f-nv);}
};
// ================= POZO DE ENERGÍA: terrazas = escalones de energía (altura = energía); abajo, el núcleo. Corte a la mitad. Esquema.
struct Pozo{f3 O;f3 col;int n;float r[6],y[6];float us1=0,us2=0;float nuc=1;};
static Pozo hazPozo(int m,f3 O){Pozo p;p.O=O;p.n=6;float rr[6]={.42f,.90f,1.30f,1.62f,1.88f,2.10f};for(int i=0;i<6;i++)p.r[i]=rr[i];
  if(m==0){float y[6]={-1.75f,-.75f,-.25f,.12f,.36f,.50f};std::copy(y,y+6,p.y);p.col=ROJO;}if(m==1){float y[6]={-1.85f,-1.10f,-.35f,.05f,.30f,.45f};std::copy(y,y+6,p.y);p.col=VERDE;}if(m==2){float y[6]={-1.95f,-1.45f,-.38f,.0f,.24f,.38f};std::copy(y,y+6,p.y);p.col=AZUL;}return p;}
struct Atomos:Base{ std::vector<Pozo> z; std::vector<f3> e; std::vector<float> eg; float calor=0;
  Atomos(){luz.L={-.45f,.85f,-.55f};luz.c={1.25f,1.35f,1.7f};luz.cielo={.11f,.15f,.27f};luz.suelo={.03f,.02f,.05f};luz.cL={.7f,.4f,.6f};luz.contra={.30f,.42f,.9f};luz.lsom=2.4f;luz.pen=8;cerca=.4f;lejos=40;eps=.003f;paso=.92f;pasos=130;}
  static constexpr float RO=2.42f,HB=-9.f;
  vf sol(const Pozo&k,V3 p,vf*borde=nullptr)const{V3 q=p-v(k.O);vf r=vsqrt(q.x*q.x+q.z*q.z);vf s=q.y-(k.y[0]-.42f);for(int i=0;i<k.n;i++){vf a=k.r[i]-r+.035f,b=q.y-k.y[i]+.035f;vf X=vmax(a,0.f),Y=vmax(b,0.f);s=vmin(s,vmin(vmax(a,b),0.f)+vsqrt(X*X+Y*Y)-.035f);}
    vf bn=noise(vatan2(q.z,q.x)*2.f+k.O.y,q.y*.9f)*.22f*sst(-.2f,-2.6f,q.y);s=vmax(s,r-RO+bn*.5f);s=vmax(s,HB-q.y);return vmax(s,.0f-q.z);}
  vf d(V3 p)const{vf m=F(9);for(auto&k:z){V3 q=p-v(k.O);vf bb=vmax(len(v3(q.x,F(0),q.z-1.0f))-2.85f,q.y-1.2f);vf s=any(bb<.4f)?sol(k,p):bb;m=vmin(m,s);m=vmin(m,len(q-v3(0,k.y[0]-.17f,-.02f))-.24f);}for(auto&a:e)m=vmin(m,len(p-v(a))-.135f);return m;}
  vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf nv=sat(-dot(n,rd));Mat m=mate(rgb(.030f,.040f,.075f),.32f,.06f);vf mn=F(9);
    for(auto&k:z){V3 q=p-v(k.O);vf r=vsqrt(q.x*q.x+q.z*q.z);vf s=sol(k,p);vf g=fbm(q.x*1.6f+3.f,q.y*2.6f+q.z*1.3f,5);vf hon=sst(-6.0f,-1.6f,q.y);Mat M=mate(mix(rgb(.014f,.020f,.048f),rgb(.042f,.056f,.110f),g)*hon,.34f,.05f);vf fr=q.z<.02f?F(1):F(0);V3 em=v3(0,0,0);
      for(int i=0;i<k.n;i++){vf dr=r-k.r[i],dy=q.y-k.y[i];vf b=vexp(-(dr*dr+dy*dy)*900.f);float us=i==1?k.us1:i==2?k.us2:0;f3 c=mx(f3{.18f,.42f,.95f},f3{.55f,.95f,1.f},us);float bri=i==1||i==2?.95f+1.7f*us:.42f;em=em+v(c)*(b*bri);
        vf pl=sst(.05f,.0f,vabs(dy))*sst(-.02f,.02f,dr)*(i+1<k.n?sst(.02f,-.02f,r-k.r[std::min(i+1,k.n-1)]):sst(.02f,-.02f,r-RO));em=em+v(c)*(pl*(us*.17f));}
      // luz del núcleo que sube por las paredes
      vf dn=len(q-v3(0,k.y[0]-.17f,-.02f));em=em+rgb(1.f,.55f,.22f)*(vexp(-vmax(dn-.24f,0.f)*3.4f)*.55f*k.nuc);em=em+rgb(.10f,.17f,.36f)*(fr*sst(-3.4f,.4f,q.y)*(.04f+.09f*g));M.ce=em;M.emi=F(1);
      m=elige(s<mn,M,m);mn=vmin(mn,s);Mat N=mate(rgb(.8f,.35f,.10f),.35f,.05f);N.ce=mix(rgb(1.f,.36f,.08f),rgb(1.f,.80f,.45f),nv);N.emi=.7f+1.5f*nv*nv;vf dd=len(q-v3(0,k.y[0]-.17f,-.02f))-.24f;m=elige(dd<mn,N,m);mn=vmin(mn,dd);}
    for(size_t i=0;i<e.size();i++){vf dd=len(p-v(e[i]))-.135f;Mat E=mate(rgb(.10f,.65f,.85f),.22f,.06f);E.ce=mix(rgb(.10f,.75f,1.f),rgb(.75f,1.f,1.f),nv*nv);E.emi=F(.55f+1.8f*(i<eg.size()?eg[i]:0));m=elige(dd<mn,E,m);mn=vmin(mn,dd);}
    return m;}
  V3 fondo(V3 r)const{vf a=vatan2(r.x,r.z);vf n=fbm(a*2.6f+1.f,r.y*2.0f-T*.35f,4);V3 c=mix(rgb(.006f,.009f,.026f),rgb(.020f,.028f,.070f),n);return c*sst(-.75f,-.1f,r.y)+mix(rgb(.28f,.07f,.02f),rgb(.55f,.22f,.06f),n)*(sst(.40f,.80f,n)*calor*.55f);}
};
// onda de luz: paquete que viaja de a hacia b
static void onda(Buf&B,const Cam&c,f3 a,f3 b,float u,float largo,float lam,float amp,f3 col,float gr,float al){if(al<=0)return;f3 D=b-a;float L=std::sqrt(dot(D,D));f3 d=D*(1/L),s=nrm(cruz(d,c.f));std::vector<f3>p;int N=150;float fr=u*(L+largo);float X0=0,Y0=0,Z0=0;bool ok=false;for(int i=0;i<=N;i++){float q=(float)i/N;float x=fr-largo+largo*q;if(x<0||x>L){ok=false;continue;}float e=std::sin(PI*q);f3 P=a+d*x+s*(amp*e*std::sin(2*PI*x/lam));float X,Y,Z;bool o=proy(c,P,X,Y,Z);if(o&&ok){float px=HT*.5f/(Z*c.tv);px=std::min(px,190*U());trazo(B,X0,Y0,X,Y,std::max(.7f*U(),gr*px),mx(col,f3{1,1,1},.06f)*(2.6f*e*al),1,Z,true);if(i%5==0)mancha(B,X,Y,gr*5*px,col*(.30f*e*al),Z);}X0=X;Y0=Y;Z0=Z;ok=o;}}
// partícula caliente de la flama con estela
static void caliente(Buf&B,const Cam&c,f3 p,f3 q,float r,float al){float X,Y,Z,x,y,z;if(al<=0||!proy(c,p,X,Y,Z))return;float px=HT*.5f/(Z*c.tv);if(proy(c,q,x,y,z))for(int i=0;i<6;i++){float a=i/6.f,b=(i+1)/6.f;trazo(B,mx(x,X,a),mx(y,Y,a),mx(x,X,b),mx(y,Y,b),r*px*(.2f+.7f*b),f3{1.f,.42f,.10f}*(.9f*b*b*al),1,Z,true);}mancha(B,X,Y,r*1.1f*px,f3{2.6f,1.5f,.60f}*al,Z);mancha(B,X,Y,r*3.4f*px,f3{.30f,.11f,.03f}*al,Z);}
// ================= CLORURO DE COBRE: dos esferas pegadas que brillan azul (tamaños relativos: cloro mayor que cobre). Esquema.
struct Par{f3 c,ax;float sep,un,br;};
struct Azul:Base{ std::vector<Par> m; float cal=0;
  Azul(){luz.L={-.5f,.8f,-.65f};luz.c={1.05f,1.05f,1.15f};luz.cielo={.05f,.08f,.18f};luz.suelo={.02f,.03f,.07f};luz.cL={.7f,.3f,.6f};luz.contra={.3f,.45f,1.f};luz.lsom=2.6f;luz.grosor=.4f;cerca=.4f;lejos=36;eps=.004f;paso=.95f;pasos=100;}
  static constexpr float RC=.92f,RL=1.18f;
  f3 pc(const Par&a)const{return a.c-a.ax*(a.sep*.5f);} f3 pl(const Par&a)const{return a.c+a.ax*(a.sep*.5f);}
  vf d(V3 p)const{vf x=F(9);for(auto&a:m){vf b=len(p-v(a.c))-(a.sep*.5f+1.3f);if(!any(b<.5f)){x=vmin(x,vmax(b,.3f));continue;}vf s=smin(len(p-v(pc(a)))-RC,len(p-v(pl(a)))-RL,.03f+.55f*a.un);x=vmin(x,s);}return x;}
  vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf nv=sat(-dot(n,rd));Mat o=mate(rgb(.5f,.5f,.5f));vf mn=F(9);for(auto&a:m){vf dc=len(p-v(pc(a)))-RC,dl=len(p-v(pl(a)))-RL;vf s=smin(dc,dl,.03f+.55f*a.un);vf k=sst(-.16f,.16f,dc-dl);V3 cu=rgb(.62f,.20f,.065f),cl=rgb(.055f,.30f,.085f);Mat M=mate(mix(cu,cl,k)*(.72f+.5f*fbm(p.x*2.3f+p.z,p.y*2.3f,4)),.28f,.05f);M.rug=mix(F(.24f),F(.34f),k);M.esp=mix(F(.35f),F(.05f),k);vf ju=vexp(-(dc-dl)*(dc-dl)*7.f);vf fr=1.f-nv;M.ce=mix(rgb(.05f,.20f,1.f),rgb(.45f,.70f,1.f),ju*.7f);M.emi=(ju*1.5f*a.un+.05f+.95f*fr*fr*fr)*a.br;o=elige(s<mn,M,o);mn=vmin(mn,s);}return o;}
  V3 fondo(V3 r)const{vf a=vatan2(r.x,r.z);vf y=r.y*1.4f;vf w=fbm(a*3.f+3.f,y*1.3f-T*.9f,3);vf n=fbm(a*7.f+w*2.2f,y*2.3f-T*(1.3f+1.4f*cal),5);vf k=sst(.25f,.78f,n);V3 f=mix(rgb(.006f,.012f,.045f),rgb(.020f,.075f,.30f),k);V3 h=mix(rgb(.16f,.050f,.012f),rgb(1.10f,.62f,.22f),k*k);return mix(f,h*.80f,F(cal));}
};
