#pragma once
// Dirección de las escenas 1–3: qué pasa y dónde está la cámara en cada segundo (t = segundo del video)
static void esc_cocina(Buf&B,float t,Cam&c){Cocina e;bool fin=t>50;
  if(!fin){e.rot=.03f+.80f*ss(-.35f,3.2f,t)+.12f*ss(3.2f,6.5f,t);e.rotJ=ss(4.55f,6.3f,t)*.95f;float k=ss(3.55f,5.15f,t);c=mira(mx(f3{.15f,1.95f,-5.75f+.13f*t},f3{1.55f,1.75f,-4.9f},k),mx(f3{.03f,.72f,0},f3{1.45f,.60f,.1f},k),mx(35.f,36.f,k),mx(5.7f,4.6f,k),.0080f);}
  else{float k=ss(65.2f,68.4f,t);e.rot=1.02f;e.rotJ=1.f;e.resto=ss(65.5f,69.2f,t);c=mira(mx(f3{.55f,1.95f,-6.3f},f3{.95f,5.2f,-7.6f},k),mx(f3{.62f,.62f,0},f3{.85f,.15f,2.6f},k),mx(38.f,46.f,k),mx(6.f,9.0f,k),mx(.0075f,.0035f,k));}
  traza(B,e,c);dof(B,c);}
static void esc_hoja(Buf&B,float t,Cam&c){Hoja e;e.les=mx(.0f,1.f,ss(7.7f,9.5f,t));e.giro=PI*ss(9.05f,10.0f,t);e.pelo=ss(9.5f,10.5f,t);float a=ss(6.4f,8.9f,t),b=ei(9.9f,11.55f,t);f3 m=mx(f3{0,.35f,0},f3{.05f,1.05f,0},a);float gx=std::cos(e.giro);f3 l={LES[0].x*gx+.02f,LES[0].y+.02f,-.02f};m=mx(m,l+f3{.14f,.10f,0},ss(9.6f,11.0f,t));float D=mx(7.6f,4.6f,a);D=D*std::pow(.10f,b);c=mira(f3{m.x*.8f+.25f*(1-b),m.y-.28f*D*(1-.6f*b),-D},m,36,0,mx(.007f,.004f,b));traza(B,e,c);dof(B,c);}
static void esc_pelusa(Buf&B,float t,Cam&c){Pelusa e;e.fase=mx(.35f,2.2f,lin(11.05f,14.3f,t));float k=ss(11.2f,14.6f,t);float s=ss(14.45f,15.35f,t);
  f3 p0=f3{.62f,1.72f,.20f};{float a=.3f;p0=f3{p0.x*std::cos(-a)-p0.z*std::sin(-a),p0.y,p0.z*std::cos(-a)+p0.x*std::sin(-a)};} (void)p0;
  c=mira(mx(f3{-.7f,1.5f,-4.3f},f3{.35f,2.55f,-3.25f},k)+f3{0,0,.5f*s},mx(f3{0,2.05f,.3f},f3{.18f,3.62f,.1f},k),40,0,.0075f);BARpx=1.f/c.foco/c.tv*HT*.5f;BARa=ss(11.9f,12.3f,t)*(1-ss(14.6f,14.9f,t));
  if(t>14.3f){e.heroe=1;float q=lin(14.35f,15.4f,t);e.hp=f3{.50f,2.62f,-.62f}+f3{-.30f*q,-.10f*q-.35f*q*q,-.75f*q};e.hd=nrm(f3{std::sin(2.2f*q+.5f),-.75f+.9f*q,.25f});e.hp=e.hp-e.hd*.15f;} traza(B,e,c);dof(B,c);}
static void esc_bosque(Buf&B,float t,Cam&c){Pelusa e;e.bosque=true;e.luz.niebla=.030f;float k=ss(21.3f,24.6f,t);c=mira(mx(f3{0,3.6f,-3.4f},f3{0,13.5f,-13.f},k),mx(f3{0,2.7f,.8f},f3{0,1.0f,5.5f},k),40,0,mx(.007f,.0022f,k));BARpx=2.f/c.foco/c.tv*HT*.5f;BARa=ss(22.45f,22.8f,t)*(1-ss(23.9f,24.2f,t));traza(B,e,c);dof(B,c);}
