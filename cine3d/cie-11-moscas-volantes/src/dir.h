#pragma once
#include "ojo.h"
#include "mundos.h"
// Dirección: qué pasa y dónde está la cámara en cada segundo (t = segundo del video)
static const f3 OJOS{0,1.62f,0};
static f3 hacia(float y,float p){return f3{std::sin(y)*std::cos(p),std::sin(p),std::cos(y)*std::cos(p)};}
static float ppr(const Cam&c){return HT*.5f/c.tv;}
// lo que ve la persona: el mundo se mueve con la mirada y las manchitas la siguen con retraso
static void vista(Buf&B,Cam&c,const Mir*m,int n,float t,float t0,float fz,float ap=.0012f,int extra=0,float ex=0){static thread_local Jardin e;float y,p;mirada(m,n,t,y,p);y+=.006f*std::sin(t*.9f);p+=.005f*std::sin(t*.7f+1);c=mira(OJOS,OJOS+hacia(y,p),62,4.f,ap);traza3(B,e,c);dof(B,c);Res a=atras(m,n,t,t0);manchitas(B,t,a,fz,ppr(c),extra,ex);}
static const Mir M1[]={{0,-.30f,.47f},{.50f,-.12f,.53f},{1.55f,.12f,.47f},{2.75f,-.06f,.56f},{3.8f,-.10f,.54f}};
static void esc_cielo(Buf&B,float t,Cam&c){vista(B,c,M1,5,t,-.6f,1.6f);}
// desde el fondo del ojo hacia afuera: la pupila es la ventana
static void dentro(Buf&B,Cam&c,float t,float k,float des){static thread_local Globo e;e=Globo();e.zc=-9;e.tejido=false;e.lente=false;e.gelv=0;e.hayVidrio=false;e.adentro=e.ventana=true;e.gm=.62f;e.pup=.62f;e.cerca=.04f;e.eps=.0025f;e.nm=9;e.luz.L={.05f,1,.02f};e.luz.c={1.9f,1.7f,1.4f};e.luz.cielo={.55f,.33f,.22f};e.luz.suelo={.75f,.36f,.20f};e.luz.lsom=3;e.luz.contra={1.3f,1.4f,1.5f};e.luz.cL={0,1,0};e.gf=.05f*std::sin(t*1.1f);
  float y=mx(2.30f,-2.50f,k);f3 C{.10f*k,y,.20f*k};c=mira(C,C+f3{.06f*std::sin(t*.8f)*k,1,.04f*k+.0001f},mx(62,84,k),2.2f,.0025f);(void)des;traza3(B,e,c);dof(B,c);}
