// Escribe las partidas en otro hilo: 1 MiB en la tarjeta de la Vita pararia el juego varias imagenes
#include "plat.h"
#include <atomic>
#include <vector>
namespace plat {
struct Tarea{ std::string ruta,datos; };
static Cerrojo& mu(){ static Cerrojo c; return c; } static std::vector<Tarea> cola; static std::atomic<int> quedan{0}; static std::atomic<bool> mal{false};
static void escribe(){ for(;;){ Tarea t; bool hay=false; mu().lock(); if(!cola.empty()){ t=std::move(cola.front()); cola.erase(cola.begin()); hay=true; } mu().unlock(); if(!hay){ duerme(4); continue; } double a=segundos(); bool ok=ponArchivo(t.ruta,t.datos); if(!ok){ mal=true; registro("[guardado] no se pudo escribir %s\n",t.ruta.c_str()); } else if(segundos()-a>.1) registro("[guardado] %d KB en %.0f ms, en segundo plano\n",(int)(t.datos.size()>>10),(segundos()-a)*1000); quedan--; } }
void guardaAparte(const std::string& r,std::string d){ static bool ya=false; mu().lock(); quedan++; bool junto=false; for(auto& t:cola) if(t.ruta==r){ t.datos=std::move(d); junto=true; break; } if(junto) quedan--; else cola.push_back({r,std::move(d)}); mu().unlock(); if(!ya){ ya=true; hilo(escribe,2); } }
bool guardando(){ return quedan>0; } bool guardadoMal(){ return mal.exchange(false); }
void esperaGuardado(){ while(guardando()) duerme(2); }
}
