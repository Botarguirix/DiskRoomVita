// Lo que la consola pone en el sitio de Windows y Steam: la pausa de impacto y los records guardados. Es codigo del port.
// Los atajos de velocidad (atajos.cpp) rehacen funciones del juego y son opcionales: sin ellos se ejecuta el codigo original.
#include "vm.h"
#include "extra.h"
#include "../comun/plat.h"
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <cmath>
#include <map>
#include <algorithm>
#define A(i) a[(i)*dir]
#define ID(x) static const int i_##x=R.id(#x)
#define FN(x) static const Fn f_##x=fns()[#x]
static Val* m(Obj* o,int n){ int i=o->v.pos(n); return i<0?nullptr:&o->v.e[i].second; }
static inline void pon(Obj* o,int n,Val v){ o->v[n]=std::move(v); }
static Obj* meta(){ return R.porObj.size()<=141||R.porObj[141].size()!=1||!R.porObj[141][0]->viva||!R.porObj[141][0]->activa?nullptr:R.porObj[141][0]; }
double gPausa=0;
// Pausa de impacto: el juego se congela a proposito unas milesimas. El original da vueltas mirando el reloj; aqui se duerme.
static bool pausa(const Val&,Val* a,int n,int dir,Val& r){ ID(lag_mult); Val* k=m(R.global.obj(),i_lag_mult); if(n<1||!A(0).esNum()||!k||!k->esNum()) return false; double t=A(0).num()*k->num(); r=Val(); if(t>0&&t<5000&&!getenv("RM_HUELLA")){ plat::duerme((int)std::ceil(t)); gPausa+=std::ceil(t); } return t<5000; }
// Records de la consola. El recuadro del juego ensena las puntuaciones de Steam, que aqui no existen: se llena con los tiempos
// de este jugador (los 20 mejores de cada sala, modo y velocidad) y el del equipo del juego. No son atajos: cambian lo que se ve.
std::string leeJuego(const std::string& n,bool& ok);
namespace records {
struct T{ double t; std::string dia; int hab; };
static std::map<std::string,std::vector<T>> m_; static std::map<std::string,double> ultimo;
static void lee(){ static bool ya=false; if(ya) return; ya=true; bool ok; const std::string s=leeJuego("records.txt",ok); if(!ok) return;
    for(size_t i=0;i<s.size();){ size_t f=s.find('\n',i); if(f==std::string::npos) f=s.size(); const std::string l=s.substr(i,f-i); i=f+1; size_t a=l.find('\t'),b=a==std::string::npos?a:l.find('\t',a+1),c=b==std::string::npos?b:l.find('\t',b+1); if(c==std::string::npos) continue; m_[l.substr(0,a)].push_back({atof(l.c_str()+a+1),l.substr(b+1,c-b-1),atoi(l.c_str()+c+1)}); } }
static void guarda(){ std::string s; char z[64]; for(auto& q:m_) for(auto& t:q.second){ snprintf(z,sizeof z,"\t%.4f\t",t.t); s+=q.first+z+t.dia+"\t"+std::to_string(t.hab)+"\n"; } plat::guardaAparte(plat::partida("records.txt"),s); /* en otro hilo, como la partida: morir no espera */ }
static void pon_(const std::string& k,double t,int hab){ if(!(t>0)) return; time_t n=time(nullptr); char d[16]="--/--/--"; if(tm* h=localtime(&n)) strftime(d,sizeof d,"%d/%m/%y",h);
    auto& v=m_[k]; size_t i=0; while(i<v.size()&&v[i].t>=t) i++; v.insert(v.begin()+i,{t,d,hab}); if(v.size()>20) v.pop_back(); ultimo[k]=t; }
}
// El juego sube el MEJOR tiempo en cada muerte; el de este intento se lee del cronometro (objeto 142)
static bool sube(const Val& yo,Val* a,int n,int dir,Val& r){ if(n<3||A(0).t!=T_STR||!A(1).esNum()) return false; ID(time); records::lee(); Ctx c{yo,Val(),0}; auto l=R.de(Val(142),c); Val* t=l.empty()?nullptr:m(l[0],i_time); if(t&&t->arr()) t=t->arr()->v.empty()?nullptr:&t->arr()->v[0]; // time[equipo]; con un jugador, 0
    const std::string k=A(0).s(); const int hab=A(2).esNum()?(int)A(2).num():-1; const double mejor=A(1).num(); if(t&&t->esNum()) records::pon_(k,t->num(),hab);
    auto& v=records::m_[k]; if(mejor>0&&(v.empty()||v[0].t<mejor-1e-3)) records::pon_(k,mejor,hab); // un record de antes de que hubiera lista
    plat::registro("[records] %s: intento %.2f s, mejor %.2f s, %d en la lista\n",k.c_str(),t&&t->esNum()?t->num()/60:-1.0,mejor/60,(int)v.size()); records::guarda(); r=Val(); return true; }
