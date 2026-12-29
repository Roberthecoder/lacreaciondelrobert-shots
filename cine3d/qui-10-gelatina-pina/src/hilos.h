#pragma once
#include "com.h"
// ---- HILOS: muchas cadenas de proteína como cápsulas, con esferas de poda en dos niveles (pieza reutilizable)
struct Hilos{ std::vector<f3> p; std::vector<float> r; std::vector<int> id; std::vector<char> rompe; // rompe[i]: no hay unión entre i e i+1
  struct G{int a,b;f3 c;float R;}; std::vector<G> g,s;
  void limpia(){p.clear();r.clear();id.clear();rompe.clear();}
  void mete(f3 q,float ra,int k,bool fin=false){p.push_back(q);r.push_back(ra);id.push_back(k);rompe.push_back(fin);}
  void agrupa(){g.clear();s.clear();int n=p.size();auto esf=[&](int a,int b){f3 lo=p[a],hi=p[a];for(int i=a;i<b;i++){lo={std::min(lo.x,p[i].x),std::min(lo.y,p[i].y),std::min(lo.z,p[i].z)};hi={std::max(hi.x,p[i].x),std::max(hi.y,p[i].y),std::max(hi.z,p[i].z)};}f3 c=(lo+hi)*.5f;float R=0;for(int i=a;i<b;i++){f3 d=p[i]-c;R=std::max(R,std::sqrt(dot(d,d))+r[i]);}return G{a,b,c,R};};
    for(int i=0;i<n;){int b=i;while(b<n-1&&b-i<7&&!rompe[b])b++;g.push_back(esf(i,b+1));i=(b<n-1&&!rompe[b]&&b>i)?b:b+1;}
    for(size_t i=0;i<g.size();i+=6){size_t e=std::min(g.size(),i+6);f3 c{0,0,0};for(size_t j=i;j<e;j++)c=c+g[j].c*(1.f/(e-i));float R=0;for(size_t j=i;j<e;j++){f3 d=g[j].c-c;R=std::max(R,std::sqrt(dot(d,d))+g[j].R);}s.push_back({(int)i,(int)e,c,R});}}
  vf dist(V3 q,vf d,vf&k,float base)const{vf ub=d;static thread_local std::vector<vf> bs;bs.resize(s.size());for(size_t i=0;i<s.size();i++){vf l=len(q-v(s[i].c));bs[i]=l-s[i].R;ub=vmin(ub,l+s[i].R);}
    for(size_t i=0;i<s.size();i++){if(!any(bs[i]<vmin(d,ub)))continue;for(int j=s[i].a;j<s[i].b;j++){const G&h=g[j];vf bo=len(q-v(h.c))-h.R;if(!any(bo<vmin(d,ub)))continue;if(h.b-h.a==1){vf x=len(q-v(p[h.a]))-r[h.a];cual(d,k,x,base+id[h.a]);}for(int m=h.a;m<h.b-1;m++){vf x=cono(q,p[m],p[m+1],r[m],r[m+1]);cual(d,k,x,base+id[m]);}}}return d;}};
