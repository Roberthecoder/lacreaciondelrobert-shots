#pragma once
#include "nucleo.h"
// Robert en 3D, estilo película animada (referencia: sus 13 stickers). Mira hacia -z. 1 unidad ≈ media cabeza. Úsalo dentro de cualquier escena:
//   Robert3D r; r.c={x,y,z}; r.esc=.3f; r.giro=...; d=vmin(d, r.d(p,id)); … material r.mat(p,n,rd,id)
struct Robert3D{ f3 c{0,0,0}; float esc=1,giro=0,incl=0,lado=0; // posición, escala, girar, asentir, ladear la cabeza
  float cierra=0,mirax=0,miray=0,ceja=0,enojo=0,abre=0,rie=.35f; // párpados 0–1, mirada, cejas arriba, ceño, boca abierta, sonrisa
  float brazo=0,saluda=0,dedo=0; bool torso=true,piernas=false; float paso=0,cabeza=1.f; /* cabeza: tamaño (1.4 para verlo chiquito) */ // piernas: cuerpo completo (los pies quedan en y = -5.55 de su sistema); paso: fase de caminata
  // brazo derecho 0 abajo – 1 arriba; saluda = giro de la mano; dedo 0 mano abierta – 1 señala
  V3 loc(V3 p)const{return ry(p-v(c),-giro)*(1/esc);}
  static constexpr float CU=-.92f; // cuello
  V3 cab(V3 q)const{V3 r=q-v3(0,CU,.10f);r=rx(r,incl);r=rz(r,lado);return r*(1/cabeza)+v3(0,CU,.10f);}
  static vf craneo(V3 q){vf d=elip(q-v3(0,.17f,.07f),.755f,.90f,.84f);d=smin(d,elip(q-v3(0,-.42f,-.10f),.535f,.56f,.60f),.34f);d=smin(d,len(q-v3(0,-.80f,-.36f))-.185f,.24f);V3 a=v3(vabs(q.x),q.y,q.z);d=smin(d,len(a-v3(.36f,-.20f,-.42f))-.265f,.22f);d=smin(d,len(a-v3(.42f,-.52f,-.12f))-.15f,.22f);return d;}
  vf labio(V3 q,vf&dentro)const{float w=.235f+.085f*rie-.055f*abre*(1.f-.7f*rie);vf x=q.x;vf cur=x*x*(1.5f*rie+ -.55f*enojo);vf y=q.y+.535f+.10f*abre*0.f-cur+.045f*rie;vf fr=vsqrt(sat(1.f-(x/w)*(x/w)));float ab=.008f+.30f*abre;
      vf zc=q.z+.742f-x*x*1.05f;vf yu=y-ab*.42f*fr,yl=y+ab*.62f*fr;vf mx1=vmax(vabs(x)-w,0.f);
      vf ar=vsqrt(yu*yu*1.f+zc*zc+mx1*mx1)-(.020f+.028f*fr*(1.f-.25f*vexp(-x*x*260.f)));vf ba=vsqrt((yl+.006f)*(yl+.006f)+zc*zc+mx1*mx1)-(.020f+.040f*fr);dentro=vmax(vmax(vabs(x)-w,(y-ab*.42f*fr)),-(y+ab*.62f*fr));return vmin(ar,ba);}
  // ids: 0 piel · 1 cabello · 2 lentes · 3 ojo · 4 labio · 5 diente · 6 boca · 7 ceja · 8 playera · 9 bata · 10 botón/costura
  vf cara(V3 q0,vf&id)const{V3 q=cab(q0);V3 a=v3(vabs(q.x),q.y,q.z);vf d=craneo(q);id=F(0);
    // cuencas, nariz, orejas
    d=smax(d,-elip(a-v3(.300f,.085f,-.84f),.20f,.145f,.13f),.10f);vf na=cono(q,{0,.16f,-.735f},{0,-.17f,-.885f},.060f,.092f);na=smin(na,len(q-v3(0,-.215f,-.885f))-.118f,.08f);na=smin(na,elip(a-v3(.118f,-.245f,-.800f),.082f,.070f,.100f),.05f);na=smax(na,-elip(a-v3(.066f,-.318f,-.850f),.040f,.030f,.055f),.03f);d=smin(d,na,.085f);
    V3 o=rz(ry(a-v3(.790f,-.02f,.08f),-.35f),-.12f);vf or1=elip(o,.075f,.205f,.135f);or1=smax(or1,-elip(o-v3(.055f,.02f,-.02f),.045f,.130f,.080f),.04f);d=smin(d,or1,.05f);
    // boca
    vf den;vf la=labio(q,den);{vf hu=vmax(den,vabs(q.z+.66f)-.20f);d=smax(d,-hu*.8f,.02f);}vf dl=la;
    // cuello
    d=smin(d,cono(q,{0,-.70f,.14f},{0,CU-.55f/cabeza,.10f+.08f/cabeza},.350f/std::sqrt(cabeza),.385f/cabeza),.16f);
    id=dl<d?F(4):id;d=smin(d,dl,.018f);
    if(abre>.03f){float ab=.008f+.30f*abre;vf cur=q.x*q.x*(1.5f*rie-.55f*enojo);vf y=q.y+.535f-cur+.045f*rie;vf ins=craneo(q)+.035f;vf di=vmax(vmax(vabs(q.x)-(.17f+.06f*rie),vabs(y-ab*.42f+.034f)-.034f),vabs(q.z+.735f-q.x*q.x*1.0f)-.020f)-.006f;di=vmax(di,ins);id=di<d?F(5):id;d=vmin(d,di);vf fo=vmax(vmax(vmax(vabs(q.x)-.27f,vabs(y+.03f)-.26f),vabs(q.z+.53f)-.02f),ins);id=fo<d?F(6):id;d=vmin(d,fo);if(abre>.25f){vf le=elip(q-v3(0,-.535f-.150f*abre-.035f,-.62f),.125f,.050f+.03f*abre,.10f);id=le<d?F(4):id;d=vmin(d,le);}}
    // ojos y párpados
    {V3 e=a-v3(.300f,.078f,-.625f);vf ojo=len(e)-.168f;id=ojo<d?F(3):id;d=vmin(d,ojo);float up=mx(.092f+.055f*std::max(0.f,ceja)-.05f*enojo,-.075f,cierra),lo=mx(-.098f+.018f*rie,-.068f,cierra);vf pa=vabs(len(e)-.180f)-.011f;vf ar=vmax(pa,-(e.y-up-e.x*(-.06f+.25f*enojo)*-1.f)),ab=vmax(pa,e.y-lo);vf pp=vmax(vmin(ar,ab),e.z+.02f);id=pp<d?F(0):id;d=vmin(d,pp);
      vf pe=vsqrt((len(e)-.192f)*(len(e)-.192f)+(e.y-up-e.x*(.06f-.25f*enojo))*(e.y-up-e.x*(.06f-.25f*enojo)))-.0125f;pe=vmax(pe,e.z+.03f);id=pe<d?F(7):id;d=vmin(d,pe);}
    // cejas gruesas en ángulo
    {float up=.055f*ceja-.045f*enojo;V3 e=a-v3(.300f,.300f+up,-.775f);vf x=e.x/.215f;vf y=e.y-(-.062f*x*x+.004f*x+(.075f*enojo)*x)-.018f;vf z=e.z-.115f*x*x-.055f*x;vf g=.042f*(1.f-.50f*sat(x))*(.93f+.14f*noise(q.x*60.f,q.y*24.f));vf ce=vsqrt(vmax(vabs(e.x)-.200f,0.f)*vmax(vabs(e.x)-.200f,0.f)+y*y+z*z*.45f)-g;id=ce<d?F(7):id;d=vmin(d,ce*.8f);}
    // cabello: costados cortos, arriba chinos con volumen hacia el frente
    {vf az=vabs(q.x);vf li=.600f+.10f*(noise(q.x*6.5f+1.f,F(3.f))-.5f)+.045f*vsin(q.x*9.f+1.f)-az*az*.16f;vf fr=q.y-li;/* línea del frente */vf la2=vmax(q.z*1.f+.10f,-9.f);vf lado2=q.y-(-.06f)+ (q.z<.35f?(F(.35f)-q.z)*.10f:F(0));vf reg=q.z<-.22f?fr:mix(fr,lado2,sst(-.22f,-.06f,q.z));(void)la2;vf top=sst(.30f,.80f,q.y);vf nu=noise3(v3(q.x*4.6f+2.f,q.y*4.6f,q.z*4.6f+5.f));V3 w=v3(q.x+nu*.20f,q.y+.13f*vsin(q.x*8.f+nu*5.f),q.z+nu*.20f);vf ri=.5f+.5f*vcos(w.x*13.f+w.z*6.f+2.6f*vsin(w.y*8.f+w.z*6.f));vf ri2=.5f+.5f*vcos(w.z*14.f-w.x*7.f+2.4f*vsin(w.x*8.f+1.f));vf ch=ri*.62f+ri2*.38f;vf heb=vabs(vsin(w.x*46.f+w.z*30.f+5.f*vsin(w.y*9.f+w.x*7.f)));vf lat=1.f-.72f*sst(.42f,.80f,az);vf esp=.026f+top*(.10f+.06f*nu+.150f*ch*vsqrt(ch)+.07f*sst(.1f,-.7f,q.z))*lat+.010f*heb*(.4f+top)+.008f*noise3(q*28.f);vf cr=elip(q-v3(0,.17f,.07f),.755f,.90f,.84f);vf h=smax(cr-esp,-reg,.09f);/* flequillo ondulado */vf orj=len(a-v3(.80f,.0f,.05f))-.20f;h=smax(h,-orj,.05f);id=h*.62f<d?F(1):id;d=vmin(d,h*.62f);}
    // lentes
    {vf cz=-.925f+a.x*a.x*.26f;V3 e=a-v3(.335f,.050f,0);vf x=vabs(e.x+e.y*-.05f)-.268f+.085f,y=vabs(e.y)-.182f+.085f;vf r2=vsqrt(vmax(x,0.f)*vmax(x,0.f)+vmax(y,0.f)*vmax(y,0.f))+vmin(vmax(x,y),0.f)-.085f;vf gr=.019f+.013f*sst(-.02f,.17f,e.y);vf z=vabs(q.z-cz)-.024f;vf m=vmax(vabs(r2)-gr,z);m=vsqrt(vmax(vabs(r2)-gr+.008f,0.f)*vmax(vabs(r2)-gr+.008f,0.f)+vmax(z+.008f,0.f)*vmax(z+.008f,0.f))-.010f;vf pu=vsqrt((q.y-.105f+a.x*a.x*1.4f)*(q.y-.105f+a.x*a.x*1.4f)+(q.z+.925f)*(q.z+.925f)+vmax(a.x-.08f,0.f)*vmax(a.x-.08f,0.f))-.021f;vf pt=cap(a,{.615f,.125f,-.825f},{.775f,.085f,.10f},.024f);vf g=vmin(m,vmin(pu,pt));id=g<d?F(2):id;d=vmin(d,g);}
    return d;}
  // brazo derecho del personaje (izquierda de la pantalla) con mano
  vf mano(V3 q,vf&id)const{id=F(0);if(brazo<=.01f)return F(9);f3 h={-1.02f,-1.78f,.18f},co=mx(f3{-1.45f,-2.75f,-.05f},f3{-1.62f,-2.35f,-.35f},brazo),mu=mx(f3{-1.35f,-3.4f,-.3f},f3{-1.30f,-1.22f,-.82f},brazo);vf d=cono(q,h,co,.36f,.30f);d=smin(d,cono(q,co,mx(co,mu,.80f),.30f,.27f),.12f);vf ar=noise3(v3(q.x*4.f,q.y*2.f,q.z*4.f));d=d-ar*.05f;id=F(9);f3 dir=nrm(mu-co);vf an=cono(q,mx(co,mu,.70f),mu,.155f,.135f);id=an<d?F(0):id;d=vmin(d,an);
    f3 up=nrm(rot(dir,{0,0,1},saluda)),lx=nrm(cruz(up,{0,0,1})),fz=cruz(lx,up);V3 p=q-v(mu);V3 m=v3(p.x*lx.x+p.y*lx.y+p.z*lx.z,p.x*up.x+p.y*up.y+p.z*up.z,p.x*fz.x+p.y*fz.y+p.z*fz.z);vf pa=caja(m-v3(0,.20f,0),.185f,.215f,.085f,.080f);
    for(int i=0;i<4;i++){float x=-.135f+.090f*i,L=.30f-.035f*std::fabs(i-1.4f);bool ind=(i==3);float cu=ind?0.f:dedo;f3 b={x,.37f,0},m1=b+f3{x*.22f*(1-dedo),mx(L*.55f,.13f,cu),-.10f*cu},t=m1+f3{x*.16f*(1-dedo),mx(L*.55f,-.12f,cu),-.10f*cu};pa=smin(pa,vmin(cono(m,b,m1,.050f,.047f),cono(m,m1,t,.047f,.040f)),.035f);}
    f3 tb={.150f,.10f,0},t1=mx(f3{.30f,.26f,-.02f},f3{.17f,.26f,-.13f},dedo),t2=mx(f3{.38f,.40f,-.03f},f3{.02f,.30f,-.16f},dedo);pa=smin(pa,vmin(cono(m,tb,t1,.062f,.054f),cono(m,t1,t2,.054f,.045f)),.05f);id=pa<d?F(0):id;return smin(d,pa,.03f);}
  static f3 rot(f3 p,f3 k,float a){float c=std::cos(a),s=std::sin(a);return p*c+cruz(k,p)*s+k*(dot(k,p)*(1-c));}
  vf cuerpo(V3 q,vf&id)const{V3 a=v3(vabs(q.x),q.y,q.z);vf pl=smin(smin(elip(q-v3(0,-3.35f,.22f),1.02f,2.15f,.58f),cono(q,{0,-1.95f,.20f},{0,-1.44f,.17f},.60f,.395f),.18f),cap(a,{0,-1.62f,.22f},{.80f,-1.88f,.24f},.31f),.25f);vf cu=vabs(vsqrt(q.x*q.x+(q.z-.18f)*(q.z-.18f))-.40f)-.028f;vf col=vsqrt(vmax(cu,0.f)*vmax(cu,0.f)+vmax(vabs(q.y+1.42f+(.18f-q.z)*.10f)-.050f,0.f)*vmax(vabs(q.y+1.42f+(.18f-q.z)*.10f)-.050f,0.f))-.020f;vf d=vmin(pl,col);id=F(8);
    vf ar=(noise3(v3(q.x*2.6f,q.y*1.5f,q.z*2.6f))-.5f)*.085f+(noise3(v3(q.x*6.f+q.y*3.f,q.y*2.5f,q.z*6.f))-.5f)*.030f;vf ab=.055f+sst(-2.95f,-1.45f,q.y)*.40f;/* abertura en V */vf ba=pl-.075f-ar;vf v0=vmax(ab-a.x,-(q.z-.15f)*0.f+(q.z>.05f?F(-9):F(9))*0.f);(void)v0;vf hue=q.z<.10f?(ab-a.x):F(-1);ba=smax(ba,hue,.03f);
    // solapas y cuello de la bata
    vf so=vmax(vmax(vabs(pl-.105f-ar)-.020f,vmax(ab-a.x,a.x-ab-.26f*sst(-2.75f,-1.9f,q.y)*sst(-1.45f,-1.62f,q.y)-.01f)),q.z-.02f);so=vmax(so,-(q.y+2.85f));vf cl=vmax(vabs(vsqrt(q.x*q.x+(q.z-.24f)*(q.z-.24f))-.52f+(q.y+1.4f)*.32f)-.026f,vabs(q.y+1.46f-q.z*.18f)-.135f);cl=vmax(cl,F(.12f)-q.z)-.012f;vf m=vmin(ba,vmin(so,cl)*.8f);id=m<d?F(9):id;d=vmin(d,m);
    vf bl=vmin(cap(a,{1.0f,-1.80f,.24f},{1.30f,-2.7f,.12f},.345f),cap(a,{1.30f,-2.7f,.12f},{1.22f,-4.6f,.0f},.29f))-ar;if(brazo>.01f)bl=q.x<0.f?F(9):bl;id=bl<d?F(9):id;d=smin(d,bl,.10f);
    vf bt=vmin(len(q-v3(.10f,-2.78f,-.44f)),len(q-v3(.10f,-3.25f,-.46f)))-.050f;id=bt<d?F(10):id;d=vmin(d,bt);
    if(piernas){d=smax(d,-(q.y+3.95f+.05f*vsin(q.x*5.f)),.05f);for(int s=-1;s<=1;s+=2){float sw=s*std::sin(paso)*.55f,le=std::max(0.f,s*std::cos(paso))*.25f*(paso!=0);f3 ca={s*.40f,-3.7f,.22f},ro={s*.42f,-4.45f+le*.5f,.16f-sw*.55f},pi={s*.42f,-5.25f+le,.24f-sw*1.1f};vf pn=vmin(cono(q,ca,ro,.37f,.29f),cono(q,ro,pi,.29f,.24f))-(noise3(q*3.f)-.5f)*.05f;id=pn<d?F(11):id;d=vmin(d,pn);vf za=smax(elip(q-v3(pi.x,pi.y-.13f,pi.z-.17f),.25f,.21f,.44f),-(q.y-(pi.y-.28f)),.05f);id=za<d?F(12):id;d=vmin(d,za);}}
    return d;}
  vf d(V3 p,vf&id)const{V3 q=loc(p);vf b=piernas?cap(q,{0,CU+.97f*cabeza,0},{0,-4.4f,0},std::max(2.05f,1.40f*cabeza)):len(q-v3(0,-1.7f,0))-3.5f;id=F(0);if(!any(b<.6f))return b*esc;vf d=F(9);vf bc=len(q-v3(0,CU+.97f*cabeza,0))-1.32f*cabeza;if(any(bc<.25f)){vf i;vf e=cara(q,i)*cabeza;id=i;d=e;d=bc<.25f?d:bc;}else d=bc;
    if(torso){vf i;vf e=cuerpo(q,i);id=e<d?i:id;d=vmin(d,e);if(brazo>.01f){e=mano(q,i);id=e<d?i:id;d=vmin(d,e);}}return (b<.6f?d*.88f:b)*esc;}
  Mat mat(V3 p,V3 n,V3 rd,vf id)const{V3 q0=loc(p),q=cab(q0);V3 a=v3(vabs(q.x),q.y,q.z);
    vf mo=noise3(q*6.f);V3 pc=mix(rgb(.44f,.205f,.105f),rgb(.54f,.270f,.150f),mo);vf ru=vexp(-((a.x-.40f)*(a.x-.40f)*9.f+(a.y+.20f)*(a.y+.20f)*11.f))*(q.z<-.3f?F(1):F(0));pc=mixr(pc,rgb(.66f,.235f,.135f),ru*.45f+vexp(-dot(q-v3(0,-.23f,-.95f),q-v3(0,-.23f,-.95f))*26.f)*.28f);vf bar=sst(-.45f,-.66f,q.y)*sst(-.10f,-.4f,q.z);pc=pc*(1.f-.08f*bar);
    const f3 lun[4]={{.36f,-.33f,-.68f},{-.20f,-.43f,-.72f},{-.10f,.46f,-.76f},{.13f,-.68f,-.62f}};for(auto&l:lun){V3 e=q-v(l);vf r=vsqrt(e.x*e.x+e.y*e.y);pc=mixr(pc,rgb(.12f,.045f,.025f),sst(.019f,.010f,r)*(q.z<-.3f?F(.75f):F(0)));}
    Mat P=mate(pc,.46f,.035f,.42f);Mat H=mate(mix(rgb(.007f,.005f,.005f),rgb(.032f,.020f,.014f),noise3(v3(q.x*30.f,q.y*12.f,q.z*30.f))),.46f,.05f,.04f);Mat L=mate(rgb(.012f,.012f,.014f),.16f,.06f);
    // ojo: iris café con pupila, mira a donde se le diga
    V3 e=a-v3(.300f,.078f,-.625f);vf sx=q.x<0.f?F(-1):F(1);vf gx=e.x*sx-.075f*mirax,gy=e.y-.060f*miray;vf r=vsqrt(gx*gx+gy*gy);V3 ir=mix(rgb(.20f,.085f,.030f),rgb(.055f,.022f,.010f),sst(.030f,.068f,r));V3 oc=sel(r<.034f,rgb(.004f,.004f,.004f),ir);oc=mix(oc,rgb(.78f,.76f,.73f),sst(.066f,.074f,r));Mat O=mate(oc,.10f,.06f,.12f);vf br=(gx+.026f)*(gx+.026f)+(gy-.030f)*(gy-.030f);O.emi=sst(.00042f,.00016f,br)*1.5f;O.ce=rgb(1,1,1);
    Mat B=mate(rgb(.36f,.130f,.085f),.48f,.035f,.25f),D=mate(rgb(.86f,.83f,.77f),.22f,.05f,.4f),PN=mate(rgb(.030f,.045f,.085f),.8f,.03f),ZA=mate(rgb(.055f,.055f,.060f),.5f,.04f),I=mate(rgb(.10f,.016f,.014f),.5f,.03f),C=mate(rgb(.014f,.009f,.008f),.6f,.04f),T=mate(rgb(.012f,.013f,.017f),.75f,.03f);V3 qb=q0;vf te=noise(qb.x*70.f,qb.y*70.f);Mat W=mate(rgb(.56f,.57f,.60f)*(.93f+.07f*te),.72f,.035f,.22f);
      {vf bo=vmax(vabs(qb.x-.52f)-.25f,vabs(qb.y+2.70f)-.30f);vf li=sst(.012f,.004f,vabs(bo))*(qb.z<-.1f?F(1):F(0));vf lt=sst(.010f,.003f,vabs(qb.y+2.46f))*(bo<0.f?F(1):F(0))*(qb.z<-.1f?F(1):F(0));W.a=W.a*(1.f-.45f*vmax(li,lt));}
    Mat G=mate(rgb(.62f,.62f,.62f),.3f,.05f);Mat m=elige(id<.5f,P,elige(id<1.5f,H,L));m=elige((id>2.5f)&(id<3.5f),O,m);m=elige((id>3.5f)&(id<4.5f),B,m);m=elige((id>4.5f)&(id<5.5f),D,m);m=elige((id>5.5f)&(id<6.5f),I,m);m=elige((id>6.5f)&(id<7.5f),C,m);m=elige((id>7.5f)&(id<8.5f),T,m);m=elige((id>8.5f)&(id<9.5f),W,m);(void)n;(void)rd;D.emi=F(.10f);m=elige((id>4.5f)&(id<5.5f),D,m);m=elige((id>9.5f)&(id<10.5f),G,m);m=elige((id>10.5f)&(id<11.5f),PN,m);return elige(id>11.5f,ZA,m);}
  static V3 mixr(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
  // cristales de los lentes: un reflejo leve; súmalo al «vidrio» de tu escena
  vf cristal(V3 p)const{V3 q=cab(loc(p));V3 a=v3(vabs(q.x),q.y,q.z);vf b=len(q-v3(0,0,-.9f))-1.f;if(!any(b<.3f))return vmax(b,.2f)*esc*cabeza;vf cz=-.925f+a.x*a.x*.26f;vf x=vabs(a.x-.335f)-.180f,y=vabs(q.y-.050f)-.094f;vf r2=vsqrt(vmax(x,0.f)*vmax(x,0.f)+vmax(y,0.f)*vmax(y,0.f))+vmin(vmax(x,y),0.f)-.080f;return vmax(r2,vabs(q.z-cz)-.006f)*esc*cabeza*.85f;}
};
