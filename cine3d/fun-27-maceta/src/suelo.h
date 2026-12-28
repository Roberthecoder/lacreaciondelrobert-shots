#pragma once
#include "maceta.h"
// ================= BAJO LA TIERRA: corte de la maceta. 1 unidad = 1 mm; la superficie es y=0 y el corte mira hacia la cámara (z<0)
static inline float t1(vf a){return a[0];}
static Tie corte(vf x,vf y){return tierra(x*.30f+3.f,y*.30f+1.f);}
static float frente(float x,float y){Tie t=corte(F(x),F(y));return -t1(t.h)*3.0f;} // z del frente en ese punto
static float hojaZ(float x,float y){float a=(x+1.5f)/12.f,b=(y+11.6f+.30f*(x+1.5f))/7.6f;return a*a+b*b<1.f?-2.15f:9.f;} // sobre la hoja muerta, los hilos van encima
// hilos finos: igual que linea3 del motor, pero sin orilla oscura cuando miden menos de 2 pixeles
static void trazoF(Buf&b,float x0,float y0,float x1,float y1,float r,f3 col,float al,float z,bool suma=false){float dx=x1-x0,dy=y1-y0,l2=dx*dx+dy*dy+1e-6f;int X0=std::max(0,(int)(std::min(x0,x1)-r-2)),X1=std::min(WD-1,(int)(std::max(x0,x1)+r+2)),Y0=std::max(0,(int)(std::min(y0,y1)-r-2)),Y1=std::min(HT-1,(int)(std::max(y0,y1)+r+2));
  for(int y=Y0;y<=Y1;y++)for(int x=X0;x<=X1;x++){float px=x+.5f-x0,py=y+.5f-y0,h=std::min(1.f,std::max(0.f,(px*dx+py*dy)/l2));float ex=px-dx*h,ey=py-dy*h,d=std::sqrt(ex*ex+ey*ey);float a=std::min(1.f,std::max(0.f,r-d+.5f))*al;if(a<=0)continue;if(z>b.z[(size_t)y*WD+x]*1.01f)continue;float*q=b.at(x,y);float dr=std::min(1.f,d/r);float s=1-.40f*dr*dr;if(suma){q[0]+=col.x*a;q[1]+=col.y*a;q[2]+=col.z*a;}else{q[0]=q[0]*(1-a)+col.x*s*a;q[1]=q[1]*(1-a)+col.y*s*a;q[2]=q[2]*(1-a)+col.z*s*a;}}}
static void lineaF(Buf&B,const Cam&c,const std::vector<f3>&p,float r0,float r1,f3 col,float al,bool suma=false){for(size_t i=0;i+1<p.size();i++){float a,b,za,d,e,zb;if(!proy(c,p[i],a,b,za)||!proy(c,p[i+1],d,e,zb))continue;float k=(i+.5f)/(p.size()-1);float r=(r0+(r1-r0)*k)/(.5f*(za+zb))/c.tv*HT*.5f;float al2=al;if(r<.8f*U()){al2*=r/(.8f*U());r=.8f*U();}trazoF(B,a,b,d,e,r,col,al2,.5f*(za+zb),suma);}}
struct Hif{std::vector<f3> p;std::vector<float> t;float r;float des=0;};
// micelio: crece en abanico desde un punto, se ramifica y se junta (nunca sobre las raíces vivas)
static std::vector<Hif> teje(f3 o,float R,int n,int sem,float t0=0,bool sup=false){std::vector<Hif> H;struct P{f3 a;float an,t;int g;};std::vector<P> cola;for(int i=0;i<n;i++)cola.push_back({o,i*6.2831853f/n+azar(i,sem)*.5f,t0,0});
  for(size_t c=0;c<cola.size()&&H.size()<900;c++){P q=cola[c];Hif h;h.r=.052f*std::pow(.84f,q.g);f3 a=q.a;float an=q.an,t=q.t;int id=(int)c*7+sem*131;int N=18+(int)(16*azar(id,1));for(int i=0;i<N;i++){h.p.push_back(a);h.t.push_back(t);float d=std::hypot(a.x-o.x,a.y-o.y);if(d>R*(.75f+.4f*azar(id,77)))break;an+=(azar(id+i*13,2)-.5f)*.62f;float ra=std::atan2(a.y-o.y,a.x-o.x);if(d>R*.08f)an+=.06f*std::sin(ra-an);float pa=R*.017f*(.7f+.6f*azar(id+i,3));f3 b={a.x+pa*std::cos(an),a.y+pa*std::sin(an),0};if(b.y>-1.2f&&!sup)break;b.z=std::min(frente(b.x,b.y)-.12f-.35f*azar(id+i,4),hojaZ(b.x,b.y));if(i==0&&c<(size_t)n)h.p[0].z=b.z;t+=.017f*(.8f+.4f*azar(id,5));a=b;if(i>1&&azar(id+i*3,6)<.195f&&q.g<5)cola.push_back({a,an+(azar(id+i,7)<.5f?-1:1)*(.45f+.5f*azar(id+i,9)),t,q.g+1});}H.push_back(h);}
  return H;}
