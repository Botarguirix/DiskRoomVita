// Letras a elegir en MODS: 0 la del juego, 1-4 las del sistema de la Vita, 5+ cada .ttf de fuentes/
#pragma once
#include <cstdint>
#include <string>
#include <vector>
namespace letras {
struct Rasgo{ int w=0,h=0,izq=0,arr=0; double av=0; std::vector<uint8_t> px; };   // px: opacidad; arr: de la linea base hacia arriba
int total(); std::string nombre(int n);
int cual(); bool elige(int n);          // false: esa letra no se puede usar aqui (queda la del juego)
bool alto(double px);                   // alto de una mayuscula, en pixeles
bool glifo(int cp,Rasgo& r);            // false: no trae ese signo
}
