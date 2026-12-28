#pragma once
#include "nucleo.h"
// Shiitake (Lentinula edodes). Ref.: fotos ACES UNP-0027, iNaturalist, Wikimedia: sombrero café con mechones claros más densos hacia el borde,
// margen enrollado, láminas blancas apretadas, pie fibroso crema sin anillo, tantito descentrado. Origen: centro del sombrero a la altura del borde.
static float T=0;
static inline V3 mixc(V3 a,V3 b,vf k){return mix(a,b,sat(k));}
static inline V3 mx1(V3 a,V3 b,float t){return mix(a,b,F(t));}
static inline vf elipv(vf x,vf y,vf z,vf a,vf b){vf X=x/a,Y=y/b,Z=z/a;vf k0=vsqrt(X*X+Y*Y+Z*Z);vf x2=X/a,y2=Y/b,z2=Z/a;vf k1=vmax(vsqrt(x2*x2+y2*y2+z2*z2),1e-5f);return k0*(k0-1.f)/k1;}
static inline vf gran(V3 p,float f){vf a=noise3(p*f),b=noise3(p*(f*2.3f)),c=noise3(p*(f*4.7f));return sst(.22f,.80f,a*.34f+b*.38f+c*.28f);}
static inline f3 bez(f3 a,f3 b,f3 c,f3 d,float t){float u=1-t;return a*(u*u*u)+b*(3*u*u*t)+c*(3*u*t*t)+d*(t*t*t);}
static inline V3 madera(vf x,vf z,V3 c0,V3 c1){vf gx=x*9.f+fbm(x*2.2f,z*.55f,4)*7.f;vf ve=fbm(gx,z*.9f,4),fi=noise(x*90.f,z*3.5f);return mix(c0,c1,ve*.85f+fi*.22f);}
struct Shi{float ab=1,se=0,alto=.95f,cur=.10f;bool barato=false; // apertura (0 joven, 1 abierto), semilla, largo del pie
  V3 def(V3 q)const{vf n=noise3(q*1.35f+v3(se*3.1f,se*7.7f,1.3f))-.5f,m=noise3(q*2.9f+v3(se*5.f,2.f,se))-.5f;return v3(q.x+n*.13f+m*.04f,q.y+m*.05f+n*.05f,q.z-n*.10f+m*.05f);}
  vf fuera(V3 q)const{vf b=q.y>0.f?F(mx(.66f,.47f,ab)):F(mx(.42f,.25f,ab));vf r=vsqrt(q.x*q.x+q.z*q.z);vf y=q.y+.05f*vexp(-r*r*9.f)*(q.y>0.f?F(1):F(0));return elipv(q.x,y,q.z,F(1.f),b);}
  float rc()const{return mx(.60f,.83f,ab);}
  vf cav(V3 q)const{return elipv(q.x,q.y+.36f,q.z,F(rc()),F(.44f));} // techo de las láminas (donde empieza la carne)
  vf cav2(V3 q)const{return elipv(q.x,q.y+.40f,q.z,F(rc()-.045f),F(.335f));} // filo de las láminas
  f3 pb()const{return{.07f+cur,-.30f-alto,.05f};}
  vf pie(V3 q)const{f3 a={.05f,.0f,0},b=pb(),m=(a+b)*.5f+f3{-.05f,0,0};vf d=smin(cono(q,a,m,.185f,.170f),cono(q,m,b,.170f,.215f),.10f);d=smin(d,elip(q-v3(.05f,-.08f,0),.30f,.14f,.30f),.14f);d=smax(d,F(b.y-.02f)-q.y+noise3(q*7.f)*.06f,.03f);return d;}
  // distancia; id 0 sombrero 1 láminas 2 pie
  vf d(V3 p,vf&id)const{V3 q=def(p);vf o=fuera(q);vf c2=cav2(q);vf h=smax(o,-c2,.035f);vi g=(cav(q)<.0f)&(q.y<.10f);id=g?F(1):F(0);vf s=pie(p);id=s<h?F(2):id;return smin(h,s,.03f)*.86f;}
  vf surco(V3 q)const{vf an=vatan2(q.z,q.x),r=vsqrt(q.x*q.x+q.z*q.z);vf w=an*56.f+noise(r*5.f+se,an*2.f)*1.3f;vf a=vabs(vsin(w));vf c=vabs(vsin(w*2.f));return mix(a,c,sst(.42f,.55f,r));}
  // mechones del velo: triángulos claros que apuntan al borde, en anillos
  vf mech(V3 q,vf&al)const{vf an=vatan2(q.z,q.x),r=vsqrt(q.x*q.x+q.z*q.z);vf s=q.y>0.f?r:1.f+(-q.y)*1.2f;vf ac=F(0);al=F(0);
    vf wa=(noise(q.x*6.f+se,q.z*6.f+q.y*4.f)-.5f),wb=(noise(q.x*13.f+9.f,q.z*13.f+q.y*9.f)-.5f),hil=noise(an*60.f+wb*3.f,s*7.f)*.6f+noise(an*131.f,s*11.f)*.4f;
    for(int k=0;k<3;k++){float N=k==0?8.f:k==1?13.f:21.f;vf v=s*N+wa*1.3f+k*3.3f;vf i=vfloor(v),fv=v-i;vf c=vmax(vround((i-k*3.3f)*(k==0?3.0f:k==1?3.6f:4.2f)),4.f);vf u=(an/6.2831853f+.5f)*c+h2f(hashi(toi(i)+17*k,CERO+91))+wb*.16f;vf iu=vfloor(u),fu=u-iu;iu=iu-c*vfloor(iu/c);vi h=hashi(toi(iu)*13+7+k*101,toi(i)*29+3+(int)(se*50));vf a=h2f(h),b=h2f(h*5+7),e=h2f(h*11+3);
      vf pr=(sst(.22f,1.0f,s)*.50f+.03f)*(k==2?.8f:1.f);vf du=vabs(fu-.5f-(b-.5f)*.5f);vf la=.35f+.50f*e;vf an2=(.08f+.14f*b)*(1.f-fv/la*.92f);vf m=sst(.11f,-.07f,du-an2-(hil-.5f)*.26f)*sst(.0f,.16f,fv)*sst(1.f,.72f,fv/la)*(a<pr?F(1):F(0))*(q.y>-.18f?F(1):F(0));al=vmax(al,m*(1.f-fv*.4f));ac=vmax(ac,m*(.40f+.60f*e)*sst(-.1f,.75f,s));}
    vf fr=sst(.90f,1.06f,s)*sst(1.34f,1.12f,s)*sst(.44f,.66f,noise(an*34.f+wb*3.f,s*19.f+wa*5.f)*.6f+hil*.4f);ac=vmax(ac,fr*.75f);al=vmax(al,fr*.4f);return ac;}
  // detalle fino para la normal
  vf fino(V3 p,vf id)const{V3 q=def(p);vf x=F(0);if(any(id<.5f)){vf al;vf m=mech(q,al);(void)m;x=sel(id<.5f,v3(al*.013f+noise3(q*24.f)*.006f+noise3(q*7.f)*.012f,F(0),F(0)),v3(0,0,0)).x;}if(any((id>.5f)&(id<1.5f))){vf s=surco(q);x=(id>.5f)&(id<1.5f)?(s-1.f)*.045f:x;}if(any(id>1.5f)){vf an=vatan2(p.z,p.x);vf f=noise(an*9.f,p.y*2.6f)*.030f+noise(an*22.f,p.y*5.f)*.014f;x=id>1.5f?f:x;}return x;}
  Mat mat(V3 p,vf id,float coc=0)const{V3 q=def(p);vf r=vsqrt(q.x*q.x+q.z*q.z);vf n=fbm(q.x*2.6f+se,q.z*2.6f+q.y*2.f,4),f=noise3(q*30.f);vf al,m=mech(q,al);vf s=q.y>0.f?r:1.f-q.y*1.2f;
    V3 c=mix(rgb(.042f,.017f,.013f),rgb(.125f,.054f,.034f),n*.75f+s*.30f-.02f);c=c*(.80f+.38f*f);c=mixc(c,rgb(.26f,.150f,.092f),sst(.80f,1.12f,s)*.6f);V3 cm=mix(rgb(.52f,.36f,.235f),rgb(.78f,.66f,.51f),noise3(q*12.f));c=mixc(c,cm,m*.80f);
    V3 g=mix(rgb(.60f,.50f,.36f),rgb(.86f,.78f,.62f),surco(q));g=g*(.90f+.16f*n);
    vf y=(p.y+.30f)/(-alto);vf an=vatan2(p.z,p.x);vf fi=noise(an*13.f,p.y*2.6f);V3 t=mix(rgb(.76f,.63f,.47f),rgb(.50f,.32f,.19f),sst(.25f,1.f,y)*.75f+fi*.30f-.1f);t=t*(.80f+.35f*fi);
    Mat C=mate(c,.50f,.040f,.16f);C.rug=.46f+.22f*m;Mat G=mate(g,.62f,.035f,.55f),P=mate(t,.66f,.035f,.35f);(void)coc;return elige(id<.5f,C,elige(id<1.5f,G,P));}
  // corte (cara plana): carne blanca, láminas crema, piel café delgada, centro del pie más fibroso
  V3 corte(V3 p)const{V3 q=def(p);vf o=-fuera(q),cv=cav(q);vf s=pie(p);V3 c=mix(rgb(.60f,.52f,.39f),rgb(.72f,.66f,.54f),fbm(p.x*5.f+se,p.y*5.f,3));c=c*(.95f+.08f*noise(p.x*60.f,p.y*60.f));vf la=vabs(vsin(q.x*64.f+noise(q.x*9.f,q.y*3.f)*2.f));V3 g=mix(rgb(.40f,.28f,.16f),rgb(.64f,.52f,.34f),la);vi eg=(cv<0.f)&(s>.015f);c=sel(eg,g,c);c=mixc(c,rgb(.56f,.40f,.25f),sst(.030f,.0f,vabs(cv))*(s>.0f?F(.55f):F(0)));vf fi=noise(p.x*46.f,p.y*3.f);vi ep=(s<.0f)&(q.y<.02f);c=sel(ep,mix(rgb(.52f,.41f,.28f),rgb(.68f,.60f,.47f),fi),c);c=mixc(c,rgb(.16f,.065f,.035f),sst(.050f,.018f,o)*(cv>0.f?F(1):F(0))*(q.y>-.22f?F(1):F(.3f)));c=mixc(c,rgb(.52f,.34f,.20f),sst(.035f,.0f,-s)*(q.y<-.30f?F(.8f):F(0)));return c;}
};