static void pintaHif(Buf&B,const Cam&c,const std::vector<Hif>&H,float k,f3 col,float al=.9f,float gr=1){for(auto&h:H){std::vector<f3> p;for(size_t i=0;i<h.p.size();i++){if(h.t[i]>k){if(i>0){float u=(k-h.t[i-1])/(h.t[i]-h.t[i-1]+1e-6f);if(u>0&&u<1)p.push_back(mx(h.p[i-1],h.p[i],u));}break;}p.push_back(h.p[i]);}if(p.size()>1)lineaF(B,c,p,h.r*gr,h.r*gr*.75f,col,al);}}
struct Gt{f3 p;float r;};
struct Suelo:Base{ std::vector<Hg> h; std::vector<HP> k; std::vector<Hj> secas; std::vector<Gt> got; float mic=0,hum=0,ver=1; Mano m; float bot=0; f3 bp{26,52,-6}; f3 cm{0,-12,0}; float cr=0;
  Suelo(){luz.L={-.45f,.72f,-.66f};luz.c={2.5f,2.25f,1.85f};luz.cielo={.27f,.32f,.36f};luz.suelo={.085f,.060f,.045f};luz.cL={.6f,.5f,.6f};luz.contra={.45f,.42f,.30f};luz.lsom=9.f;luz.pen=7;luz.grosor=1.6f;cerca=2.f;lejos=420;eps=.012f;paso=.80f;pasos=200;psom=22;}
  void pon(){k.clear();for(auto&x:h)k.push_back(forma(x.s));}
  // raíces vivas (blancas, gruesas) de la planta
  static vf raiz(V3 p){static const f3 R[3][4]={{{46,-7,1.5f},{26,-10,-2.2f},{27,-32,-2.f},{6,-52,-.5f}},{{-46,-24,1.f},{-28,-18,-2.4f},{-26,-40,-2.f},{-14,-62,0}},{{30,-20,-.9f},{38,-28,-1.6f},{34,-40,-1.f},{40,-60,0}}};vf d=F(99);static const f3 L[8]={{25,-15,-1.1f},{17,-11,-.9f},{22.5f,-26,-1.2f},{30,-31,-.8f},{-29,-26,-1.1f},{-21,-21,-.8f},{-25,-38,-1.2f},{-33,-45,-.8f}};for(int i=0;i<4;i++)d=vmin(d,cono(p,L[i*2],L[i*2+1],.38f,.20f));for(int i=0;i<3;i++){for(int j=0;j<7;j++){f3 a=bez(R[i][0],R[i][1],R[i][2],R[i][3],j/7.f),b=bez(R[i][0],R[i][1],R[i][2],R[i][3],(j+1)/7.f);d=vmin(d,cono(p,a,b,(i==2?.42f:.92f)-.045f*j,(i==2?.40f:.88f)-.045f*j));}}return d-(noise3(p*1.1f)-.5f)*.22f;}
  vf super(vf x,vf z)const{Tie t=tierra(x*.10f+1.f,z*.10f-3.f);return (t.h-.35f)*7.f+(noise(x*.9f,z*.9f)-.5f)*.9f;}
  vf dd(V3 p,vf&id,vf&sb)const{sb=F(0);id=F(0);vf fz;{Tie t=corte(p.x,p.y);fz=-t.h*3.0f;}vf su=super(p.x,p.z);vf d=smax((p.y-su)*.55f,(fz-p.z)*.50f,.35f);
    vf r=raiz(p);id=r<d?F(1):id;d=vmin(d,r);
    for(size_t i=0;i<secas.size();i++){HR o=hojaD(p*(1/2.f),*const_cast<Hj*>(&secas[i]),.10f);vf e=o.d*2.f;sb=e<d?F((float)i):sb;id=e<d?F(2):id;d=vmin(d,e);}
    for(size_t i=0;i<h.size();i++){vf o=hongo(p,h[i],k[i]);sb=o<d?F((float)i):sb;id=o<d?F(3):id;d=vmin(d,o);}
    for(auto&g:got){vf o=len(p-v(g.p))-g.r;id=o<d?F(4):id;d=vmin(d,o);}
    if(m.on){vf o=mano(p*(.1f),m)*10.f;id=o<d?F(5):id;d=vmin(d,o);}
    if(bot>0){V3 q=rz(p-v(bp),-.35f);vf bo=len(q-v3(16.f,-10.f,0))-46.f;if(any(bo<10.f)){vf a=smin(cono(q,{0,0,0},{7,0,0},3.4f,4.2f),caja(q-v3(15.f,1.f,0),11.f,5.f,5.f,2.5f),1.5f);vf ga=cono(q,{10.f,-4.f,0},{5.f,-15.f,0},2.0f,1.5f);vf cu=cono(q,{20.f,-3.f,0},{20.f,-12.f,0},5.2f,5.2f);vf cp=smin(cap(q,{20,-26,0},{20,-46,0},16.f),cu,6.f);vf o=vmin(vmin(a,ga),cp);sb=o<d?(a<vmin(ga,cp)?F(0):ga<cp?F(1):F(2)):sb;id=o<d?F(6):id;d=vmin(d,o);}else d=vmin(d,bo);}
    return d;}
  vf d(V3 p)const{vf i,s;return dd(p,i,s);} vf df(V3 p)const{vf i,s;return dd(p,i,s)-(i<.5f?(noise3(p*2.2f)-.5f)*.16f:F(0));}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id,sb;dd(p,id,sb);vf su=super(p.x,p.z);vi cara=(n.z<-.35f)&(p.y<su-.25f);Tie a=corte(p.x,p.y),b=tierra(p.x*.10f+1.f,p.z*.10f-3.f);vf hu=sat(F(hum)*1.6f-(-p.y)*.022f+(noise(p.x*.25f,p.y*.25f)-.5f)*.5f*hum)*(hum>0?F(1):F(0));Mat M=elige(cara,matTierra(p.x*.30f+3.f,p.y*.30f+1.f,a,hu,p.z*.3f),matTierra(p.x*.10f+1.f,p.z*.10f-3.f,b,hu,p.y*.1f,.045f));M.a=M.a*1.25f;
    if(mic>0){vf rr=vsqrt((p.x-cm.x)*(p.x-cm.x)+(p.y-cm.y)*(p.y-cm.y));vf mi=sst(cr,cr*.35f,rr+(fbm(p.x*.35f,p.y*.35f,3)-.5f)*cr*.9f)*sst(.36f,.66f,fbm(p.x*.6f+5.f,p.y*.6f,3)+.05f)*mic;M.a=mixc(M.a,rgb(.60f,.58f,.41f)*(.7f+.5f*noise3(p*3.f)),mi*.62f);M.rug=mix(M.rug,F(.95f),mi);}
    if(any((id>.5f)&(id<1.5f)))M=elige((id>.5f)&(id<1.5f),mate(mix(rgb(.52f,.42f,.27f),rgb(.74f,.66f,.48f),fbm(p.x*1.2f,p.y*.5f,3)),.55f,.045f,.45f),M);
    vi e=(id>1.5f)&(id<2.5f);if(any(e))for(size_t i=0;i<secas.size();i++){vi q=e&(vabs(sb-(float)i)<.5f);if(any(q))M=elige(q,matHoja(p*(1/2.f),n,rd,secas[i],F(secas[i].come*.45f)*sst(.35f,.6f,noise(p.x*.8f,p.y*.8f))),M);}
    e=(id>2.5f)&(id<3.5f);if(any(e))for(size_t i=0;i<h.size();i++){vi q=e&(vabs(sb-(float)i)<.5f);if(any(q))M=elige(q,matHongo(p,n,rd,h[i],k[i]),M);}
    vf nv=sat(-dot(n,rd));vf fr=vexp(vlog(vmax(1.f-nv,1e-4f))*2.f);e=(id>3.5f)&(id<4.5f);if(any(e)){Mat g=mate(mix(rgb(.050f,.046f,.036f),rgb(.17f,.155f,.12f),sst(.5f,-.8f,n.y)),.04f,.10f,.35f);g.emi=fr*.75f;g.ce=rgb(.72f,.76f,.74f);M=elige(e,g,M);}
    e=(id>4.5f)&(id<5.5f);if(any(e))M=elige(e,matMano(p*(.1f),m),M);
    e=id>5.5f;if(any(e))M=elige(e,mate(sel(sb<.5f,rgb(.62f,.60f,.56f),sel(sb<1.5f,rgb(.62f,.60f,.56f),rgb(.10f,.27f,.50f))),.30f,.045f,.2f),M);
    return M;}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f+4.f,r.y*3.f,3);return mix(rgb(.050f,.040f,.032f),rgb(.20f,.19f,.15f),sat(sst(-.3f,.5f,r.y)*.8f+n*.35f-.1f));}
};
