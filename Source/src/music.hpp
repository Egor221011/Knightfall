// KNIGHTFALL - generative drum & bass soundtrack, sequenced bar by bar
#pragma once
namespace Mus {
float root=55; int stepI=0,barI=0,biB=0,bpm=172; double nextT=0; bool lowB=false,low=false;
string curM="menu",pendM="menu",lastS,bossT; Rng mr{1};
int k[16],gh[16],h[16],b[16]; float sn[16];
using namespace Au;
void kick(double t){ os(SINE,150,48,t,.22f,.9f,true,.08f); nz(BP,3000,t,.012f,.3f); }
void snare(double t,float v,bool g){ nz(BP,1800,t,g?.07f:.14f,.6f*v); os(TRI,180,0,t,g?.025f:.05f,.25f*v); }
void hat(double t,bool o,float v){ nz(HP,7000,t,o?.12f:.04f,(o?.14f:.25f)*v); }
void sub(double t,float f){ os(SINE,f,0,t,.25f,.35f); }
void reese(double t,float f,float d){
    for(float dt:{.9954f,1.0046f}) add({SAW,t,d,f*dt,0,d,.12f,.004f,true,false,LP,350,1400}); }
void pad(double t,float d,std::vector<float> fs,Au::Wave ty){
    for(float f:fs)for(float dt:{.9965f,1.0035f}) add({ty,t,d,f*dt,0,d,.08f/fs.size(),.1f,true,true,LP,700,0}); }
void arp(double t,float f){
    for(int i=0;i<3;i++) add({SQUARE,t+i*.262,.09f,f,0,.09f,.1f*powf(.25f,i),.004f,true,false,HP,200,0}); }
void barStart(){
    barI=stepI>>4; curM=pendM; lowB=low; bossT=curM=="boss"?bossType:""; biB=bi;
    bool B2=curM=="boss",drg=bossT=="DRAGON"; mr=mul((uint64_t)hsh(seedStr+"M")+barI*977);
    bpm=(biB==9?176:172)+(HC?4:0)+(lowB?2:0)+(drg?2:0);
    for(int i=0;i<16;i++){ k[i]=gh[i]=h[i]=0; sn[i]=0; b[i]=-1; }
    if(curM=="wave"||B2){
        if(bossT=="KING"){ k[0]=k[6]=k[11]=1; } else if(B2){ k[0]=k[6]=k[10]=1; } else{ k[0]=1; k[barI%2?10:6]=1; }
        if(barI%4==3)k[14]=1;
        int rl=bossT=="WITCH"?2:4; bool ro=barI%rl==rl-1; sn[4]=1;
        if(ro)for(int i=0;i<4;i++)sn[12+i]=.5f+i*.17f; else sn[12]=1;
        for(int c=2+(int)(mr()*3)+(B2?2:0);c>0;c--){ int i=mr()<.7?8+(int)(mr()*8):(int)(mr()*8); if(!k[i]&&!sn[i])gh[i]=1; }
        for(int i=0;i<16;i++)b[i]=(k[i]||i==12)?(i>7&&mr()<.4?(mr()<.5?3:6):0):-1;
    }
    for(int i=0;i<16;i++){
        double q=mr(); h[i]=curM=="menu"?(i%2==0&&q<.5?1:0):q<(B2?.12:.1)?2:q<(B2?.75:.6)?1:0;
        if(bossT=="KING"&&(i==4||i==12))h[i]=2;
    }
    if(biB==8&&curM!="menu"){ for(int i=0;i<16;i++){k[i]=gh[i]=h[i]=0;sn[i]=0;} k[0]=1; }
    else if(biB==5&&curM=="wave"){ k[6]=k[10]=k[14]=0; for(int& x:gh)x=0; }
}
void step(int si,double t){
    float bl_=60.f/bpm*4; bool B2=curM=="boss";
    bool rs_=bossT=="DRAGON"||bossT=="NECRO", ar_=bossT=="DRAGON"||bossT=="NECRO"||bossT=="";
    float oct=bossT=="KING"?.5f:1;
    if(k[si])kick(t);
    if(sn[si]>0)snare(t,sn[si],false);
    if(gh[si])snare(t,.3f,true);
    if(h[si])hat(t,h[si]==2,curM=="menu"?.4f:1);
    if((biB==1||biB==6)&&si%4==2&&curM!="menu"){ int n[]={0,3,7,10}; os(SINE,root*16*powf(2,n[(barI+si)%4]/12.f)*(biB==6?1.5f:1),0,t,biB==1?.25f:.1f,.07f); }
    if(b[si]>=0&&!rs_)sub(t,root*powf(2,b[si]/12.f)*oct);
    if(B2&&si%2==0&&biB!=3)reese(t,root*2*oct,bl_/8);
    if(B2&&ar_){ int n[]={0,3,7,10,12,15,7,3}; arp(t,root*8*powf(2,n[(si+barI)%8]/12.f)); }
    if(si==0){
        float shf=(bossT=="WITCH"?1.0595f:1)*BRT[biB];
        if(barI%2==0&&(curM=="menu"||B2||clr||biB==8||biB==5)){
            if(biB==7)pad(t,bl_*2,{root*4,root*6},TRI);
            else pad(t,bl_*2,{root*4*shf,root*4*shf*1.0595f,root*4*shf*1.414f},SAW);
        }
        if(biB==4)os(SINE,root/2,0,t,bl_,.28f);
        if(lowB){ nz(BP,400,t,bl_,.07f,4000); pad(t,bl_,{root*16,root*16*1.0595f},TRI); }
        if(bossT=="WITCH"){ os(SINE,root*16*1.0595f,0,t,.8f,.08f); os(SINE,root*16*1.0595f*1.012f,0,t,.8f,.06f); }
        if(bossT=="NECRO"){ if(barI%2==0)pad(t,bl_*2,{root*4,root*6},TRI); os(SINE,root/2,0,t,bl_,.3f); }
    }
}
}
void musTick(){
    using namespace Mus;
    if(!Au::ready)return;
    static string lastSeed;
    if(seedStr!=lastSeed){ lastSeed=seedStr; const float R[]={55,58.27f,61.74f,65.41f,73.42f}; root=R[hsh(seedStr+"k")%5]; stepI=0; }
    string s="menu";
    if(st==OVER)s="dead"; else if(st==WIN)s="win";
    else if(st==PLAY||st==PICK||st==PAUSE){ bool boss=false; for(auto& e:E) if(e->boss)boss=true; s=(introT>0||(!bossType.empty()&&boss))?"boss":"wave"; }
    low=st==PLAY&&!HC&&p.hp<=p.max*.3f&&p.hp>0;
    if(s!=lastS){
        if(s=="dead"||s=="win"){ Au::duckRate=s=="dead"?2.f:.8f; Au::duckTarget=0; if(s=="win")pad(Au::now()+.1,4,{root*4,root*5,root*6},Au::SAW); }
        else{ Au::duckRate=8; Au::duckTarget=1; pendM=s; }
        lastS=s;
    }
    if(lastS=="dead"||lastS=="win")return;
    double now=Au::now();
    if(nextT<now-.2)nextT=now+.05;
    while(nextT<now+.15){ if(stepI%16==0)barStart(); step(stepI%16,nextT); nextT+=60.0/bpm/4; stepI++; }
}