static bool enLinea(const Val&,Val*,int,int,Val& r){ r=Val(true); return true; }
// Llena el recuadro de la sala (objeto 150), como hace el juego con la respuesta de Steam
static bool llena(const Val& yo,Val* a,int n,int dir,Val& r){ if(n<2||!A(0).esNum()||!A(1).esNum()) return false; ID(r_devtime); ID(devtimes); ID(globalslow); ID(devscore); ID(steam_name); ID(steam_score); ID(steam_rank); ID(steam_ability); ID(steam_rank_self); ID(scoremax); ID(page); ID(pages); ID(refresh); ID(score_get); ID(score_self);
    Obj* k=meta(); if(!k) return false; auto q=R.codN.find("gml_Script_scrGetScoreName"); if(q==R.codN.end()) return false;
    const int x=(int)A(0).num(),y=(int)A(1).num(); Val* dv=m(k,i_r_devtime); if(!dv||!dv->arr()||x<0||x>=(int)dv->arr()->v.size()) return false; const Val fila=dv->arr()->v[x]; if(!fila.arr()||y<0||y>=(int)fila.arr()->v.size()) return false; const Val dev=fila.arr()->v[y];
    Val* lento=m(k,i_globalslow); Val* con=m(k,i_devtimes); if(!lento||!lento->esNum()) return false;
    std::vector<Val> z={Val("normal"),A(0),A(1),Val(std::nearbyint(lento->num()*100))}; const Val nombre=R.correr(q->second,yo,Val(),z); if(nombre.t!=T_STR) return false;
    records::lee(); static const std::vector<records::T> nada; auto f=records::m_.find(nombre.s()); const auto& v=f==records::m_.end()?nada:f->second; auto u=records::ultimo.find(nombre.s());
    Val rotulo("DEV_TEAM"); auto lc=R.codN.find("gml_Script_loc"); if(lc!=R.codN.end()){ std::vector<Val> w={rotulo}; rotulo=R.correr(lc->second,yo,Val(),w); }
    std::vector<Val> nom,pun,ran,hab; double propio=1e33; bool falta=con&&con->si()&&std::fabs(lento->num()-1)<=1e-5&&dev.esNum()&&dev.num()>0; int puesto=1;
    auto equipo=[&]{ nom.push_back(rotulo); pun.push_back(dev); ran.push_back(Val(puesto-0.5)); hab.push_back(Val(0)); falta=false; };
    for(auto& t:v){ if(falta&&dev.num()>t.t) equipo(); if(u!=records::ultimo.end()&&propio>1e32&&std::fabs(t.t-u->second)<=1e-6) propio=puesto; nom.push_back(Val(t.dia)); pun.push_back(Val(t.t)); ran.push_back(Val(puesto)); hab.push_back(Val(t.hab)); puesto++; }
    if(falta) equipo();
    const int filas=(int)nom.size(); if(!filas){ nom.push_back(Val("")); pun.push_back(Val(0)); ran.push_back(Val(0)); hab.push_back(Val(-1)); } /* sala sin tiempos: el recuadro lee la primera fila aunque no haya ninguna */ Ctx c{yo,Val(),0}; auto l=R.de(Val(150),c);
    for(Obj* o:l){ pon(o,i_devscore,dev); pon(o,i_steam_name,hacerArr(nom)); pon(o,i_steam_score,hacerArr(pun)); pon(o,i_steam_rank,hacerArr(ran)); pon(o,i_steam_ability,hacerArr(hab)); pon(o,i_steam_rank_self,Val(propio)); pon(o,i_scoremax,Val(filas)); pon(o,i_page,Val(1)); pon(o,i_pages,Val(std::max(1,(filas+2)/4))); pon(o,i_refresh,Val(0)); pon(o,i_score_get,Val(0)); pon(o,i_score_self,Val(0)); }
    r=Val(); return true; }

// El juego solo da un logro si Steam esta activo, y aqui no lo esta (ni conviene decir que si: cambia records y menus). Se atiende la peticion en el port.
static bool logro_(const Val&,Val* a,int n,int dir,Val& r){ if(n<1) return false; const int k=A(0).esNum()?(int)A(0).num():A(0).t==T_STR?atoi(A(0).s().c_str()):-1; if(k>=0&&k<35) extra::gana("a"+std::to_string(k)); r=Val(); return true; }

static const struct{ const char* n; Atajo f; } TC[]={{"gml_Script_scrAchUnlock",logro_},{"gml_Script_scr_hitlag",pausa},{"gml_Script_scrUploadScore",sube},{"gml_Script_scrIsPlatformOnline",enLinea},{"gml_Script_scrScoreRefreshFriends",llena}};
bool esConsola(Atajo f){ for(auto& t:TC) if(t.f==f) return true; return false; }
#ifndef SIN_RAPIDOS
void ponRapidos(); bool atajoRapido(int cod,const Val& yo,Val* a,int n,int dir,Val& r);
#else
void finCompara(){} void huella(){}
#endif
void ponAtajos(){ R.ataj.assign(R.D.cod.size(),nullptr);
    for(auto& t:TC) for(size_t i=0;i<R.D.cod.size();i++) if(R.D.cod[i].n==t.n) R.ataj[i]=t.f;
#ifndef SIN_RAPIDOS
    ponRapidos();
#endif
}
bool atajo(int cod,const Val& yo,Val* a,int n,int dir,Val& r){
#ifndef SIN_RAPIDOS
    return atajoRapido(cod,yo,a,n,dir,r);
#else
    return R.ataj[cod](yo,a,n,dir,r);
#endif
}
