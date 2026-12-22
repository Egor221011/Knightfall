// Drawing helpers on top of raylib
#pragma once
#include "raylib.h"
#include "rlgl.h"
#include "font_data.hpp"
#include <cmath>
#include <string>
#include <vector>
using std::string; using std::to_string;
constexpr int W=960,H=540;
constexpr float TAU=6.2831853f;
static float GA=1.0f; // global alpha
static Font gFont;
inline Color C(unsigned hex,float a=1){ if(a<0)a=0; if(a>1)a=1; return {(unsigned char)(hex>>16),(unsigned char)(hex>>8),(unsigned char)hex,(unsigned char)(a*255)}; }
inline Color A(Color c){ c.a=(unsigned char)(c.a*(GA<0?0:GA>1?1:GA)); return c; }
inline Color al(Color c,float a){ c.a=(unsigned char)(255*(a<0?0:a>1?1:a)); return c; }
inline void fillRect(float x,float y,float w,float h,Color c){ if(w<=0||h<=0)return; DrawRectangleRec({x,y,w,h},A(c)); }
inline void strokeRect(float x,float y,float w,float h,float lw,Color c){ DrawRectangleLinesEx({x-lw/2,y-lw/2,w+lw,h+lw},lw,A(c)); }
inline void fillCircle(float x,float y,float r,Color c){ if(r<=0)return; DrawCircleSector({x,y},r,0,360,48,A(c)); }
inline void arcStroke(float x,float y,float r,float a0,float a1,float lw,Color c){ if(r<=0)return; DrawRing({x,y},fmaxf(0,r-lw/2),r+lw/2,a0*RAD2DEG,a1*RAD2DEG,64,A(c)); }
inline void circleStroke(float x,float y,float r,float lw,Color c){ arcStroke(x,y,r,0,TAU,lw,c); }
inline void sector(float x,float y,float r,float a0,float a1,Color c){ DrawCircleSector({x,y},r,a0*RAD2DEG,a1*RAD2DEG,48,A(c)); }
inline void line(float x1,float y1,float x2,float y2,float lw,Color c){ DrawLineEx({x1,y1},{x2,y2},lw,A(c)); }
inline void poly(std::initializer_list<Vector2> pts,Color c){ auto b=pts.begin(); for(size_t i=1;i+1<pts.size();i++) DrawTriangle(b[0],b[i],b[i+1],A(c)); }
inline void polyStroke(std::initializer_list<Vector2> pts,float lw,Color c){ auto b=pts.begin(); size_t n=pts.size(); for(size_t i=0;i<n;i++){ Vector2 u=b[i],v=b[(i+1)%n]; line(u.x,u.y,v.x,v.y,lw,c);} }
inline void ellipseFill(float x,float y,float rx,float ry,Color c){ rlPushMatrix(); rlTranslatef(x,y,0); rlScalef(1,ry/rx,1); fillCircle(0,0,rx,c); rlPopMatrix(); }
// align: 0 = center, -1 = left, 1 = right. y is the text baseline.
inline void tx(const string& s,float x,float y,float sz,Color c=C(0xe8e4d4),int align=0){
    Vector2 m=MeasureTextEx(gFont,s.c_str(),sz,0);
    float ox=align==0?-m.x/2:align>0?-m.x:0;
    DrawTextEx(gFont,s.c_str(),{x+ox,y-sz*0.93f},sz,0,A(c));
}
inline void txo(const string& s,float x,float y,float sz,Color c){ // outlined text
    for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2) tx(s,x+i*1.3f,y+j*1.3f,sz,C(0));
    tx(s,x,y,sz,c);
}