static void esc_dentro(Buf&B,float t,Cam&c){dentro(B,c,t,ss(4.15f,6.1f,t),0);if(t<5.2f)manchitas(B,t,Res(),1.6f*(1-ss(4.3f,5.0f,t)),ppr(c));}
static float abre(float t,float t0){return 1-.98f*ss(t0,t0+.11f,t)*(1-ss(t0+.16f,t0+.40f,t));}
static void esc_ojo(Buf&B,float t,Cam&c){static thread_local Afuera e;e=Afuera();e.ab=abre(t,6.35f);e.pup=.62f-.17f*eo(6.6f,7.3f,t)+.012f*std::sin(t*5);float k=ss(6.0f,9.0f,t);f3 C=mx(f3{-1.0f,.9f,-13.2f},f3{.15f,.15f,-8.2f},k);c=mira(C,mx(f3{-.05f,.35f,1},f3{0,.05f,.8f},k),46,0,.0022f);c.foco=-C.z+.4f;traza3(B,e,c);pestanas(B,c,e);dof(B,c);}
static void corte(Buf&B,float t,Cam&c,Globo&e,f3 C,f3 A,float fov,float ray=0,float al=0,float foco=0){c=mira(C,A,fov,foco,.0016f);traza3(B,e,c);if(ray>0)rayos(B,c,e,ray,al);dof(B,c);}
static void esc_corte(Buf&B,float t,Cam&c){static thread_local Globo e;e=Globo();e.zc=mx(-1.55f,-.28f,ss(8.5f,9.8f,t));e.luz.L=nrm(mx(f3{-.32f,.80f,-.62f},f3{-.15f,.80f,-.72f},ss(9,12,t)));float k=ss(8.3f,12.4f,t);corte(B,t,c,e,mx(f3{2.6f,2.4f,-15.5f},f3{-.9f,.5f,-11.6f},k),mx(f3{0,.35f,0},f3{0,.55f,0},k),42);float al=ss(9.95f,10.2f,t)*(1-ss(12.0f,12.2f,t));if(al>0){static const float G[3][5]={{800,455,.80f,3.02f,0},{540,975,.0f,1.32f,0},{330,1120,-1.95f,-1.74f,.1f}};for(auto&g:G){float x,y,z;if(proy(c,{g[2],g[3],g[4]-.25f},x,y,z)){trazo(B,g[0]*U(),g[1]*U(),x,y,3.2f*U(),f3{.03f,.04f,.05f},al,0);mancha(B,x,y,7*U(),f3{1.2f,1.2f,1.2f}*al);}}}}
static void esc_fibras(Buf&B,float t,Cam&c){static thread_local Gel e;e=Gel();e.liq=ss(17.0f,20,t);e.nudo=ss(18.9f,20.8f,t);for(int i=0;i<7;i++){float r=(.55f+.75f*azar(i,31))*ss(17.0f+.25f*i,19.0f+.25f*i,t);e.bo.push_back({{(azar(i,32)-.5f)*5.6f+.1f*std::sin(t+i),(i-3)*1.75f+.12f*std::sin(t*.8f+i*2),1.4f+2.2f*azar(i,33)},r});}
  float k=lin(11.9f,21.6f,t);c=mira(f3{mx(-1.5f,1.2f,k),mx(1.1f,-.5f,k),mx(-7.4f,-6.3f,ss(0,1,k))},f3{mx(-.2f,.2f,k),mx(.4f,-.45f,k),1.f},58,7,.0009f);traza3(B,e,c);fibras(B,c,t,16.6f);motas(B,t,40,{.02f,.05f,.06f});}
static void esc_luz(Buf&B,float t,Cam&c){static thread_local Globo e;e=Globo();e.gf=.05f*std::sin(t*1.3f);e.nm=5;float k=ss(21.1f,24.3f,t);corte(B,t,c,e,mx(f3{.8f,1.6f,-13.4f},f3{.25f,-.4f,-8.6f},k),mx(f3{0,.6f,0},f3{0,-.75f,0},k),42,ss(21.5f,23.4f,t)+.001f,1.f);}
// pegado a la retina: arriba flota la hebra, abajo corre su sombra
static void esc_sombra(Buf&B,float t,Cam&c){static thread_local Globo e;e=Globo();e.adentro=true;e.tejido=false;e.hayVidrio=false;e.gelv=0;e.cerca=.08f;e.eps=.0018f;e.nm=9;e.luz.L={.0f,1,.06f};e.luz.c={2.3f,2.1f,1.8f};e.luz.cielo={.34f,.25f,.22f};e.luz.suelo={.20f,.08f,.05f};e.luz.lsom=1.7f;e.luz.pen=7;e.gf=.10f*std::sin((t-23.9f)*1.25f);e.lente=false;e.zc=-1.9f;e.luz.grosor=.05f;
  float k=ss(24.0f,27.4f,t),b=ss(25.6f,26.9f,t);f3 C=mx(f3{-1.05f,-.75f,-1.25f},f3{.60f,-.85f,-1.05f},k),A=mx(mx(f3{.10f,-1.95f,.55f},f3{.20f,-2.0f,.45f},k),f3{.45f,-2.30f,.30f},b);c=mira(C,A,50,0,.0035f);traza3(B,e,c);dof(B,c);}