static inline f3 roE(f3 q,const Enz&e){auto RY=[](f3 p,float a){float c=std::cos(a),s=std::sin(a);return f3{p.x*c-p.z*s,p.y,p.z*c+p.x*s};};auto RX=[](f3 p,float a){float c=std::cos(a),s=std::sin(a);return f3{p.x,p.y*c-p.z*s,p.z*c+p.y*s};};auto RZ=[](f3 p,float a){float c=std::cos(a),s=std::sin(a);return f3{p.x*c-p.y*s,p.y*c+p.x*s,p.z};};return e.c+RZ(RX(RY(q*e.s,e.gy),e.gx),e.gz);} // de local (Å) a mundo
static inline V3 cHil(vf k){vf m=k-3.f*vfloor(k/3.f);return sel(m<.5f,rgb(.86f,.085f,.055f),sel(m<1.5f,rgb(.95f,.27f,.10f),rgb(.80f,.12f,.24f)));} // gelatina: tres rojos
static Mat matHil(vf k,V3 n,V3 rd){vf nv=sat(-dot(n,rd));V3 c=cHil(k);Mat m=mate(c,.32f,.055f,.5f);m.emi=bor(nv,1.8f)*.55f+.05f;m.ce=mix(c,rgb(1.f,.62f,.45f),F(.55f));return m;}
static Mat matAgua(V3 n,V3 rd){vf nv=sat(-dot(n,rd));Mat m=mate(rgb(.035f,.20f,.42f),.08f,.06f,.5f);m.emi=bor(nv,1.6f)*.75f+.03f;m.ce=rgb(.30f,.75f,1.15f);return m;}
static f3 onda(int i,float s,float t,float sem){float a=azar(i,71)*6.28f+sem,b=azar(i,72)*6.28f,c=azar(i,73)*6.28f;return f3{std::sin(s*.31f+a+t*.55f)+.55f*std::sin(s*.73f+b-t*.4f),std::sin(s*.27f+b+t*.5f)+.55f*std::sin(s*.67f+c+t*.35f),std::sin(s*.29f+c-t*.45f)+.55f*std::sin(s*.71f+a+t*.3f)};}
// ---- RED DE GELATINA: cada cadena pasa por varias zonas de triple hélice (nudos) y el resto queda suelto
struct RedG{ struct Pt{f3 p;int j;float s;int cad;int pos;}; std::vector<Pt> q; std::vector<f3> nud; int ncad=0;
  RedG(){int k=0;struct J{f3 c,a,u,w;int libre=3;};std::vector<J> J_;for(int z=0;z<3;z++)for(int y=0;y<5;y++)for(int x=0;x<3;x++){J j;j.c={(x-1)*2.0f+(azar(k,1)-.5f)*1.1f+((y+z)&1?.5f:-.5f),(y-2)*1.95f+(azar(k,2)-.5f)*.9f,z*2.0f+(azar(k,3)-.5f)*1.0f};j.a=nrm(f3{azar(k,4)-.5f,(azar(k,5)-.5f)*1.5f+.12f,(azar(k,6)-.5f)*.6f});j.u=nrm(cruz(j.a,f3{.3f,.2f,1}));j.w=cruz(j.u,j.a);J_.push_back(j);nud.push_back(j.c);k++;}
    const float L=1.45f,rh=.115f;auto pt=[&](J&j,int sl,float s,int dir){float f=dir*(s-.5f)*7.6f+sl*2.0944f;return j.c+j.a*(dir*(s-.5f)*L)+(j.u*std::cos(f)+j.w*std::sin(f))*rh;};
    for(;;){int b=-1;for(size_t i=0;i<J_.size();i++)if(J_[i].libre>0&&(b<0||J_[i].libre>J_[b].libre))b=i;if(b<0)break;int cad=ncad++,pos=0;std::vector<int> vis;f3 pf{0,0,0},df{0,0,0};bool hay=false;for(int n=0;n<4&&b>=0;n++){J&j=J_[b];int sl=--j.libre;vis.push_back(b);int dir=1;if(hay)dir=dot(j.c-pf,j.a)>=0?1:-1;f3 ini=pt(j,sl,0,dir);f3 d0=j.a*(float)dir;
        if(hay){f3 dd=ini-pf;float D=std::sqrt(dot(dd,dd));int m=std::max(4,(int)(D/.13f));for(int i=1;i<m;i++){float t=(float)i/m;f3 h=bez(pf,pf+df*(.45f*D),ini-d0*(.45f*D),ini,t);f3 o=onda(cad*7+n,i*.8f,0,3)*(.13f*std::sin(PI*t));q.push_back({h+o,-1,t,cad,pos++});}}
        for(int i=0;i<=11;i++)q.push_back({pt(j,sl,i/11.f,dir),b,i/11.f,cad,pos++});pf=pt(j,sl,1,dir);df=d0;hay=true;
        int s=-1;float mejor=1e9;for(size_t i=0;i<J_.size();i++){if(J_[i].libre<=0||std::find(vis.begin(),vis.end(),(int)i)!=vis.end())continue;f3 e=J_[i].c-pf;float l=dot(e,e);if(l<mejor){mejor=l;s=i;}}b=mejor<14.f?s:-1;}}}
};
static const RedG&laRed(){static RedG r;return r;}
struct Red:Base{ Hilos h; std::vector<f3> agua; std::vector<float> ra; std::vector<Enz> e; float calor=0,abre=0; Hilos sue; bool conS=false;
  Red(){luz.L={-.55f,.75f,-.65f};luz.c={2.6f,2.55f,2.5f};luz.cielo={.20f,.28f,.42f};luz.suelo={.10f,.07f,.10f};luz.cL={.65f,.30f,.70f};luz.contra={.45f,.65f,1.05f};luz.lsom=3.2f;luz.pen=6;luz.grosor=.2f;cerca=.5f;lejos=26;eps=.010f;paso=.92f;pasos=110;psom=14;luz.niebla=.082f;}
  // k(j) = qué tan armado está el nudo j; corte(i) = segundo en que se corta después del punto i (o 1e9)
  template<class K,class C> void arma(float t,K&&k,C&&co){const RedG&R=laRed();h.limpia();int n=R.q.size();std::vector<float> kk(n),tc(n);for(int i=0;i<n;i++){kk[i]=R.q[i].j>=0?k(R.q[i].j):-1;tc[i]=co(i);}
    for(int i=0;i<n;i++)if(kk[i]<0){int a=i,b=i;while(R.q[a].j<0)a--;while(R.q[b].j<0)b++;kk[i]=mx(k(R.q[a].j),k(R.q[b].j),R.q[i].s);}
    int ini=0;for(int i=0;i<n;i++){bool fin=i==n-1||R.q[i+1].cad!=R.q[i].cad;bool roto=t>tc[i];if(fin||roto){float ta=ini>0&&R.q[ini-1].cad==R.q[ini].cad?tc[ini-1]:1e9f,tb=fin?1e9f:tc[i];int cad=R.q[i].cad;
        for(int m=ini;m<=i;m++){float s=kk[m];f3 p=R.q[m].p;f3 o=onda(cad,R.q[m].pos,t,0);p=p+o*((1-s)*.52f+.012f);float dt=std::max(0.f,t-std::min(ta,tb));if(dt>0){int z=ini*13+5;float w=1-std::exp(-1.1f*dt);f3 dir=nrm(f3{azar(z,1)-.5f,azar(z,2)-.62f,azar(z,3)-.35f});p=p+dir*(w*1.25f)+onda(z,(m-ini)*2.2f,t,1)*(.10f*w);}
          if(abre>0){f3 q0=R.q[(ini+i)/2].p-f3{0,0,1.2f};p=p+q0*abre+f3{0,0,abre*2.2f*azar(ini,97)};}h.mete(p,.052f,cad,m==i);}ini=i+1;}}h.agrupa();}
  void gotas(float t,float atr,float cae){agua.clear();ra.clear();for(int i=0;i<30;i++){f3 c={(azar(i,31)-.5f)*6.2f,(azar(i,32)-.5f)*9.6f,-.6f+azar(i,33)*4.6f};f3 o=onda(i+300,0,t*1.6f,0);f3 p=c+o*mx(.75f,.05f,atr);p.y-=cae*(1.2f+2.6f*azar(i,34));p.y=std::fmod(p.y+24.8f,9.6f)-5.2f;agua.push_back(p);ra.push_back(.13f+.13f*azar(i,35));}}
  vf dd(V3 p,vf&id)const{vf d=F(3);id=F(-1);for(size_t i=0;i<e.size();i++)cual(d,id,enz(p,e[i]),1000+i);for(size_t i=0;i<agua.size();i++)cual(d,id,len(p-v(agua[i]))-ra[i],900);d=h.dist(p,d,id,0);if(conS)d=sue.dist(p,d,id,500);return d;}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);Mat m=matHil(id,n,rd);if(conS){vf nv=sat(-dot(n,rd));Mat s=mate(rgb(.80f,.50f,.05f),.4f,.05f,.5f);s.emi=bor(nv,1.8f)*.35f;s.ce=rgb(1.f,.75f,.25f);m=elige((id>499.f)&(id<600.f),s,m);}m=elige((id>899.f)&(id<901.f),matAgua(n,rd),m);for(size_t i=0;i<e.size();i++)m=elige((id>999.5f+i)&(id<1000.5f+i),matE(p,n,rd,e[i],.6f),m);return m;}
  V3 fondo(V3 r)const{vf c=vexp(-(r.x*r.x*2.f+(r.y-.08f)*(r.y-.08f)*1.4f));vf n=fbm(r.x*3.f+T*.04f,r.y*3.f-T*.03f,3);V3 f=mix(rgb(.004f,.008f,.028f),rgb(.030f,.070f,.165f),sat(c*.9f+n*.4f-.12f));V3 q=mix(rgb(.020f,.006f,.010f),rgb(.20f,.050f,.045f),sat(c*.9f+n*.4f-.12f));return mix(f,q,F(calor));}
  V3 reflejo(V3 r)const{return fondo(r)*2.f+rgb(.2f,.25f,.3f)*sst(.2f,.8f,r.y);}
};
// ---- ENZIMA de cerca: la cadena entra a la hendidura y sale cortada; también se desarma con calor (cadena real de carbonos alfa)
struct EnzS:Base{ std::vector<Enz> e; Hilos h; float sitio=0,des=0; // des: 0 armada → 1 desarmada (la e[0])
  EnzS(){luz.L={-.55f,.75f,-.70f};luz.c={2.7f,2.6f,2.4f};luz.cielo={.30f,.32f,.34f};luz.suelo={.14f,.09f,.04f};luz.cL={.6f,.35f,.7f};luz.contra={.55f,.75f,1.0f};luz.lsom=6.5f;luz.pen=6;luz.grosor=.30f;cerca=.4f;lejos=34;eps=.030f;paso=.85f;pasos=150;psom=20;luz.niebla=.036f;}
  void cadena(float t){const Enz&E=e[0];int n=NCA;for(int i=0;i<n;i++){f3 a=roE({CA[i][0],CA[i][1],CA[i][2]},E);float u=(float)i/(n-1)-.5f;f3 L=E.c+f3{1.55f*std::sin(u*19.f)+.35f*std::sin(u*53.f+t),u*7.2f+.35f*std::cos(u*41.f+t*.8f),-.4f+1.1f*std::cos(u*23.f+.6f*t)+.3f*std::sin(u*61.f)};float k=ss(.15f+.35f*std::fabs(u),.62f+.38f*std::fabs(u)*2.f*.5f+.18f,des);h.mete(mx(a,L,k),.085f,500,i==n-1);}}
  vf en0(V3 p)const{vf x=enz(p,e[0]);return des>0?x+des*des*26.f*e[0].s:x;}
  vf dd(V3 p,vf&id)const{vf d=F(6);id=F(-1);if(des<.75f)cual(d,id,en0(p),1000);for(size_t i=1;i<e.size();i++)cual(d,id,enz(p,e[i]),1000+i);return h.dist(p,d,id,0);}
  vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));Mat m=matHil(id,n,rd);Mat s=mate(rgb(.84f,.50f,.04f),.36f,.05f,.5f);s.emi=bor(nv,1.8f)*.45f;s.ce=rgb(1.f,.75f,.25f);m=elige((id>499.f)&(id<600.f),s,m);for(size_t i=0;i<e.size();i++)m=elige((id>999.5f+i)&(id<1000.5f+i),matE(p,n,rd,e[i],i?.0f:sitio),m);return m;}
  V3 fondo(V3 r)const{vf n=fbm(r.x*3.f+T*.05f,r.y*3.f-T*.03f,3);vf c=vexp(-(r.x*r.x*2.f+(r.y-.10f)*(r.y-.10f)*1.5f));V3 a=mix(rgb(.006f,.012f,.030f),rgb(.050f,.105f,.190f),sat(c*.95f+n*.4f-.18f)),b=mix(rgb(.030f,.008f,.004f),rgb(.17f,.045f,.018f),sat(c*.95f+n*.4f-.18f));return mix(a,b,F(cal));} float cal=0;
  V3 reflejo(V3 r)const{return fondo(r)*1.6f+rgb(.25f,.24f,.22f)*sst(.2f,.8f,r.y);}
};
// ---- COLÁGENO: fibrillas con bandas al fondo; al frente una triple hélice que se abre en tres cadenas largas
struct Cola:Base{ Hilos h; float bandas=1;
  Cola(){luz.L={-.55f,.75f,-.70f};luz.c={2.7f,2.55f,2.3f};luz.cielo={.28f,.28f,.34f};luz.suelo={.14f,.08f,.07f};luz.cL={.6f,.35f,.7f};luz.contra={.6f,.6f,.9f};luz.lsom=4.f;luz.pen=6;luz.grosor=.25f;cerca=.4f;lejos=26;eps=.012f;paso=.85f;pasos=130;psom=16;luz.niebla=.052f;}
  void arma(float t,float ab){h.limpia();for(int k=0;k<3;k++)for(int i=0;i<110;i++){float y=(i-55)*.10f;float loc=ss(0,1,ab*2.2f-(5.5f-y)/11.f*1.2f);float a=y*2.6f+k*2.0944f+t*.25f;float R=.17f+loc*0;f3 p={R*std::cos(a),y,R*std::sin(a)};f3 L={(k-1)*1.02f+.26f*std::sin(y*1.25f+k*2+t*.7f)+.10f*std::sin(y*3.1f+k),y,.30f*std::cos(y*1.1f+k*1.7f+t*.6f)-.1f*k};h.mete(mx(p,L,loc),.115f,k,i==109);}h.agrupa();}
  // vecinas del mismo haz: triples hélices paralelas, a la misma escala que la de enfrente
  static V3 cel(V3 p,vf&ix){V3 q=rz(p-v3(0,0,2.6f),.10f);const float P=.74f;vf iz=clamp(vround(q.z/.66f),0,2);q.z=q.z-iz*.66f;q.x=q.x-(iz-2.f*vfloor(iz*.5f))*P*.5f;ix=clamp(vround(q.x/P),-6,6);q.x=q.x-ix*P;ix=ix+iz*17.f;return q;}
  vf fib(V3 p)const{vf ix;V3 q=cel(p,ix);vf an=vatan2(q.z,q.x);vf b=vcos((an-q.y*2.6f-ix*1.3f)*3.f);return (vsqrt(q.x*q.x+q.z*q.z)-.245f-b*.045f)*.78f;}
  vf dd(V3 p,vf&id)const{vf d=fib(p);id=F(900);return h.dist(p,d,id,0);} vf d(V3 p)const{vf i;return dd(p,i);} vf df(V3 p)const{return d(p);}
  Mat mat(V3 p,V3 n,V3 rd)const{vf id;dd(p,id);vf nv=sat(-dot(n,rd));vf ix;V3 q=cel(p,ix);vf an=vatan2(q.z,q.x);vf b=vcos((an-q.y*2.6f-ix*1.3f)*3.f)*.5f+.5f;Mat f=mate(mix(rgb(.12f,.030f,.035f),rgb(.46f,.17f,.14f),b),.45f,.05f,.4f);f.emi=bor(nv,2.2f)*.18f;f.ce=rgb(.9f,.45f,.4f);return elige(id>899.f,f,matHil(id,n,rd));}
  V3 fondo(V3 r)const{return suero(r);} V3 reflejo(V3 r)const{return suero(r)*2.f+rgb(.2f,.22f,.25f)*sst(.2f,.8f,r.y);}
};
