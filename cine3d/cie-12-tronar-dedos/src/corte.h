#pragma once
#include "com.h"
// ================= EL NUDILLO POR DENTRO (articulación metacarpofalángica), corte de lado como en la resonancia de Kawchuk 2015 (fig. 3):
// abajo la cabeza redonda del metacarpiano, arriba la base cóncava de la falange; palma a la izquierda. 1 = 1 cm. Cara del corte en z = 0.
static const float HY=-.86f,RC=.825f,RF=.870f; // centro de la cabeza, radio con cartílago, radio de la cavidad de la falange
struct Art{float s=0/*separación*/,a=0/*giro*/,suc=0/*la cápsula se hunde*/;
  V3 fal(V3 p)const{float c=std::cos(a),n=std::sin(a);vf x=p.x,y=p.y-HY;return v3(x*c-y*n,y*c+x*n+HY-s,p.z);}
  static vf cab(V3 p){return len(p-v3(0,HY,0));}
  vf metaB(V3 p)const{return smin(cab(p)-.740f,cono(p,{-.02f,-1.7f,0},{.16f,-7.f,0},.52f,.47f),.55f);} // hueso
  vf metaC(V3 p)const{return smin(metaB(p),vmax(cab(p)-RC,HY-.30f-p.y-p.x*-.35f),.03f);} // con cartílago
  static vf base(V3 q){vf w=rho2(q.x,q.z);vf x=w-(.800f-.12f),y=vabs(q.y-.20f)-(.52f-.12f);vf X=vmax(x,0.f),Y=vmax(y,0.f);vf b=vsqrt(X*X+Y*Y)+vmin(vmax(x,y),0.f)-.12f;return smin(b,cono(q,{0,.75f,0},{-.06f,6.5f,0},.56f,.40f),.55f);}
  vf falB(V3 p)const{V3 q=fal(p);return smax(base(q),-(cab(q)-.955f),.05f);}
  vf falC(V3 p)const{V3 q=fal(p);return smax(base(q)-.012f,-(cab(q)-RF),.04f);}
  vf caps(V3 p)const{return elip(p-v3(0,-.34f+s*.5f,0),1.03f-suc,.80f+s*.5f,1.03f-suc);} // <0: adentro de la cápsula
  vf cav(V3 p)const{return smax(smax(caps(p),-metaC(p),.03f),-falC(p),.03f);}
};
// Mata: 1 burbuja, 2 molécula de gas
struct Corte:Base{Art A;float bub=0,bz=.42f,bx=0,malla=0,liq=1,mr=.030f;int nm=0;f3 mo[48];float ma[48];float tor=0;f3 mc{0,0,0};float mR=9;float presion=0;
  Corte(){cerca=.10f;lejos=40;eps=.0022f;pasos=150;paso=.80f;psom=26;hayVidrio=true;luz.L={-.40f,.62f,-.68f};luz.c={2.5f,2.35f,2.2f};luz.cielo={.36f,.42f,.52f};luz.suelo={.13f,.09f,.09f};luz.lsom=1.2f;luz.grosor=.10f;luz.contra={.5f,.6f,.8f};luz.cL={.6f,.3f,-.2f};luz.pen=7;}
  // capas en la cara del corte
  struct Cap{vf mb,mc,fb,fc,ca,ty;};
  Cap capas(V3 p)const{V3 q=v3(p.x,p.y,F(0));return{A.metaB(q),A.metaC(q),A.falB(q),A.falC(q),A.caps(q),p.y-A.s*sst(-.7f,.5f,p.y)};}
  // hueso esponjoso: celdas irregulares alargadas en el sentido del hueso, separadas por trabéculas
  static vf hueco(V3 p){vf x=p.x*9.5f+noise(p.x*4.f,p.y*4.f)*1.6f+p.y*.8f,y=p.y*6.6f+noise(p.x*4.f+9.f,p.y*4.f)*1.6f-p.x*.6f;vf ix=vfloor(x),iy=vfloor(y),fx=x-ix,fy=y-iy;vi a=toi(ix),b=toi(iy);vf f1=F(9),f2=F(9);for(int j=-1;j<2;j++)for(int i=-1;i<2;i++){vi h=hashi(a+i,b+j);vf dx=(float)i+h2f(h)-fx,dy=(float)j+h2f(hashi(h,h+7))-fy;vf d=vsqrt(dx*dx+dy*dy);vi m=d<f1;f2=m?f1:vmin(f2,d);f1=vmin(f1,d);}return sst(.10f,.30f,f2-f1+(noise(p.x*30.f,p.y*30.f)-.5f)*.10f);}
  vf hondo(V3 p)const{Cap c=capas(p);vf b=vmin(c.mb,c.fb);vf h=hueco(p)*sst(-.055f,-.13f,b)*.034f;vf ten=vabs(vsin((p.x+.06f*vsin(c.ty*1.3f))*46.f))*.010f;vi te=(c.ca>.13f)&(b>.02f);h=te?ten:h;vf fa=sst(-1.95f,-2.10f,p.x)*(1.f-vabs(noise(p.x*2.6f,c.ty*2.6f)-.5f)*2.f);h=h+fa*.030f*(b>.02f?F(1):F(0));return h;}
  vf mol(V3 p)const{vf d=len(p-v(mc))-mR;if(!any(d<.05f))return d+.05f;d=F(9);for(int i=0;i<nm;i++){if(ma[i]<=0)continue;float an=azar(i,8)*6.28f+T*(1.1f+azar(i,9))*(i%2?1:-1),e=azar(i,7)*1.2f-.6f;f3 u{std::cos(an)*std::cos(e),std::sin(an)*std::cos(e),std::sin(e)};float r=mr*ma[i];V3 q=p-v(mo[i]);d=vmin(d,len(q)-r);d=vmin(d,vmin(len(q-v(u*(r*1.45f))),len(q+v(u*(r*1.45f))))-r*.84f);}return d;}
  vf burb(V3 p)const{if(bub<=.001f)return F(9);vf e=elip(p-v3(bx,A.s*.5f-.02f,bz),.50f*bub,.40f*bub,.33f*bub);float m=.016f+.10f*(1-std::min(1.f,bub*1.1f));return smax(smax(e,F(m)-A.metaC(p),.05f),F(m)-A.falC(p),.05f);}
  vf dd(V3 p,vf&id)const{id=F(0);vf cu=-p.z;vf d=smax(cu,-A.cav(p),.012f);d=vmax(d,elip(v3(p.x+.72f,F(0),p.z),2.42f,9.f,2.6f));if(any(vabs(p.z)<.12f)){vf h=hondo(p);d=vabs(p.z)<.12f?d+h*sst(.12f,.05f,vabs(p.z)):d;}
    if(bub>.001f)cual(d,id,burb(p),1);if(nm)cual(d,id,mol(p),2);return d;}
  vf dd0(V3 p)const{vf d=-A.cav(p);if(bub>.001f)d=vmin(d,burb(p));return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  vf ds(V3 p)const{vf d=smax(-p.z,-A.cav(p),.012f);if(bub>.001f)d=vmin(d,burb(p));return d;}
  vf vidrio(V3 p)const{return vmax(-(p.z-.012f),A.cav(p)-.004f);}
  V3 pasaVidrio(V3 c,V3 p,V3 n,V3 rd,vf gr,vf fr,vf nv,vf sp)const{V3 rf=rd-n*(2.f*dot(n,rd));{vf t=F(.004f);for(int i=0;i<18;i++){vf dx=dd0(p+rd*t);t=t+vmax(dx,.0015f)*(dx>.002f?F(.95f):F(0));}gr=vmin(t,F(1.6f));}vf on=noise3(v3(p.x*3.f+T*.25f,p.y*3.f,F(T*.3f)));V3 t=v3(vexp(-gr*.10f),vexp(-gr*.22f),vexp(-gr*.95f));V3 k=c*t*1.05f+rgb(.80f,.62f,.24f)*((1.f-vexp(-gr*2.6f))*(.52f+.40f*on))*F(1.f-.45f*presion);k=k*mix(rgb(1,1,1),rgb(.62f,.78f,1.05f),F(presion*.75f));if(malla>0)k=mix(k,k*rgb(.25f,.45f,.75f)+rgb(.004f,.012f,.030f),F(malla));return k*F(liq)+c*F(1-liq)+reflejo(rf)*(fr*.6f+.02f)+rgb(1,1,1)*(sp*.25f)+rgb(.55f,.45f,.2f)*(fr*.10f);}
  static vf red(vf x,vf y,float n,float g){vf a=vabs(fract(x*n)-.5f),b=vabs(fract(y*n)-.5f);return vmax(sst(.5f-g,.5f,a),sst(.5f-g,.5f,b));}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);Cap c=capas(p);vf b=vmin(c.mb,c.fb);vf g=gran(p*1.6f),fi=noise(p.x*60.f,c.ty*5.f),fv=noise(p.x*70.f+c.ty*1.5f,c.ty*3.f);
    // tejido de fondo: músculo y tejido blando
    V3 col=mix(rgb(.36f,.105f,.085f),rgb(.56f,.21f,.16f),fv);col=mix(col,mix(rgb(.66f,.44f,.31f),rgb(.82f,.62f,.42f),noise(p.x*7.f,c.ty*4.f)*.6f+fv*.4f),sst(-.5f,.5f,c.ty));
    // palma (izquierda): placa volar, tendones flexores, grasa, piel · dorso (derecha): tendón extensor delgado, piel
    vf x=p.x;V3 ten=mix(rgb(.62f,.60f,.55f),rgb(.86f,.84f,.77f),fv);
    vf y0=c.ty;vf pv=sst(.02f,-.02f,vabs(x+1.235f)-.10f)*sst(.45f,-.25f,vabs(y0+.15f)-.70f);col=mixc(col,mix(rgb(.60f,.55f,.50f),rgb(.76f,.71f,.64f),fi),pv);
    vf tf=sst(.02f,-.02f,vabs(x+1.60f+.10f*vsin(y0*.55f+.8f))-.215f);col=mixc(col,ten,tf);col=mixc(col,rgb(.34f,.16f,.13f),sst(.018f,.004f,vabs(x+1.60f+.10f*vsin(y0*.55f+.8f)-.02f))*.8f*tf);
    vf lo=1.f-vabs(noise(x*2.6f,y0*2.6f)-.5f)*2.f;V3 gra=mix(rgb(.78f,.50f,.16f),rgb(.92f,.70f,.32f),1.f-lo*lo);gra=gra*(.80f+.30f*noise(x*9.f,y0*9.f));vf bg=x+1.94f+.08f*vsin(y0*2.1f);col=mixc(col,gra,sst(.02f,-.02f,bg));
    vf te=sst(.015f,-.015f,vabs(x-1.215f-.03f*vsin(y0*.8f))-.075f);col=mixc(col,ten,te);col=mixc(col,gra,sst(1.33f,1.36f,x));
    vf bo=elip(v3(x+.72f,F(0),F(0)),2.42f,9.f,2.6f);V3 pi_=mix(rgb(.66f,.36f,.27f),rgb(.74f,.45f,.35f),fi);col=mixc(col,pi_,sst(-.20f,-.17f,bo+.03f*noise(y0*7.f,x)));col=mixc(col,rgb(.50f,.27f,.18f),sst(-.055f,-.035f,bo));
    // cápsula fibrosa y membrana sinovial
    vf cp=c.ca-.0f;V3 fc=mix(rgb(.60f,.50f,.46f),rgb(.86f,.78f,.72f),noise(vatan2(p.y+.3f,x)*3.f+cp*4.f,cp*70.f));col=mixc(col,fc,sst(.155f,.125f,cp));col=mixc(col,rgb(.74f,.25f,.22f),sst(.040f,.028f,cp));
    // periostio, hueso compacto, hueso esponjoso con médula
    vf hu=hueco(p);V3 es=mix(rgb(.86f,.77f,.60f),rgb(.46f,.13f,.07f),hu*.80f);es=es*(.88f+.2f*g);V3 co=mix(rgb(.80f,.73f,.58f),rgb(.92f,.87f,.74f),fv);
    vf gc=.050f+.10f*sst(.8f,2.2f,vabs(p.y+.2f));V3 ho=mix(co,es,sst(0.f,-.03f,b+gc));col=mixc(col,ho,sst(.006f,-.006f,b));
    // cartílago: azulado, liso
    vi enc=(vmin(c.mc,c.fc)<.004f)&(b>-.004f)&(c.ca<.10f);V3 car=mix(rgb(.56f,.70f,.80f),rgb(.74f,.85f,.92f),noise(p.x*5.f,p.y*5.f));col=sel(enc,car,col);
    Mat m=mate(col,.42f,.040f,.16f);m.rug=enc?F(.22f):sst(1.0f,.0f,b*0.f+hu)*.10f+.36f;
    // paredes de la cavidad (detrás de la cara del corte)
    vf w1=A.metaC(p),w2=A.falC(p),w3=vabs(A.caps(p));V3 in=mix(rgb(.70f,.26f,.22f),rgb(.84f,.42f,.35f),noise3(p*9.f));vi cart=vmin(w1,w2)<w3;in=sel(cart,car*1.05f,in);{vf ho=sst(-.02f,.18f,p.z);in=mix(in,rgb(.60f,.46f,.27f),ho*.85f);}vi de=(p.z>.030f)&(A.cav(p)<.030f);m.a=sel(de,in,m.a);m.rug=de?(cart?F(.18f):F(.30f)):m.rug;m.sss=de?F(.35f):m.sss;{vf ho=sst(-.02f,.18f,p.z);m.a=sel(de,m.a*(1.f-.80f*ho),m.a);m.ce=rgb(.60f,.45f,.24f);m.emi=de?ho*.85f:F(0);}
    if(malla>0){V3 k=rgb(.012f,.030f,.060f);vf l=red(p.x+T*0.f,p.y,9.f,.035f);vi cb=(b<.0f);vf b2=sst(.02f,.0f,vabs(vmin(c.mc,c.fc)));k=k+rgb(.02f,.10f,.17f)*l+rgb(.35f,.9f,1.3f)*(b2*.55f*sst(.05f,.02f,p.z));k=mix(k,k*1.6f,cb?F(1):F(0));m.a=mix(m.a,k*.7f,F(malla));m.ce=mix(m.ce*m.emi,k*.8f,F(malla));m.emi=F(1);m.rug=mix(m.rug,F(.6f),F(malla));}
    // burbuja: hueco de gas en el líquido, oscuro en medio y brillante en la orilla
    vf nv=sat(-dot(n,rd));vf ri=vexp(vlog(vmax(1.f-nv,1e-4f))*2.2f);Mat u=mate(rgb(.018f,.026f,.034f),.06f,.10f);u.ce=rgb(.60f,.95f,1.15f)*(ri*.95f)+rgb(.020f,.040f,.055f);u.emi=F(1);if(malla>0){vf an=vatan2(p.y-A.s*.5f,p.x-bx),z=p.z;vf l=red(p.x*.8f,p.y*.8f,14.f,.05f);u.ce=u.ce+rgb(1.6f,1.0f,.25f)*(l*malla*.75f);(void)an;(void)z;}m=elige(id==1.f,u,m);
    Mat o=mate(rgb(.95f,.62f,.20f),.25f,.05f,.2f);{vf cen=F(9);for(int i=0;i<nm;i++)if(ma[i]>0)cen=vmin(cen,len(p-v(mo[i]))-mr*ma[i]*1.004f);o.a=sel(cen<.0035f,rgb(.012f,.013f,.016f),rgb(.86f,.10f,.05f));}o.ce=o.a;o.emi=F(.22f);m=elige(id==2.f,o,m);return m;}
  V3 fondo(V3 d)const{return mix(rgb(.010f,.016f,.030f),rgb(.030f,.045f,.075f),sat(d.y+.5f));}
  V3 reflejo(V3 r)const{V3 c=mix(rgb(.03f,.04f,.06f),rgb(.12f,.16f,.22f),sst(-.4f,.8f,r.y));vf ve=sst(.50f,.12f,vabs(r.x+.45f))*sst(.1f,.4f,r.y)*sst(.95f,.6f,r.y);return c+rgb(1.7f,1.75f,1.8f)*ve;}
};
// imagen de resonancia (recreación de la fig. 3 del estudio): x −2.75…2.75, y −3.4…3.4 cm; hueco 0…1
static V3 mri(vf x,vf y,float s,float hue,float t){Art A;A.s=s;
  vf nx=(noise(x*9.f,y*9.f)-.5f)*.022f,ny=(noise(x*9.f+40.f,y*9.f)-.5f)*.022f;V3 p=v3(x+nx,y+ny,F(0));vf mb=A.metaB(p),fb=A.falB(p),ca=A.caps(p);vf ty=p.y-s*sst(-.7f,.5f,p.y);const float e=.05f;
  // contorno del dedo: palma a la izquierda con cojinete de grasa; dorso delgado a la derecha
  vf izq=-1.62f-.62f*sst(1.9f,.2f,ty)*sst(-4.2f,-1.f,ty)-.12f*vsin(ty*1.1f),der=1.42f+.10f*sst(0.f,-2.f,ty);vf den=vmax(izq-p.x,p.x-der);
  vf g=F(.020f);g=mix(g,F(.115f)+.05f*noise(p.x*4.f,p.y*2.f),sst(e,-e,den));g=mix(g,F(.26f),sst(.05f,.0f,vabs(den+.07f))*.8f);
  vf fx=p.x-(izq+.42f);vf gr=sst(.21f,.12f,vabs(fx))*sst(1.55f,1.25f,ty);g=mix(g,.62f+.42f*noise(p.x*8.f,p.y*4.5f)-.45f*sst(.62f,.78f,noise(p.x*7.f+9.f,p.y*3.f)),gr);
  vf tf=sst(.16f,.10f,vabs(p.x+1.17f+.05f*vsin(ty)));g=mix(g,F(.035f),tf*(1.f-gr));g=mix(g,F(.20f),sst(.07f,.02f,ca)*.7f);
  g=mix(g,F(.018f),sst(.075f,.035f,mb));g=mix(g,.27f+.12f*noise(p.x*3.f,p.y*3.f)+.05f*noise(p.x*11.f,p.y*11.f),sst(-.035f,-.075f,mb));g=mix(g,F(.018f),sst(.075f,.035f,fb));vf ff=.92f-.42f*sst(.9f,2.4f,ty)+.10f*noise(p.x*4.f,p.y*3.f)-.16f*sst(.10f,.0f,vabs(p.y-s-.28f-.10f*vsin(p.x*2.f)));g=mix(g,ff,sst(-.035f,-.075f,fb));
  if(hue>0){vf h=elip(p-v3(.02f,s*.5f-.03f,0),.50f,.16f+s*.35f,1.f);vf fu=vmax(-A.metaC(p),-A.falC(p));h=vmax(h,fu-.02f);g=mix(g,F(.004f),sst(.045f,-.03f,h)*hue);}
  g=g+(noise(x*17.f+std::floor(t*3.2f)*5.1f,y*17.f)-.5f)*.055f;g=vmax(g,.004f);return v3(g*.96f,g*1.0f,g*1.04f);}