static float girOjo(float t){return .42f*ss(27.95f,28.25f,t)-.80f*ss(28.75f,29.1f,t)+.38f*ss(29.6f,29.9f,t);}
static float girGel(float t){float x=0,v_=0,dt=1/200.f;for(float s=27.6f;s<t;s+=dt){v_+=(7.f*7.f*(girOjo(s)-x)-2*.20f*7.f*v_)*dt;x+=v_*dt;}return x;}
static void esc_mueve(Buf&B,float t,Cam&c){static thread_local Globo e;e=Globo();e.gir=girOjo(t);e.gf=girGel(t);e.nm=9;float k=ss(27.3f,30.2f,t);corte(B,t,c,e,mx(f3{-.7f,.8f,-12.6f},f3{.5f,.3f,-11.2f},k),f3{0,.05f,0},40);}
// ve al cielo, persigue una manchita, baja al seto y pasa a la pared blanca
static const Mir M2[]={{29.0f,-.10f,.62f},{30.15f,.10f,.655f},{30.85f,.29f,.69f},{31.5f,.42f,.72f},{32.5f,.26f,.66f},{33.75f,-.02f,.02f},{34.55f,-.14f,-.06f},{35.15f,1.10f,.20f},{36.6f,1.15f,.27f},{37.5f,1.11f,.25f}};
static void miraAro(Buf&B,float a){if(a<=0)return;float cx=WD*.5f,cy=HT*.5f,R=62*U();float x0=cx+R,y0=cy;for(int i=1;i<=48;i++){float an=i*2*PI/48;float x=cx+R*std::cos(an),y=cy+R*std::sin(an);trazo(B,x0,y0,x,y,3.0f*U(),f3{2.2f,1.6f,.35f},a,0);x0=x;y0=y;}for(int i=0;i<4;i++){float an=i*PI/2;trazo(B,cx+R*.72f*std::cos(an),cy+R*.72f*std::sin(an),cx+R*1.25f*std::cos(an),cy+R*1.25f*std::sin(an),3.0f*U(),f3{2.2f,1.6f,.35f},a,0);}}
static void esc_escapa(Buf&B,float t,Cam&c){vista(B,c,M2,10,t,29.2f,1.6f,.0008f);miraAro(B,.95f*ss(29.95f,30.2f,t)*(1-ss(31.9f,32.3f,t)));}
static void esc_celu(Buf&B,float t,Cam&c){static thread_local Celu e;e=Celu();e.to=ss(39.55f,39.9f,t)*(1-.6f*ss(40.1f,40.5f,t));e.ok=eo(39.88f,40.35f,t);float k=ss(38.1f,40.6f,t);c=mira(mx(f3{-2.2f,1.6f,-13.5f},f3{.6f,.3f,-10.6f},k),f3{.1f,mx(.35f,.5f,k),0},43,0,.0030f);traza3(B,e,c);dof(B,c);}
static void esc_gente(Buf&B,float t,Cam&c){static thread_local Gente e;for(int i=0;i<603;i++){float z=(i/21)*.030f,t0=44.35f+z*1.1f+.25f*azar(i,203);e.si[i]=SI[i]*ss(t0,t0+.22f,t);}
  {float o=1-.72f*ss(42.6f,44.4f,t);e.luz.c={1.5f*o,1.5f*o,1.6f*o};e.luz.cielo={.50f*o,.60f*o,.84f*o};}
  float k=ss(40.2f,43.6f,t),q=ss(43.4f,47.2f,t);f3 C=mx(f3{.55f,2.35f,-1.25f},f3{-1.5f,21.5f,-13.5f},k),A=mx(f3{.05f,1.25f,1.1f},f3{0,0,13.6f},k);C=C+f3{2.6f,1.2f,-.6f}*q;c=mira(C,A,mx(50,54,k),0,.0016f*(1-k));traza3(B,e,c);dof(B,c);}
