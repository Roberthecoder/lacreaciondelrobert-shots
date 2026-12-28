#pragma once
// «Ese hongo amarillo en tu maceta no está matando a tu planta: se come lo que ya está muerto»
static Hj muerta(float come){Hj s=hoja({-6.9f,.50f,-3.1f},{.86f,-.03f,-.34f},{.02f,1,-.20f},4.7f,3,-.06f,.14f);s.seca=true;s.come=come;return s;}
static void esc_gancho(Buf&B,float t,Cam&c){Maceta e;e.h=racimo();for(auto&x:e.h){float d=.05f*x.id;float g=eo(-.75f+d,1.5f+d,t);x.s*=mx(.40f,1.f,g);x.e*=mx(.72f,1.f,g);x.ix*=g;x.iz*=g;}e.pon();e.mic=mx(.75f,1.5f,ss(3.0f,5.8f,t));e.secas={muerta(ss(3.9f,5.8f,t)*.62f)};
  float k=ss(1.45f,3.1f,t),q=ss(3.25f,4.7f,t);f3 C=mx(mx(f3{-1.6f,7.4f,-19.f},f3{-3.6f,13.5f,-49.f},k),f3{-6.6f,10.0f,-17.0f},q),A=mx(mx(f3{.2f,3.0f,-4.8f},f3{.4f,8.0f,-1.f},k),f3{-2.7f,2.0f,-4.4f},q);
  c=mira(C+f3{.25f*t,0,.12f*t},A,mx(34.f,37.f,k),0,mx(.0045f,.0032f,k));traza(B,e,c);dof(B,c);}
