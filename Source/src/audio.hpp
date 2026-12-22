// Procedural sound effects and music: a small synthesizer running on a raylib audio stream
#include <algorithm>
#include <vector>
#pragma once
#include <mutex>
#include <atomic>
namespace Au {
enum Wave{SINE,SQUARE,SAW,TRI,NOISE};
enum Filt{NONE,LP,HP,BP};
struct Voice{
    Wave w; double start; float dur,f0,f1,ft,vol,att; bool music,pad;
    Filt filt; float c0,c1; double ph=0; float z1=0,z2=0;
};
static std::mutex mx;
static std::vector<Voice> voices;
static std::atomic<long long> clockS{0};
static std::atomic<float> musVol{.48f},sfxVol{.9f},duckTarget{1},duckRate{5};
static float duck=1;
static bool ready=false;
static AudioStream stream;
constexpr int SR=44100;
inline double now(){ return clockS.load()/(double)SR; }
static void callback(void* buf,unsigned frames){
    float* out=(float*)buf; double t0=now();
    static std::vector<float> mus,sfx; mus.assign(frames,0); sfx.assign(frames,0);
    static unsigned seed=12345;
    std::lock_guard<std::mutex> lk(mx);
    for(auto& v:voices){
        float b0=1,b1=0,b2=0,a1=0,a2=0; int cnt=0;
        for(unsigned i=0;i<frames;i++){
            float t=float(t0+i/(double)SR-v.start);
            if(t<0)continue; if(t>=v.dur)break;
            float f=v.f0;
            if(v.f1>0&&v.f1!=v.f0) f=v.f0*powf(v.f1/v.f0,fminf(1,t/v.ft));
            float s;
            if(v.w==NOISE){ seed=seed*1664525u+1013904223u; s=(seed>>8)/8388608.0f-1; }
            else{ v.ph+=f/SR; v.ph-=floor(v.ph); float p=(float)v.ph;
                s=v.w==SINE?sinf(p*TAU):v.w==SQUARE?(p<.5f?1:-1):v.w==SAW?2*p-1:4*fabsf(p-.5f)-1; }
            if(v.filt!=NONE){
                if(cnt--<=0){ cnt=64;
                    float c=v.c0; if(v.c1>0) c=v.c0*powf(v.c1/v.c0,t/v.dur);
                    float w0=TAU*fminf(c,18000)/SR,cs=cosf(w0),al_=sinf(w0)/(2*(v.filt==BP?1.2f:.707f)),a0=1+al_;
                    if(v.filt==LP){b0=(1-cs)/2;b1=1-cs;b2=b0;}
                    else if(v.filt==HP){b0=(1+cs)/2;b1=-(1+cs);b2=b0;}
                    else{b0=al_;b1=0;b2=-al_;}
                    b0/=a0;b1/=a0;b2/=a0;a1=-2*cs/a0;a2=(1-al_)/a0;
                }
                float y=b0*s+v.z1; v.z1=b1*s-a1*y+v.z2; v.z2=b2*s-a2*y; s=y;
            }
            float e;
            if(v.pad){ float at=fminf(1.2f,v.dur*.4f); e=t<at?t/at:(v.dur-t)/(v.dur-at); }
            else if(t<v.att) e=t/v.att;
            else e=powf(.001f,(t-v.att)/(v.dur-v.att));
            (v.music?mus:sfx)[i]+=s*e*v.vol;
        }
    }
    double tEnd=t0+frames/(double)SR;
    voices.erase(std::remove_if(voices.begin(),voices.end(),[&](const Voice& v){return v.start+v.dur<tEnd;}),voices.end());
    float dt=duckTarget, k=duckRate/SR, mv=musVol, sv=sfxVol;
    for(unsigned i=0;i<frames;i++){
        duck+=(dt-duck)*k;
        out[i]=tanhf(mus[i]*duck*mv+sfx[i]*sv);
    }
    clockS+=frames;
}
static void init(){
    InitAudioDevice();
    if(!IsAudioDeviceReady())return;
    SetAudioStreamBufferSizeDefault(1024);
    stream=LoadAudioStream(SR,32,1);
    SetAudioStreamCallback(stream,callback);
    PlayAudioStream(stream); ready=true;
}
static void add(Voice v){ if(!ready)return; std::lock_guard<std::mutex> lk(mx); if(voices.size()<400)voices.push_back(v); }
static void os(Wave w,float f0,float f1,double t,float d,float v,bool music=true,float ft=0){
    add({w,t,d,f0,f1,ft>0?ft:d,v,.004f,music,false,NONE,0,0}); }
static void nz(Filt ty,float f,double t,float d,float v,float f1=0){
    add({NOISE,t,d,0,0,d,v,.004f,true,false,ty,f,f1}); }
}
inline void snd(float f,float d,Au::Wave w=Au::SQUARE,float v=.03f,float sl=0,float delay=0){
    Au::os(w,f,sl!=0?fmaxf(30,f+sl):0,Au::now()+.01+delay,d,v,false);
}