static const Mir M3[]={{46.5f,.05f,.60f},{47.5f,.12f,.62f},{48.75f,-.05f,.66f},{50.1f,.03f,.62f},{51.4f,0,.63f}};
static void esc_alerta(Buf&B,float t,Cam&c){vista(B,c,M3,5,t,46.6f,1.05f,.0010f,72,lin(48.25f,49.55f,t));
  // destellos: arcos de luz en la orilla de la vista
  float D[4][3]={{49.98f,1,.0f},{50.24f,-1,.5f},{50.50f,1,-.45f},{50.86f,1,.35f}};for(auto&d:D){float q=t-d[0];if(q<0||q>.5f)continue;float a=std::min(1.f,q/.05f)*std::exp(-q*7.5f);float cx=WD*.5f,cy=HT*.5f;f3 p0{0,0,0};for(int i=0;i<=26;i++){float an=d[2]+(i/26.f-.5f)*1.5f;float r=WD*(.46f+.012f*std::sin(i*2.3f));f3 p{cx+d[1]*r*std::cos(an),cy+r*1.55f*std::sin(an),0};if(i){float w=std::sin(PI*i/26.f);trazo(B,p0.x,p0.y,p.x,p.y,(3+7*w)*U(),f3{3.2f,3.6f,4.6f},a*w,0,true);if(i%2)mancha(B,p.x,p.y,46*U()*w+4,f3{.55f,.65f,.95f}*(a*w));}p0=p;}}
  // sombra como cortina que baja de un lado
  float s=ss(50.95f,52.3f,t);if(s>0){
    #pragma omp parallel for
    for(int y=0;y<HT;y++)for(int x=0;x<WD;x++){float u=(x+.5f)/WD,w=(y+.5f)/HT;float bo=mx(-.25f,.56f,s)-.20f*(w-.35f)+.030f*std::sin(w*8+t*1.3f)+.014f*std::sin(w*19-t*1.7f);float a=1-ss(bo-.13f,bo+.05f,u);if(a<=0)continue;a*=.955f;float*q=B.at(x,y);float pl=.75f+.25f*std::sin((u-bo)*46+w*3);q[0]=q[0]*(1-a)+.030f*pl*a;q[1]=q[1]*(1-a)+.032f*pl*a;q[2]=q[2]*(1-a)+.042f*pl*a;}}}
static void esc_consulta(Buf&B,float t,Cam&c){static thread_local Consulta e;e=Consulta();e.mov=-.38f*ss(52.5f,53.6f,t);float k=ss(52.2f,55.2f,t);c=mira(mx(f3{10.6f,2.9f,-12.2f},f3{9.4f,1.9f,-11.6f},k),mx(f3{3.2f,-.9f,0},f3{3.15f,-.7f,0},k),41,0,.0014f);traza3(B,e,c);float al=ss(53.3f,53.7f,t);if(al>0){f3 o{2.33f+e.mov,.18f,-.62f},g{.92f,.09f,-.30f};for(int i=0;i<5;i++){f3 d{0,(i-2)*.050f,0};linea3(B,c,{o+d*1.4f,mx(o,g,.5f)+d*1.1f,g+d*.7f},.040f,.018f,f3{1.5f,1.35f,.85f},al*.45f,true);}float x,y,z;if(proy(c,g,x,y,z))mancha(B,x,y,.085f/z/c.tv*HT*.5f,f3{2.0f,1.8f,1.2f}*al,z*.96f);}dof(B,c);}
static const Mir M4[]={{54.6f,.10f,.64f},{55.75f,-.08f,.60f},{56.8f,.04f,.665f}};
static void esc_cielo2(Buf&B,float t,Cam&c){vista(B,c,M4,3,t,54.4f,1.25f);}
static void esc_dentro2(Buf&B,float t,Cam&c){dentro(B,c,t,ss(57.35f,59.2f,t),0);if(t<58.2f)manchitas(B,t,Res(),1.25f*(1-ss(57.5f,58.0f,t)),ppr(c));}
static void esc_final(Buf&B,float t,Cam&c){static thread_local Afuera e;e=Afuera();e.ab=abre(t,60.5f);e.pup=.44f+.01f*std::sin(t*4);float k=ss(58.7f,64.2f,t);f3 C=mx(f3{.1f,.1f,-5.4f},f3{.7f,.9f,-12.6f},k);c=mira(C,mx(f3{0,0,.5f},f3{0,.3f,1},k),46,0,.0022f);c.foco=-C.z+.4f;traza3(B,e,c);pestanas(B,c,e);dof(B,c);}
