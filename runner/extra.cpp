#include "extra.h"
#include "gfx.h"
#include "jpg.h"
#include "letras.h"
#include <algorithm>
#include <cstring>
#include <map>
#include <set>
using namespace plat;
void letra(double x,double y,const std::string& s,double esc,uint32_t col,double alfa,int hal); double letraAncho(const std::string& s,double esc);
std::string leeJuego(const std::string& n,bool& ok); bool escribeJuego(const std::string& n,const std::string& t);
void cambiaLetra();
namespace extra {
// Nombres de reserva. Los oficiales salen del archivo de Steam del jugador, copiado tal cual: Steam/appcache/stats/UserGameStatsSchema_1229580.bin
struct Lg{ std::string id,nom,des; bool oculto; };
static std::vector<Lg> L=[]{ std::vector<Lg> v; for(int i=0;i<35;i++) v.push_back({"a"+std::to_string(i),"Logro "+std::to_string(i+1),"",false}); return v; }();
static std::set<std::string> ganados; static bool noGuarda=false;
static int rapido=1,recorte=0,panel=0,verFps=0,letraN=0,todasEstrellas=0,marcador60=0; static bool letraNo=false;   // panel trasero: 0 no 1 arriba 2 entero 3 delante
static uint32_t ult=0; static bool abierto=false,lista=false,suelta=false; static int cur=0,arriba=0; static double avisoT=0,msM=16.7; static std::vector<std::string> avisos;

static std::vector<std::string> trozos(const std::string& s,char c){ std::vector<std::string> r; size_t p=0; for(;;){ size_t q=s.find(c,p); r.push_back(s.substr(p,q==std::string::npos?q:q-p)); if(q==std::string::npos) return r; p=q+1; } }
static void guarda(){ if(noGuarda) return; char b[160]; snprintf(b,160,"panel=%d\nfps=%d\nrecorte=%d\nrapido=%d\nfont=%d\nestrellas=%d\nmarcador=%d\n",panel,verFps,recorte,rapido,letraN,todasEstrellas,marcador60); escribeJuego("mods.ini",b); }
static void guardaLogros(){ if(noGuarda) return; std::string t; for(auto& x:ganados) t+=x+"\n"; if(!escribeJuego("logros.txt",t)) registro("[logro] no se pudo guardar\n"); }
static void aplica(){ ponTactil(panel); }

// Archivo de logros de Steam: arbol de claves (0 rama, 1 texto, 2 numero, 8 fin). Se prefiere el texto en espanol; si no, en ingles
struct Nodo{ std::string k,v; int n=0; std::vector<Nodo> h; const Nodo* de(const char* c) const{ for(auto& x:h) if(x.k==c) return &x; return nullptr; } };
static bool arbol(const std::string& s,size_t& p,Nodo& o,int hondo){ auto cad=[&](std::string& r){ size_t q=s.find('\0',p); if(q==std::string::npos) return false; r=s.substr(p,q-p); p=q+1; return true; }; while(p<s.size()){ int t=(uint8_t)s[p++]; if(t==8) return true; Nodo x; if(!cad(x.k)) return false; if(t==0){ if(hondo>12||!arbol(s,p,x,hondo+1)) return false; } else if(t==1){ if(!cad(x.v)) return false; } else if(t==2){ if(p+4>s.size()) return false; memcpy(&x.n,&s[p],4); p+=4; } else if(t==7){ p+=8; } else return false; o.h.push_back(std::move(x)); } return hondo==0; }
static int deSteam(const std::string& s){ Nodo r; size_t p=0; if(!arbol(s,p,r,0)) registro("[extra] archivo de logros incompleto\n"); int n=0; auto txt=[](const Nodo* d){ if(!d) return std::string(); if(d->h.empty()) return d->v; for(auto k:{"spanish","latam","english"}) if(auto* x=d->de(k)) return x->v; return std::string(); };
    auto mira=[&](auto&& yo,const Nodo& z)->void{ auto* a=z.de("name"); auto* d=z.de("display"); if(a&&d&&!a->v.empty()) for(auto& l:L) if(l.id==a->v){ std::string q=txt(d->de("name")); if(q.empty()) continue; l.nom=q; l.des=txt(d->de("desc")); auto* o=d->de("hidden"); l.oculto=o&&(o->n||o->v=="1"); n++; } for(auto& x:z.h) yo(yo,x); }; mira(mira,r); return n; }
bool mitad(){ return rapido; }
bool marcadorLento(){ return !marcador60; }
bool pocasEstrellas(){ return !todasEstrellas; }
void iniciar(bool prueba){ noGuarda=prueba; bool ok; std::string t=leeJuego("logros.txt",ok); if(ok) for(auto& x:trozos(t,'\n')){ std::string s=x; while(!s.empty()&&s.back()<=32) s.pop_back(); if(!s.empty()) ganados.insert(s); }
    t=leeJuego("UserGameStatsSchema_1229580.bin",ok); if(ok) registro("[extra] %d nombres de logros de Steam\n",deSteam(t));
    t=leeJuego("mods.ini",ok); if(ok) for(auto& x:trozos(t,'\n')){ size_t q=x.find('='); if(q==std::string::npos) continue; std::string k=x.substr(0,q); int v=atoi(x.c_str()+q+1); if(k=="panel"&&v>=0&&v<4) panel=v; if(k=="fps") verFps=v==1; if(k=="recorte") recorte=v==1; if(k=="rapido") rapido=v==1; if(k=="estrellas") todasEstrellas=v==1; if(k=="marcador") marcador60=v==1; if(k=="font"&&v>=0&&v<100) letraN=v; } if(letraN>=letras::total()||!letras::elige(letraN)) letraN=0;
    aplica(); registro("[extra] %d de %d logros, panel %d\n",(int)ganados.size(),(int)L.size(),panel); }
bool logro(const std::string& id){ return ganados.count(id)>0; }
void gana(const std::string& id){ if(!ganados.insert(id).second) return; guardaLogros(); std::string n=id; for(auto& l:L) if(l.id==id) n=l.nom; avisos.push_back(n); registro("[logro] %s\n",id.c_str()); }

static const int OPC=9;
#ifdef SIN_RAPIDOS
static const int VIS=7; static int opcion(int i){ return i==6?8:i; }   // sin atajos no existen "Estrellas" ni "Marcador"
#else
static const int VIS=9; static int opcion(int i){ return i; }
#endif
static void toca(int v,int d){ const int o=opcion(v); if(o==0){ if(d==0){ lista=true; arriba=0; } return; } int s=d<0?-1:1; if(o==1) panel=(panel+s+4)%4; if(o==2) verFps=!verFps; if(o==3) recorte=!recorte; if(o==4) rapido=!rapido; if(o==5){ int N=letras::total(); letraN=(letraN+s+N)%N; letraNo=!letras::elige(letraN); cambiaLetra(); } if(o==6) todasEstrellas=!todasEstrellas; if(o==7) marcador60=!marcador60; if(o==8){ if(d==0) abierto=false; return; } aplica(); guarda(); }
bool paso(Mando& m,double ms){ static double rep=0; msM+=(std::min(ms,200.)-msM)*.05; if(!avisos.empty()){ avisoT+=ms/1000; if(avisoT>4){ avisos.erase(avisos.begin()); avisoT=0; } }
    if(!abierto){ if(suelta){ if(m.b) { m.b=m.pulsado=0; m.mb=0; return false; } suelta=false; } if((m.b&SELECT)&&(m.b&START)&&(m.pulsado&(SELECT|START))){ abierto=true; lista=false; cur=0; m.pulsado=0; ult=m.b; rep=0; return true; } return false; }
    uint32_t p=m.b&~ult; if(m.ly<-.6f) p|=0; uint32_t dir=m.b&(ARR|ABA|IZQ|DER); if(dir&&dir==(ult&(ARR|ABA|IZQ|DER))){ rep+=ms; if(rep>350){ p|=dir&(ARR|ABA); rep-=90; } } else rep=0; ult=m.b;
    if(lista){ int N=(int)L.size(),V=7; if(p&ARR) arriba--; if(p&ABA) arriba++; if(p&(IZQ|BOT_L)) arriba-=V; if(p&(DER|BOT_R)) arriba+=V; arriba=std::max(0,std::min(arriba,N-V)); if(p&(CIRC|CRUZ)){ lista=false; } }
    else{ if(p&ARR) cur=(cur+VIS-1)%VIS; if(p&ABA) cur=(cur+1)%VIS; if(p&IZQ) toca(cur,-1); if(p&DER) toca(cur,1); if(p&CRUZ) toca(cur,0); if((p&CIRC)||((p&(SELECT|START))&&(m.b&SELECT)&&(m.b&START))) abierto=false; }
    if(!abierto) suelta=true; m.b=m.pulsado=0; m.mb=0; return true; }

// Particulas que solo se mueven y se ven: con el recorte se quita una de cada dos
bool sobra(int o){ static std::vector<signed char> es; static unsigned n=0; if(!recorte||o<0) return false; if(es.empty()){ es.assign(R.D.obj.size(),0); for(size_t i=0;i<es.size();i++){ auto& x=R.D.obj[i].n; for(const char* n:{"SmokeS","SmokeM","SmokeL","SmokeBlackS","SmokeBlackM","DustFX","LeafFX","WallSpark","GoldSparkle","FootstepPuff"}) es[i]|=x==n; } } return o<(int)es.size()&&es[o]&&(++n&1); }

static void caja(float x,float y,float w,float h,uint32_t c,int al){ uint8_t r=c&255,g=c>>8&255,b=c>>16&255,a=(uint8_t)al; gfx::V v[6]={{x,y,0,0,0,r,g,b,a},{x+w,y,0,1,0,r,g,b,a},{x+w,y+h,0,1,1,r,g,b,a},{x,y,0,0,0,r,g,b,a},{x+w,y+h,0,1,1,r,g,b,a},{x,y+h,0,0,1,r,g,b,a}}; gfx::tri(-1,v,6); }
// Iconos oficiales (opcionales): logros/aN.jpg y aN_gris.jpg junto a los datos, tal como los reparte Steam. Sin ellos, la copa o el cuadro dibujados
static int icono(const std::string& id,bool si){ static std::map<std::string,int> t; const std::string n="logros/"+id+(si?"":"_gris")+".jpg"; auto q=t.find(n); if(q!=t.end()) return q->second;
    bool ok; const std::string s=leeJuego(n,ok); int w=0,h=0; std::vector<uint8_t> p; int tex=0; if(ok&&jpg::lee(s,w,h,p)) tex=gfx::nueva(w,h,p.data()); else if(ok) registro("[extra] no se pudo leer %s\n",n.c_str()); return t[n]=tex; }
static void imagen(int tex,float x,float y,float t){ gfx::V v[6]={{x,y,0,0,0,255,255,255,255},{x+t,y,0,1,0,255,255,255,255},{x+t,y+t,0,1,1,255,255,255,255},{x,y,0,0,0,255,255,255,255},{x+t,y+t,0,1,1,255,255,255,255},{x,y+t,0,0,1,255,255,255,255}}; gfx::tri(tex,v,6); }
static void marco(float x,float y,float w,float h){ caja(x,y,w,h,0x5046ff,255); caja(x+3,y+3,w-6,h-6,0x0a0a0a,245); }
static const uint32_t ORO=0x5046ff,CLARO=0xf0f0f0,GRIS=0x9a9a9a;   // rojo, blanco y gris del juego, en BGR
static void copa(float x,float y,float t){ float u=t/46; uint32_t c=0x20b8f0; caja(x,y,t,t,0x1a2226,255); caja(x+13*u,y+8*u,20*u,16*u,c,255); caja(x+8*u,y+10*u,5*u,8*u,c,255); caja(x+33*u,y+10*u,5*u,8*u,c,255); caja(x+20*u,y+24*u,6*u,8*u,c,255); caja(x+14*u,y+32*u,18*u,5*u,c,255); }
void dibuja(){ if(!abierto&&avisos.empty()&&!verFps) return; using namespace gfx; vaciar(); shader(-1); tocado(); E=Estado(); tocado(); float id[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}; matriz(2,id); orto(0,0,960,544);
    if(verFps){ char b[40]; snprintf(b,40,"%.0f FPS",msM>0?1000/msM:0); caja(4,4,(float)letraAncho(b,2)+16,30,0,170); letra(12,6,b,2,CLARO,1,0); }
    if(!avisos.empty()){ float w=std::max(460.f,(float)letraAncho(avisos[0],3)+108),x=(960-w)/2,y=12; if(avisoT<.3) y-=(float)(.3-avisoT)*340; if(avisoT>3.7) y-=(float)(avisoT-3.7)*340; marco(x,y,w,84); int ic=0; for(auto& l:L) if(l.nom==avisos[0]){ ic=icono(l.id,true); break; } if(ic) imagen(ic,x+14,y+14,56); else copa(x+14,y+14,56); letra(x+84,y+8,"¡Logro desbloqueado!",2,ORO,1,0); letra(x+84,y+38,avisos[0],3,CLARO,1,0); }
    if(abierto){ caja(0,0,960,544,0,150); marco(90,40,780,464); char b[120]; int N=(int)L.size(),g=0; for(auto& l:L) g+=ganados.count(l.id)>0;
        if(lista){ snprintf(b,120,"Logros: %d de %d",g,N); letra(480,54,b,3,ORO,1,1); for(int i=0;i<7&&arriba+i<N;i++){ auto& l=L[arriba+i]; bool si=ganados.count(l.id)>0; float y=104.f+i*52; if(const int ic=icono(l.id,si)) imagen(ic,108,y-2,40); else{ caja(118,y+4,20,20,si?ORO:0x404844,255); if(!si) caja(121,y+7,14,14,0x0a0a0a,255); } letra(156,y-4,l.oculto&&!si?"Logro oculto":l.nom,2.5,si?CLARO:GRIS,1,0); std::string d=l.oculto&&!si?"Sigue jugando para descubrirlo":l.des; if(letraAncho(d,2)<=680) letra(156,y+22,d,2,GRIS,1,0); else{ size_t c=d.rfind(' ',d.size()/2+6); if(c==std::string::npos) c=d.size()/2; letra(156,y+20,d.substr(0,c),1.5,GRIS,1,0); letra(156,y+34,d.substr(c+1),1.5,GRIS,1,0); } } caja(848,104,6,364,0x303632,255); caja(848,104+364.f*arriba/N,6,364.f*7/N,ORO,255); letra(480,472,"Arriba / abajo: mover     Círculo: volver",2,GRIS,1,1); }
        else{ static const char* P[]={"apagado","solo arriba","entero","pantalla de delante"}; letra(480,54,"MODS",4,ORO,1,1); snprintf(b,120,"Logros: %d de %d",g,N); std::string T[OPC]={b,std::string("Gatillos táctiles: ")+P[panel],std::string("Mostrar FPS: ")+(verFps?"sí":"no"),std::string("Partículas: ")+(recorte?"la mitad":"todas"),std::string("Si no llega a 60: ")+(rapido?"pintar a 30":"pintar todo"),"Letra: "+letras::nombre(letraN)+(letraNo&&letraN?" (no está)":""),std::string("Estrellas: ")+(todasEstrellas?"todas":"la mitad"),std::string("Marcador: ")+(marcador60?"a 60":"a 30"),"Volver al juego"};
            const char* A[OPC]={"Ver la lista de logros","Panel trasero: izquierda L2, derecha R2","Cuadros por segundo, arriba a la izquierda","Solo adornos: nunca discos, daño ni choques","El juego no va lento: solo se pintan menos imágenes","Para todo el juego. Más letras: .ttf en la carpeta fuentes","En las salas: la mitad va más ligero","A 30 va más ligero; el juego no cambia",""};
            for(int i=0;i<VIS;i++){ float y=120.f+i*34; if(i==cur) caja(112,y-5,736,33,0x282828,255); letra(136,y,T[opcion(i)],3,i==cur?ORO:CLARO,1,0); } letra(480,430,A[opcion(cur)],2,GRIS,1,1); letra(480,466,"Izq. / der.: cambiar    Cruz: elegir    Círculo: volver",1.75,GRIS,1,1); } }
    vaciar(); tocado(); }

void antes(){} void trasDibujo(const Mando&){}
}
