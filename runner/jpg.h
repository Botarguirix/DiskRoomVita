// Lector de JPEG "baseline" para los iconos de logros que Steam reparte como .jpg. Sin bibliotecas: se leen tal cual en la consola.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
namespace jpg {
inline bool lee(const std::string& s,int& W,int& H,std::vector<uint8_t>& rgba){
    struct Huf{ uint8_t n[17]={},v[256]={}; } hd[4],ha[4];
    struct Comp{ int id=0,h=1,v=1,q=0,td=0,ta=0,dc=0,pw=0; std::vector<uint8_t> p; } C[3];
    static const uint8_t Z[64]={0,1,8,16,9,2,3,10,17,24,32,25,18,11,4,5,12,19,26,33,40,48,41,34,27,20,13,6,7,14,21,28,35,42,49,56,57,50,43,36,29,22,15,23,30,37,44,51,58,59,52,45,38,31,39,46,53,60,61,54,47,55,62,63};
    uint16_t Q[4][64]={}; int nc=0,hmax=1,vmax=1,rst=0; const uint8_t* d=(const uint8_t*)s.data(); const size_t N=s.size(); size_t p=2; bool datos=false;
    if(N<4||d[0]!=0xFF||d[1]!=0xD8) return false;
    while(!datos&&p+4<=N){ if(d[p]!=0xFF) return false; const int m=d[p+1]; const size_t L=(size_t)d[p+2]<<8|d[p+3]; if(L<2||p+2+L>N) return false; size_t i=p+4; const size_t f=p+2+L;
        if(m==0xDB) while(i<f){ const int t=d[i++],g=t>>4?2:1; if((t&15)>3||i+64*g>f) return false; for(int k=0;k<64;k++,i+=g) Q[t&15][k]=g==2?d[i]<<8|d[i+1]:d[i]; }
        else if(m==0xC4) while(i<f){ const int t=d[i++]; if((t&15)>3||(t>>4)>1||i+16>f) return false; Huf& h=t>>4?ha[t&15]:hd[t&15]; int tot=0; for(int k=1;k<=16;k++){ h.n[k]=d[i++]; tot+=h.n[k]; } if(tot>256||i+tot>f) return false; memcpy(h.v,d+i,tot); i+=tot; }
        else if(m==0xC0||m==0xC1){ if(L<8||d[i]!=8) return false; H=d[i+1]<<8|d[i+2]; W=d[i+3]<<8|d[i+4]; nc=d[i+5]; if((nc!=1&&nc!=3)||W<1||H<1||W>1024||H>1024||L<8u+3*nc) return false;
            for(int k=0;k<nc;k++){ Comp& c=C[k]; c.id=d[i+6+3*k]; c.h=d[i+7+3*k]>>4; c.v=d[i+7+3*k]&15; c.q=d[i+8+3*k]; if(c.h<1||c.h>2||c.v<1||c.v>2||c.q>3) return false; if(nc==1) c.h=c.v=1; hmax=std::max(hmax,c.h); vmax=std::max(vmax,c.v); } }
        else if(m>=0xC2&&m<=0xCF&&m!=0xC8&&m!=0xCC) return false;   // progresivo u otros: no se leen
        else if(m==0xDD&&L>=4) rst=d[i]<<8|d[i+1];
        else if(m==0xDA){ if(!nc||L<3u+2*nc||d[i++]!=nc) return false; for(int k=0;k<nc;k++,i+=2){ Comp* c=nullptr; for(int j=0;j<nc;j++) if(C[j].id==d[i]) c=&C[j]; if(!c||(d[i+1]>>4)>3||(d[i+1]&15)>3) return false; c->td=d[i+1]>>4; c->ta=d[i+1]&15; } datos=true; }
        p=f; }
    if(!datos) return false;
    uint32_t bits=0; int hay=0;
    auto bit=[&]()->int{ if(!hay){ uint8_t b=0; if(p<N){ if(d[p]!=0xFF){ b=d[p++]; } else if(p+1<N&&d[p+1]==0){ b=0xFF; p+=2; } } bits=b; hay=8; } return bits>>--hay&1; };
    auto saca=[&](int n){ int v=0; while(n--) v=v<<1|bit(); return v; };
    auto huf=[&](const Huf& h){ int code=0,first=0,idx=0; for(int l=1;l<=16;l++){ code|=bit(); if(code-first<h.n[l]) return (int)h.v[(idx+code-first)&255]; idx+=h.n[l]; first=(first+h.n[l])<<1; code<<=1; } return -1; };
    auto signo=[&](int t){ int v=saca(t); return t&&v<1<<(t-1)?v-(1<<t)+1:v; };
    float co[8][8]; for(int x=0;x<8;x++) for(int u=0;u<8;u++) co[x][u]=(float)((u?0.5:0.353553390593)*std::cos((2*x+1)*u*3.14159265358979/16));
    const int mx=(W+8*hmax-1)/(8*hmax),my=(H+8*vmax-1)/(8*vmax);
    for(int k=0;k<nc;k++){ C[k].pw=mx*C[k].h*8; C[k].p.assign((size_t)C[k].pw*my*C[k].v*8,0); }
    for(int n=0;n<mx*my;n++){
        if(rst&&n&&n%rst==0){ hay=0; while(p+1<N&&!(d[p]==0xFF&&d[p+1]>=0xD0&&d[p+1]<=0xD7)) p++; p+=2; for(auto& c:C) c.dc=0; }
        for(int k=0;k<nc;k++){ Comp& c=C[k]; for(int by=0;by<c.v;by++) for(int bx=0;bx<c.h;bx++){
            float F[64]={}; int t=huf(hd[c.td]); if(t<0||t>15) return false; c.dc+=signo(t); F[0]=(float)c.dc*Q[c.q][0];
            for(int j=1;j<64;j++){ const int rs=huf(ha[c.ta]); if(rs<0) return false; const int r=rs>>4,l=rs&15; if(!l){ if(r!=15) break; j+=15; continue; } j+=r; if(j>63) return false; F[Z[j]]=(float)signo(l)*Q[c.q][j]; }
            float T[64]; for(int v=0;v<8;v++) for(int x=0;x<8;x++){ float z=0; for(int u=0;u<8;u++) z+=co[x][u]*F[v*8+u]; T[v*8+x]=z; }
            const int ox=((n%mx)*c.h+bx)*8,oy=((n/mx)*c.v+by)*8;
            for(int y=0;y<8;y++) for(int x=0;x<8;x++){ float z=128.5f; for(int v=0;v<8;v++) z+=co[y][v]*T[v*8+x]; c.p[(size_t)(oy+y)*c.pw+ox+x]=(uint8_t)std::min(255.f,std::max(0.f,z)); } } } }
    rgba.assign((size_t)W*H*4,255);
    for(int y=0;y<H;y++) for(int x=0;x<W;x++){ float v[3]={0,128,128}; for(int k=0;k<nc;k++){ const Comp& c=C[k]; v[k]=c.p[(size_t)(y*c.v/vmax)*c.pw+x*c.h/hmax]; }
        const float Y=v[0],b=v[1]-128,r=v[2]-128; const float o[3]={Y+1.402f*r,Y-0.344136f*b-0.714136f*r,Y+1.772f*b};
        for(int k=0;k<3;k++) rgba[((size_t)y*W+x)*4+k]=(uint8_t)std::min(255.f,std::max(0.f,o[k]+.5f)); }
    return true;
}
}
