#include "letras.h"
#include "../comun/plat.h"
#include <ft2build.h>
#include FT_FREETYPE_H
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <dirent.h>
#ifdef __vita__
#include <psp2/pvf.h>
#endif
namespace letras {
static const size_t MAX=2u<<20;           // guia comun: hasta 2 MB por letra
struct Ar{ std::string ruta,nom; };
static std::vector<Ar>& lista(){ static std::vector<Ar> v; static bool ya=false; if(ya) return v; ya=true;
    for(auto& d:{plat::guardado("fuentes"),plat::recurso("fuentes")}) if(DIR* q=opendir(d.c_str())){ while(dirent* e=readdir(q)){ std::string n=e->d_name; if(n.size()<5) continue; std::string x=n.substr(n.size()-4); for(auto& c:x) if(c>='A'&&c<='Z') c+=32; if(x!=".ttf") continue; std::string m=n.substr(0,n.size()-4); std::replace(m.begin(),m.end(),'_',' '); bool esta=false; for(auto& z:v) esta|=z.nom==m; if(!esta) v.push_back({d+"/"+n,m}); } closedir(q); }   // si se repite el nombre, gana la del usuario
    std::sort(v.begin(),v.end(),[](const Ar& a,const Ar& b){ return a.nom<b.nom; }); return v; }
static int act=0; static FT_Library ft=nullptr; static FT_Face cara=nullptr; static std::vector<uint8_t> datos;
int total(){ return 5+(int)lista().size(); }
std::string nombre(int n){ static const char* S[]={"Original","Sistema negrita","Sistema normal","Sistema estrecha","Sistema con remates"}; if(n<0||n>=total()) n=0; return n<5?S[n]:lista()[n-5].nom; }
int cual(){ return act; }
#ifdef __vita__
static ScePvfLibId lib=nullptr; static ScePvfFontId pvf=nullptr;
static ScePvfPointer pide(ScePvfPointer,ScePvfU32 n){ return malloc(n); } static ScePvfPointer repide(ScePvfPointer,ScePvfPointer p,ScePvfU32 n){ return realloc(p,n); } static void suelta(ScePvfPointer,ScePvfPointer p){ free(p); }
static bool abrePvf(int n){ ScePvfError e=0; if(!lib){ static ScePvfInitRec z{}; z.maxNumFonts=2; z.allocFunc=pide; z.reallocFunc=repide; z.freeFunc=suelta; lib=scePvfNewLib(&z,&e); if(!lib||e){ plat::registro("[letra] scePvf no arranca (%08x)\n",(unsigned)e); lib=nullptr; return false; } scePvfSetEM(lib,72); scePvfSetResolution(lib,72,72); }
    ScePvfFontStyleInfo s{}; s.languageCode=SCE_PVF_LANGUAGE_LATIN; s.familyCode=n==4?SCE_PVF_FAMILY_SERIF:SCE_PVF_FAMILY_SANSERIF; s.style=n==1?SCE_PVF_STYLE_BOLD:n==3?SCE_PVF_STYLE_NARROW:SCE_PVF_STYLE_REGULAR; int i=scePvfFindOptimumFont(lib,&s,&e); if(e||i<0){ plat::registro("[letra] el sistema no tiene la %d (%08x)\n",n,(unsigned)e); return false; } pvf=scePvfOpen(lib,i,SCE_PVF_FILEBASEDSTREAM,&e); if(!pvf||e){ plat::registro("[letra] no se abre la %d (%08x)\n",n,(unsigned)e); pvf=nullptr; return false; } return true; }
#endif
static void cierra(){ if(cara) FT_Done_Face(cara); cara=nullptr; datos.clear(); datos.shrink_to_fit();
#ifdef __vita__
    if(pvf) scePvfClose(pvf); pvf=nullptr;
#endif
}
bool elige(int n){ if(n<0||n>=total()) n=0; if(n==act) return true; cierra(); act=0; if(!n) return true;
    if(n<5){
#ifdef __vita__
        if(!abrePvf(n)) return false; act=n; if(!alto(20)){ cierra(); act=0; return false; } return true;
#else
        return false;
#endif
    }
    auto& a=lista()[n-5]; FILE* f=fopen(a.ruta.c_str(),"rb"); if(!f) return false; fseek(f,0,SEEK_END); long t=ftell(f); rewind(f); bool ok=t>0&&(size_t)t<=MAX; if(ok){ datos.resize((size_t)t); ok=fread(datos.data(),1,datos.size(),f)==datos.size(); } fclose(f); if(ok&&!ft) ok=FT_Init_FreeType(&ft)==0;
    if(!ok||FT_New_Memory_Face(ft,datos.data(),(FT_Long)datos.size(),0,&cara)){ plat::registro("[letra] %s no vale\n",a.nom.c_str()); cara=nullptr; cierra(); return false; } act=n; if(!alto(20)){ cierra(); act=0; return false; } plat::registro("[letra] %d: %s\n",n,a.nom.c_str()); return true; }
static bool pon(double t){
#ifdef __vita__
    if(pvf) return scePvfSetCharSize(pvf,(float)t,(float)t)==0;
#endif
    return cara&&FT_Set_Char_Size(cara,0,(FT_F26Dot6)std::lround(t*64),72,72)==0; }
bool alto(double px){ if(!act||!pon(200)) return false; Rasgo r; if(!glifo('H',r)||r.h<8) return false; return pon(std::max(2.,px*200/r.h)); }
bool glifo(int cp,Rasgo& r){ r=Rasgo();
#ifdef __vita__
    if(pvf){ if(cp>0xffff||!scePvfIsElement(pvf,(ScePvfCharCode)cp)) return false; ScePvfCharInfo c{}; if(scePvfGetCharInfo(pvf,(ScePvfCharCode)cp,&c)) return false; r.av=c.glyphMetrics.horizontalAdvance64/64.; r.w=(int)c.bitmapWidth; r.h=(int)c.bitmapHeight; r.izq=c.bitmapLeft; r.arr=c.bitmapTop; if(r.w<1||r.h<1){ r.w=r.h=0; return true; } if(r.w>1000||r.h>1000) return false; r.px.assign((size_t)r.w*r.h,0); ScePvfUserImageBufferRec b{}; b.pixelFormat=SCE_PVF_USERIMAGE_DIRECT8; b.xPos64=-c.glyphMetrics.horizontalBearingX64; b.yPos64=c.glyphMetrics.horizontalBearingY64; b.rect.width=(ScePvfU16)r.w; b.rect.height=(ScePvfU16)r.h; b.bytesPerLine=(ScePvfU16)r.w; b.buffer=r.px.data(); return scePvfGetCharGlyphImage(pvf,(ScePvfCharCode)cp,&b)==0; }
#endif
    if(!cara) return false; unsigned i=FT_Get_Char_Index(cara,(FT_ULong)cp); if(!i||FT_Load_Glyph(cara,i,FT_LOAD_RENDER|FT_LOAD_NO_HINTING)) return false; auto* g=cara->glyph; auto& b=g->bitmap; if(b.pixel_mode!=FT_PIXEL_MODE_GRAY&&b.width) return false; r.av=g->linearHoriAdvance/65536.; r.w=(int)b.width; r.h=(int)b.rows; r.izq=g->bitmap_left; r.arr=g->bitmap_top; r.px.resize((size_t)r.w*r.h); for(int y=0;y<r.h;y++) std::copy(b.buffer+(ptrdiff_t)y*b.pitch,b.buffer+(ptrdiff_t)y*b.pitch+r.w,r.px.begin()+(size_t)y*r.w); return true; }
}
