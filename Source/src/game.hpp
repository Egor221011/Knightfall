// KNIGHTFALL - gameplay: player, enemies, bosses, waves, abilities
#pragma once
#include <memory>
#include <functional>
#include <algorithm>
#include <set>
#include <cstdint>
using std::vector; using std::shared_ptr; using std::make_shared;

// ---------- deterministic RNG (same algorithm as the browser version, so seeds match) ----------
struct Rng{ uint32_t a; double operator()(){
    a+=0x6D2B79F5u; uint32_t t=(a^(a>>15))*(1u|a); t=(t+(t^(t>>7))*(61u|t))^t; return (t^(t>>14))/4294967296.0; } };
inline uint32_t hsh(const string& s){ uint32_t h=2166136261u; for(unsigned char c:s){h^=c;h*=16777619u;} return h; }
inline Rng mul(uint64_t q){ return Rng{(uint32_t)q}; }
Rng rg{1};
float R_(){ return (float)rg(); }
float cr(float a,float b){ return a+(GetRandomValue(0,1000000)/1000000.f)*(b-a); }
float rnd(float a,float b){ return a+R_()*(b-a); }
int ri(int a,int b){ return std::min(b,(int)floorf(rnd(a,b+1))); }
float D(float a,float b,float c,float d){ return hypotf(c-a,d-b); }
float adf(float a,float b){ float d=fmodf(fabsf(a-b),TAU); return d>PI?TAU-d:d; }
float clampf(float v,float lo,float hi){ return fmaxf(lo,fminf(hi,v)); }

// ---------- state ----------
enum St{MENU,PLAY,PICK,OVER,WIN,PAUSE};
St st=MENU;
struct Settings{ int mv=80,sv=70,mu=60,sh=100,hs=1,fl=100,rm=0,bs=1,fps=0,gx=1,bm=1,hcb=0,gr=1; } SET;
struct Ghost{ float x,y,t; };
struct Wind{ float vx=0,vy=0,w=0,t=0,a=0; };
struct Player{
    float x=480,y=270; int hp=100,max=100; float spd=170,range=50,ai=.5,at=0,dmg=2,dm=1,rcd=.7,rc=0,rd=.18,roll=0,rx=1,ry=0;
    bool rh=false; float hurt=0,fl=0,sw=0,sa=0; bool sspin=false; float face=0;
    std::map<string,int> ab; vector<Ghost> tr; float root=0; int slow=0; float wslow=0; bool used=false; float pr=80; int sn=0;
    float tt=0,post=0,nr=0,buf=0,sh=.95; string kl; float lx=480,ly=270,sb=0,gh=100,mvx=0,mvy=0; int spam=0; float idle=0; int rr=0;
    Color col=C(0xff8a2a); vector<string> rel; bool nh=true,slick=false; Wind wind;
} p;
struct Enemy{
    float x=0,y=0; string ty,n; float hp=1,max=1,sp=0,r=9,kf=1,kx=0,ky=0,fl=0; bool dead=false,boss=false,inv=false;
    float ang=0,ct=0; int lh=-5,rid=0; float th=0,sf=0,gw=0,lg=0,lx=0,ly=0;
    float pt=2; int seq=0; float tx=0,ty2=0,stun=0,chan=0,cd=0; int ph=1; float blade=0,ba=0,hold=0,dv=3,gh=-1;
    bool p2=false,summoned=false,dashing=false; float dx1=0,dy1=0,dx2=0,dy2=0,dt_=0,dstg=0;
    float bx=0,by=0,bat=-9; int id=0;
};
using EP=shared_ptr<Enemy>;
struct Proj{ string k; float x,y,a,sp,d,dmg; bool enemy; float life; bool home=false; std::set<int> hit; bool sn=false; };
using PP=shared_ptr<Proj>;
struct Hz{
    char s='c'; float x=0,y=0,r=0,x2=0,y2=0,wd=0,a=0,half=0,len=0,w=0,w0=0; int dmg=0; float life=0,tk=.5,gone=0;
    bool root=false; float rt=0; string src; std::function<void(Hz&)> fn; bool bomb=false; float sx=0,sy=0;
    float rad=0,sp=0,mx=0; bool done=false;
};
using HzPtr=shared_ptr<Hz>;
struct Trap{ string k; float x=0,y=0,r=0,arm=0,ph=0; bool hit=false; float life=0,a=0; int dir=1; float pt=0; bool sn=false; };
struct Spawn{ float x,y; string ty; float w,m; };
struct Orb{ float x,y,vx,vy,t; int v; };
struct Fx{ float x,y,vx,vy,t; Color c; float s; };
struct Num{ float x,y; string s; Color c; float sz,t,m; };
struct Pt{ float x,y; };
struct Coin{ float x,y; char k; int n; };
struct Drop{ float x,y,t; int v; };
struct Portal{ bool on=false; float x=0,y=0,t=0; int b=0; } PT;
struct Ban{ bool on=false; string s; Color c; float t=0,m=0; } ban;
struct Stats{ int hits=0,orbs=0,rs=0; float rsd=0; int hw=0,hs=0,lv=0,bk=0,ho=0,par=0,perf=0,us=0,mc=0; } S;
struct Arena{ float s=1,ts=1,shr=0; bool hold=false; } ar;
vector<EP> E; vector<PP> PR; vector<Orb> OB; vector<Trap> TR; vector<HzPtr> HZ; vector<Fx> FX; vector<Num> NM;
struct Decal{ float x,y,a,s,t; };
vector<Decal> DC;
vector<Spawn> PD; vector<Pt> TK,pH; vector<Coin> CP; vector<Drop> HD;
float BL=16,BR=W-16,BT=16,BB=H-16;
int wave=1,kills=0,orbs=0,abN=0,rid=0,swing=0,bi=0,score=0,scrN=0,cb=0,rrN=0,rrC=0,best=0,bN=0,bH=0,nextId=1;
float ts_=1,rt=0,hs_=0,shake=0,slowT=0,hurtFl=0,gap=0,calm=0,dark=0,introT=0,fade=0,bhT=3,esm=1,dtm=1,swarmQ=0,pHt=0,souls=10,cbT=0,greed=0,wtL=45,rpul=0,gfl=0,vfl=0,caT=0;
bool clr=false,HC=false,prac=false,pracInv=true,noBank=false,dailyRun=false,dbg=false,noHeal=false,newBest=false,newSc=false,chn=false;
int ascOn[5]={0,0,0,0,0};
struct Dbg{ bool god=true,inf=true,nc=false; } dg;
string wmod,bossType,introN,seedStr,nextSeed,seedIn,pracBoss,toastS;
float toastT=0; double rcT=0,copied=-9;
vector<float> rollT;
void Toast(const string& m){ toastS=m; toastT=4; }

// ---------- data ----------
namespace DMG{ const int SMALL=5,BIG=20,PROJECTILE=10,TRAP=10,BOSS_HEAVY=40,GRIME_FAIL=100; }
int hd(int n){ return n>=100?DMG::GRIME_FAIL:n>=4?DMG::BOSS_HEAVY:DMG::TRAP; }
const std::map<int,string> LAD={{5,"KING"},{10,"GOLEM"},{15,"WITCH"},{20,"MUMMY"},{25,"SMITH"},{30,"MINO"},{35,"LEVI"},{40,"ALERD"},{45,"HAND"},{50,"NECRO"}};
std::map<string,string> BINTRO={{"KING","THE SKELETON KING AWAKENS"},{"GOLEM","THE ICE GOLEM STIRS"},{"WITCH","THE WITCH APPROACHES"},{"MUMMY","THE MUMMY RISES"},{"SMITH","THE BLACKSMITH AWAITS"},{"MINO","THE MINOTAUR PAWS THE GROUND"},{"LEVI","THE LEVIATHAN SURFACES"},{"ALERD","SIR ALERD DRAWS STEEL"},{"HAND","THE RIGHT HAND REACHES"},{"NECRO","GRIME RISES"}};
struct Bio{ Color w,f,p; };
const Bio BIO[10]={{C(0xff6a2a),C(0xc8bea0,.05),C(0xffc88c,.14)},{C(0x7fd0ff),C(0x78b4ff,.08),C(0xebf5ff,.2)},{C(0x6aff6a),C(0x3c7828,.10),C(0x96ff8c,.14)},{C(0xffc84a),C(0xe6be5a,.08),C(0xf0d28c,.16)},{C(0xff3a1a),C(0xc8280a,.10),C(0xff7828,.2)},{C(0x9aff6a),C(0x50a03c,.08),C(0xc8ffa0,.14)},{C(0x4ac8ff),C(0x145aa0,.12),C(0x96e6ff,.14)},{C(0xffe08a),C(0x786446,.08),C(0xfff0c8,.12)},{C(0xb06aff),C(0x3c1464,.12),C(0xbe8cff,.16)},{C(0x5fff8a),C(0x145028,.12),C(0x8cffaa,.16)}};
const float BRT[10]={1,1.122f,.944f,1,1.06f,1,.89f,1.19f,1,1};
const char* BIOMES[10]={"RUINED KEEP","ICE CAVE","THE BOG","DESERT PYRAMID","VOLCANO","PLAINS","SEA KINGDOM","CASTLE HALL","VOID ANTEROOM","THE NECROPOLIS"};
std::map<string,int> CH={{"SWARM",55},{"KING",38},{"GOLEM",45},{"MUMMY",30},{"SMITH",50},{"MINO",42},{"ALERD",60}};
std::map<string,string> NAME={{"grunt","SKELETON GRUNT"},{"runner","SKELETON RUNNER"},{"brute","SKELETON BRUTE"},{"archer","BONE ARCHER"},{"hexer","HEXER"},{"bomber","BOMBARDIER"},{"WITCH","THE WITCH"},{"KING","SKELETON KING"},{"DRAGON","THE DRAGON"},{"NECRO","GRIME"},{"GOLEM","ICE GOLEM"},{"MUMMY","THE MUMMY"},{"SMITH","THE BLACKSMITH"},{"MINO","THE MINOTAUR"},{"LEVI","THE LEVIATHAN"},{"ALERD","SIR ALERD"},{"HAND","THE RIGHT HAND"},{"shielder","SHIELDER"},{"splitter","SPLITTER"},{"splitlet","SPLITTER"},{"chorus","CHORUS"},{"mirror","MIRROR"},{"grabber","GRABBER"},{"SWARM","SWARM ELITE"}};
std::map<string,string> PS={{"arrow","BONE ARCHER - ARROW"},{"orb","HOMING ORB"},{"spear","GRIME - BONE SPEAR"},{"fire","DRAGON - FIREBALL"}};
std::map<string,string> AN={{"hex","HEX CURSE"},{"orbs","HEX ORBS"},{"runes","FROST RUNE"},{"chains","CHAINS"},{"slam","GROUND SLAM"},{"charge","CHARGE"},{"adds","MINIONS"},{"blades","SPINNING BLADES"},{"bash","SHOULDER BASH"},{"icicles","ICICLE"},{"avalanche","AVALANCHE"},{"wrap","BANDAGE WRAP"},{"tent","TENTACLES"},{"curse","SAND CURSE"},{"rain","LAVA RAIN"},{"forge","FINAL FORGE"},{"hamthrow","THROWN HAMMER"},{"rush","BULLRUSH"},{"sweep","AXE SWEEP"},{"roar","ROAR"},{"bite","BITE"},{"spout","WATER SPOUT"},{"tail","TAIL SWEEP"},{"tide","TIDAL WAVE"},{"combo","SWORD COMBO"},{"rdash","ROLL DASH"},{"kunai","KUNAI"},{"snap","FINGER SNAP"},{"palm","PALM SLAM"},{"walk","FINGER WALK"},{"crush","CRUSH"}};
struct EType{ int hp,sp,r,d,o; float kf; int rng; };
std::map<string,EType> T={{"grunt",{4,88,9,1,1,1,0}},{"runner",{2,200,7,1,1,1,0}},{"brute",{14,52,15,4,5,.25,0}},{"archer",{3,75,8,0,2,1,250}},{"hexer",{4,45,8,0,2,1,300}},{"bomber",{5,55,9,0,3,1,280}},{"shielder",{10,60,11,1,4,1,0}},{"splitter",{8,75,11,1,2,1,0}},{"splitlet",{3,110,7,1,1,1,0}},{"chorus",{6,55,9,0,4,1,230}},{"mirror",{9,120,9,1,4,1,0}},{"grabber",{9,75,10,1,3,1,0}}};
std::map<string,vector<string>> BLS={{"SWARM",{"slam","charge","adds"}},{"KING",{"slam","charge","adds","blades"}},{"GOLEM",{"bash","icicles","avalanche","slam"}},{"WITCH",{"hex","orbs","runes","chains"}},{"MUMMY",{"wrap","wrap","tent","curse"}},{"SMITH",{"slam","charge","hamthrow","rain"}},{"MINO",{"rush","sweep","roar","rush"}},{"LEVI",{"bite","spout","tail","tide"}},{"ALERD",{"combo","rdash","kunai","combo"}},{"HAND",{"snap","palm","walk","crush"}}};
std::map<string,int> BH={{"SWARM",200},{"KING",260},{"GOLEM",240},{"WITCH",300},{"MUMMY",330},{"SMITH",420},{"MINO",420},{"LEVI",520},{"ALERD",480},{"HAND",560},{"NECRO",1000}};

const unsigned RC[4]={0x7f93aa,0xffc84a,0xff4040,0xa01030};
const char* RN[4]={"COMMON","RARE","EPIC","CURSED"};
const int RW[3]={60,30,10};
std::set<string> STK={"range","quick","fleet","shadow","heavy","bulwark"};
std::set<string> TIERED={"phantom","chain","frost","thorns","vamp","shatter","shock","riposte","magnet","blink","over"};
std::set<string> HCB={"vamp","drain","second"};
std::map<string,string> TIERD={{"phantom","I 1 blade / II 2 / III 3"},{"chain","I 2 targets / II 3 / III 4"},{"frost","radius 90 / 130 / 170"},{"thorns","damage 4 / 6 / 8"},{"vamp","heal 5 / 7 / 9, faster"},{"shatter","radius 55 / 70 / 85"},{"shock","damage x1 / x2 / x3"},{"riposte","bigger, harder wave"},{"magnet","pickup radius grows"},{"blink","distance 150 / 200 / 250"},{"over","stronger as HP drops"}};
struct Ability{ string id,name,desc; int rar; std::function<void(Player&)> fn; };
int iround(float v){ return (int)lroundf(v); }
vector<Ability> ALL={
 {"range","Longer Blade","Attack range +25%",0,[](Player& q){q.range*=1.25f;}},
 {"quick","Quick Hands","Attack speed +25%",0,[](Player& q){q.ai*=.8f;}},
 {"fleet","Fleet Foot","Move speed +10%",0,[](Player& q){q.spd*=1.1f;}},
 {"shadow","Shadow Step","Roll cooldown -0.15s, longer i-frames",0,[](Player& q){q.rcd=fmaxf(.3f,q.rcd-.15f);q.rd+=.03f;}},
 {"heavy","Heavy Blade","Sword damage +1",0,[](Player& q){q.dmg+=1;}},
 {"vamp","Vampiric Edge","Heal 5 HP per 10 kills",0,nullptr},
 {"bulwark","Bulwark","+20 max HP",0,[](Player& q){q.max+=20;q.hp+=20;}},
 {"shock","Shockwave","Rolling damages enemies you pass",0,nullptr},
 {"phantom","Phantom Blade","Every 3rd swing fires a blade",0,nullptr},
 {"riposte","Riposte","Perfect dodge emits a shockwave",0,nullptr},
 {"thorns","Thorns","Enemies that touch you take damage",0,nullptr},
 {"magnet","Magnet","Huge orb pickup radius",0,[](Player& q){q.pr=170+60*q.ab["magnet"];}},
 {"blink","Blink Step","Roll becomes a short teleport",1,nullptr},
 {"frost","Frost Aura","Slows nearby enemies",1,nullptr},
 {"chain","Chain Static","Hits arc to 2 nearby enemies",1,nullptr},
 {"second","Second Wind","Survive one lethal hit at 1 HP",1,nullptr},
 {"over","Overcharge","Attack faster as HP drops",1,nullptr},
 {"blood","Blood Pact","+50% damage, -25% max HP",1,[](Player& q){q.max=std::max(2,iround(q.max*.75f));q.dm*=1.5f;}},
 {"spin","Whirlwind","Sword hits a full 360 degrees",1,nullptr},
 {"storm","Bladestorm","Every 5th swing: 360 spin, x2 damage",2,nullptr},
 {"dilate","Time Dilation","Perfect dodges slow the arena 0.6s",2,nullptr},
 {"shatter","Bone Shatter","Kills explode into chain shards",2,nullptr},
 {"drain","Necrotic Drain","Kills heal and refund roll cooldown",2,nullptr},
 {"glass","Glass Cannon","+100% damage, -50% max HP",2,[](Player& q){q.max=std::max(2,iround(q.max*.5f));q.dm*=2;}},
 {"c_blood","Blood Tithe","+100% damage, enemies +30% speed",3,[](Player& q){q.dm*=2;esm*=1.3f;}},
 {"c_hollow","Hollow Swiftness","+40% move speed, max HP -30%",3,[](Player& q){q.spd*=1.4f;q.max=std::max(20,iround(q.max*.7f));q.hp=std::min(q.hp,q.max);}},
 {"c_glass","Glass Tempo","Roll cooldown -40%, you take +50% damage",3,[](Player& q){q.rcd*=.6f;dtm*=1.5f;}}};
const int NAB=24, NCURSE=3;
vector<Ability> offers; vector<Ability> order_; vector<string> pickQ;
struct Relic{ string id,name,desc; };
vector<Relic> RELICS={{"heal5","Warrior Rite","Heal 5 HP per boss killed"},{"roll20","Light Soul","Roll soul cost -20%"},{"parry50","Long Guard","Parry reach +50%"},{"rrbiome","Fate Thread","Free reroll on each new biome"},{"slot","Fourth Seat","+1 ability card slot"},{"bar15","Hungry Sigil","Soul bar needs 15% less"},{"glint","Bright Edge","Sword glints brighter"}};
struct Arm{ string id,name,desc; int mx; char cur; int cost; };
vector<Arm> ARM={{"steel","STEEL EDGE","+5% sword dmg",5,'c',20},{"boots","SWIFT BOOTS","+3% move speed",5,'c',15},{"shadow","SHADOW TRAINING","-4% roll cooldown",5,'c',20},{"iron","IRON HEART","+10 max HP (cap 140)",4,'c',25},{"orb","ORB CALL","+10% orb pickup radius",5,'c',12},{"oath","BROKEN OATH","free common ability",1,'d',2},{"hunt","HUNTER'S SIGIL","needs secondary (not built)",0,'d',2},{"rem","REMNANT","+5 starting souls",3,'d',2},{"dh","DIAMOND HEART","+1 ability reroll per run",3,'d',3}};

bool has(const string& id){ auto i=p.ab.find(id); return i!=p.ab.end()&&i->second>0; }
bool rel(const string& id){ return std::find(p.rel.begin(),p.rel.end(),id)!=p.rel.end(); }
int cost(){ return iround(12*powf(1.35f,abN)*(rel("bar15")?.85f:1)); }
void heal(int n){ if(!HC)p.hp=std::min(p.max,p.hp+n); }
bool asc(int i){ return ascOn[i]&&!dailyRun&&!prac; }
float ascMult(){ if(dailyRun||prac)return 1; int n=0; for(int v:ascOn)n+=v; return 1+.2f*n; }
float FLR(){ return asc(2)?.293f:.213f; }
string MD(){ return HC?"hardcore":"normal"; }
void bes(const string& c,const string& id,const string& f){
    if(dbg||prac)return;
    string k="bes."+MD()+"."+c+"."+id;
    if(!Save::data.count(k+".first"))Save::set(k+".first",wave);
    if(f!="seen")Save::add(k+"."+f,1);
}
void bank(const string& t,int n){ if(!dbg&&!prac&&!noBank)Save::add("cur."+MD()+"."+t,n); }

// ---------- forward ----------
void ckpt(); void startWave(); void kill(EP e,int dp); void soulUp(); void endRun(bool win);
struct CT_{ int min; const char* n; float m; };
const CT_ CT[6]={{60,"SSS",5},{35,"S",3},{20,"A",2},{10,"B",1.5},{5,"C",1.2},{0,"D",1}};
const CT_& tier(){ for(auto& q:CT) if(cb>=q.min)return q; return CT[5]; }
Color OC(int v){ return C(v>=16?0xffe040:v>=8?0xc27bff:v>=4?0x5aa0ff:v>=2?0x5adf6a:0xf0f0f0); }
string rs(){ const char* c="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"; string q; for(int i=0;i<6;i++)q+=c[GetRandomValue(0,35)]; return q; }
string today(const char* f){ char b[32]; time_t t=time(nullptr); strftime(b,32,f,gmtime(&t)); return b; }

// ---------- helpers ----------
void burst(float x,float y,int n,Color c,float sp,float life,float sz){
    if(FX.size()>450)return;
    for(int i=0;i<n;i++){ float a=cr(0,TAU),s=cr(sp*.3f,sp); FX.push_back({x,y,cosf(a)*s,sinf(a)*s,cr(life*.5f,life),c,sz}); }
}
void num(float x,float y,const string& s,Color c,float sz=13,float t=.7f){ NM.push_back({x,y,s,c,sz,t,t}); }
void banner(const string& s,Color c=C(0xe8e4d4),float t=1.6f){ ban={true,s,c,t,t}; }
void cbAdd(int n){
    string o=tier().n; cb+=n; cbT=rt; S.mc=std::max(S.mc,cb);
    if(o!=tier().n&&cb>0) num(p.x,p.y-44,string("COMBO ")+tier().n,C(0xffc84a),14,.9f);
}
bool inArc(float x,float y){ return D(p.x,p.y,x,y)<=p.range+10&&(p.sspin||adf(atan2f(y-p.y,x-p.x),p.sa)<p.sh); }
float segD(float px,float py,float x1,float y1,float x2,float y2){
    float dx=x2-x1,dy=y2-y1,l=dx*dx+dy*dy; if(l==0)l=1;
    float t=clampf(((px-x1)*dx+(py-y1)*dy)/l,0,1); return D(px,py,x1+dx*t,y1+dy*t);
}
bool inHz(Hz& h){
    if(h.s=='c')return D(p.x,p.y,h.x,h.y)<h.r+8;
    if(h.s=='l')return segD(p.x,p.y,h.x,h.y,h.x2,h.y2)<h.wd+8;
    return D(p.x,p.y,h.x,h.y)<h.len&&adf(atan2f(p.y-h.y,p.x-h.x),h.a)<h.half;
}
string curSrc;
HzPtr hz(Hz o){ if(o.src.empty())o.src=curSrc; o.tk=.5f; o.w0=o.w; auto h=make_shared<Hz>(std::move(o)); HZ.push_back(h); return h; }
Hz circ(float x,float y,float r,float w,int dmg,float life=0){ Hz h; h.s='c';h.x=x;h.y=y;h.r=r;h.w=w;h.dmg=dmg;h.life=life; return h; }
Hz lineH(float x,float y,float x2,float y2,float wd,float w,int dmg){ Hz h; h.s='l';h.x=x;h.y=y;h.x2=x2;h.y2=y2;h.wd=wd;h.w=w;h.dmg=dmg; return h; }
Hz cone(float x,float y,float a,float half,float len,float w,int dmg){ Hz h; h.s='k';h.x=x;h.y=y;h.a=a;h.half=half;h.len=len;h.w=w;h.dmg=dmg; return h; }
void ring(float x,float y,float sp,int dmg,float st_,string sc,float mx){
    auto h=make_shared<Hz>(); h->s='r';h->x=x;h->y=y;h->rad=st_;h->sp=sp;h->dmg=dmg;h->src=sc.empty()?curSrc:sc;h->mx=mx; HZ.push_back(h);
}
void shoot(const string& k,float x,float y,float a,float sp,float d,float dmg,float life,bool home=false,bool enemy=true){
    auto q=make_shared<Proj>(); q->k=k;q->x=x;q->y=y;q->a=a;q->sp=sp;q->d=d;q->dmg=dmg;q->enemy=enemy;q->life=life;q->home=home; PR.push_back(q);
}

// ---------- waves ----------
string pickType(){
    float r=R_(),r2=R_();
    if(bi>=7&&r2<.08f)return "shielder";
    if(bi>=2&&r2<.16f)return "splitter";
    if((bi==2||bi==7||bi==9)&&r2<.22f)return "chorus";
    if(bi>=8&&r2<.28f)return "mirror";
    if(bi>=5&&r2<.34f)return "grabber";
    if(wave>=5&&r<.1f)return "brute";
    if(wave>=4&&r<.3f){ const char* t[]={"archer","hexer","bomber"}; return t[ri(0,2)]; }
    if(wave>=3&&r<.55f)return "runner";
    return "grunt";
}
void waveHeal(bool B){
    if(HC||wave<2||noHeal)return;
    bool m=B&&p.hp<p.max*.3f; int n=(int)(p.max*(m?.25f:.15f)),b=p.hp; heal(n); int h=p.hp-b; S.hw+=h; gfl=.3f;
    num(p.x,p.y-30,m?"BOSS MERCY: +"+to_string(n):"+"+to_string(h),C(0x6fe06f),15,1.2f); snd(560,.15f,Au::SINE,.04f,200);
}
void startWave(){
    Rng mainR=rg; rg=mul((uint64_t)hsh(seedStr)+wave*7919);
    TR.clear(); HZ.clear();
    bool B=wave%5==0; string am; waveHeal(B);
    int ob=bi; bi=std::min(9,(wave-1)/5); bool bchg=bi!=ob&&wave>1;
    bhT=3; wtL=45; p.nh=true;
    if(bchg&&rel("rrbiome"))p.rr++;
    wmod="";
    if(!B&&wave>=3&&R_()<.25f){ const char* m[]={"FROST","OVERGROWTH","ECLIPSE","SHATTER"}; wmod=m[ri(0,3)]; }
    swarmQ=(wave>=8&&wave%5==3)?2:0;
    if(wave>=3){
        float o=ar.shr; if(!B)ar.shr=fminf(FLR(),ar.shr+.012f);
        ar.ts=B?1:1-ar.shr;
        if(ar.shr>o)am="THE ARENA CLOSES IN"; else if(!ar.hold){ar.hold=true;am="THE WALLS HOLD";}
    }
    int n=iround(5+wave*2.5f); if(B)n=iround(n*.4f); if(wave==50)n=4;
    int cl=std::max(1,(n+7)/8);
    for(int c=0;c<cl;c++){
        int sd=ri(0,3); float cx=sd<2?rnd(60,W-60):sd==2?30:W-30, cy=sd>=2?rnd(60,H-60):sd==0?30:H-30;
        for(int i=0;i<(n+cl-1)/cl&&(int)PD.size()<n;i++){
            float x=cx+rnd(-40,40),y=cy+rnd(-40,40); string ty=pickType();
            PD.push_back({x,y,ty,.9f+c*1.5f+rnd(0,.3f),2.4f+c*1.5f});
        }
    }
    auto place=[](float m,float& x,float& y){ int k=0;
        do{ x=rnd(W/2-W*ar.ts/2+m,W/2+W*ar.ts/2-m); y=rnd(H/2-H*ar.ts/2+m,H/2+H*ar.ts/2-m);}while(D(x,y,p.x,p.y)<120&&k++<20); };
    if(wave>=6){
        int nt=std::min(14,wave/2);
        for(int i=0;i<nt;i++){
            float x,y; place(50,x,y); Trap t; t.x=x;t.y=y;t.arm=1.5f;
            if(R_()<.6f){ t.k="spk";t.r=24;t.ph=rnd(0,2);} else{ t.k="fr";t.r=55;t.life=14;}
            TR.push_back(t);
        }
    }
    if(wave>=12)for(int i=0;i<(wave>=24?2:1);i++){ Trap t; t.k="pen";t.a=rnd(0,TAU)+i*PI;t.dir=i?-1:1;t.arm=1.5f; TR.push_back(t); }
    {
        string k; int cnt=0;
        if(wmod=="FROST"){k="ice";cnt=3;} else if(wmod=="OVERGROWTH"){k="mire";cnt=3;}
        else if(bi==1){k="ice";cnt=4;} else if(bi==2){k="mire";cnt=3;} else if(bi==9){k="mire";cnt=2;}
        for(int i=0;i<cnt;i++){ float x,y; place(60,x,y); Trap t; t.k=k;t.x=x;t.y=y;t.r=60;t.arm=1.5f; TR.push_back(t); }
    }
    if(B){ bossType=LAD.at(wave); introT=2.4f; introN=BINTRO[bossType]; slowT=2.4f; shake=10; snd(70,.8f,Au::SAW,.06f,-20); }
    else banner("WAVE "+to_string(wave),C(0xe8e4d4),1.4f);
    if(bchg)am=BIOMES[bi];
    if(!wmod.empty()&&!bchg)am="MODIFIER: "+wmod;
    if(!am.empty()){ banner(am,BIO[bi].w,2); shake=fmaxf(shake,8); snd(60,.5f,Au::SAW,.05f,-20); burst(W/2,H/2,20,C(0x8a8678),300,.6f,3); }
    rg=mainR;
}
EP mkE(const string& ty,float x,float y){
    EType b=T[ty]; int k=(wave-1)/2; float hp=(b.rng||ty=="runner")?b.hp+k:b.hp+2*k;
    auto e=make_shared<Enemy>(); e->id=nextId++;
    e->x=x;e->y=y;e->ty=ty;e->hp=e->max=hp;e->sp=b.sp*rnd(.92f,1.08f)*(HC?1.1f:1)*(asc(0)?1.2f:1)*esm;e->r=b.r;e->kf=b.kf;
    e->ang=rnd(0,TAU);e->ct=rnd(1.2f,3);
    E.push_back(e); bes("enemies",ty,"seen"); return e;
}
void spawnBoss(){
    string n=bossType; int idx=wave/5-1; float hp=roundf(BH[n]*(1+idx*.35f));
    auto e=make_shared<Enemy>(); e->id=nextId++;
    e->x=W/2;e->y=130;e->ty=n;e->n=n;e->hp=e->max=hp;e->sp=35;e->r=34;e->kf=.1f;e->boss=true;e->tx=W/2;e->ty2=130;
    E.push_back(e); bes("bosses",n,"seen"); banner(NAME[n],C(0xff6a4a),2);
    if(n=="ALERD"){
        string q; int c=0; for(auto& [k,v]:p.ab) if(c<3){ string u=k; for(auto& ch:u)ch=toupper(ch); q+=(c?", ":"")+u; c++; }
        if(c)banner("MIRROR: "+q,C(0xcfd8e8),2.2f);
    }
}

// ---------- damage ----------
void endRun(bool win){
    st=win?WIN:OVER; rcT=GetTime(); newSc=false;
    newBest=!dbg&&!prac&&wave>best;
    if(newBest){ best=wave; if(HC)bH=wave; else bN=wave; Save::set("best."+MD(),wave); }
    if(!dbg&&!prac){
        if(!win){
            for(auto& [id,nm]:NAME) if(p.kl.rfind(nm,0)==0){
                bool boss=BH.count(id)&&id!="SWARM"; bes(boss?"bosses":"enemies",id,"deaths"); break; }
        } else Save::set("unlock.ascension",1);
        if(score>Save::num("score."+MD())){ Save::set("score."+MD(),score); newSc=true; }
        Save::erasePrefix("run.");
        if(dailyRun){ string k="daily."+today("%Y-%m-%d"); if(wave>Save::num(k))Save::set(k,wave); }
        Save::flush();
    } else if(!prac) Save::erasePrefix("run.");
    snd(win?500:70,.7f,Au::SAW,.06f,win?400:-40);
}
void hurt(int d,const string& src){
    if(dbg&&dg.god)return;
    if(prac&&pracInv)return;
    if(p.roll>0||p.hurt>0||st!=PLAY)return;
    d=iround(d*dtm); if(HC)d=1000000;
    p.kl=src.empty()?"THE DARK":src; S.hits++;
    if(p.hp-d<=0&&has("second")&&!p.used){ p.used=true;p.hp=1;banner("SECOND WIND",C(0xffc84a),1.2f); }
    else p.hp-=d;
    p.hurt=.6f;hurtFl=.4f;caT=.12f;p.idle=0;cb=std::max(0,cb-5);greed=0;p.nh=false;score=iround(score*.9f);shake=fmaxf(shake,12);calm=0;
    burst(p.x,p.y,10,C(0xb3202a),220,.5f,3); snd(90,.25f,Au::SAW,.06f,-50);
    if(p.hp<=0){ p.hp=0; endRun(false); }
}
void hitE(EP e,float dm,float ax,float ay,float kb,int dp,bool sw=false){
    if(e->dead||e->inv)return;
    if(e->ty=="shielder"&&!dbg&&adf(atan2f(p.y-e->y,p.x-e->x),e->sf)<1){
        num(e->x,e->y-14,"BLOCKED",C(0x99aabb),12,.5f); burst(e->x,e->y,4,C(0x99aabb),160,.2f,2); snd(300,.05f); return; }
    if(dbg&&dg.inf)dm=1e9f;
    if(sw){ if(e->lh==swing-1)dm*=.6f; e->lh=swing; }
    e->hp-=dm; e->fl=.06f; if(sw)cbAdd(1);
    e->kx+=ax*kb*e->kf; e->ky+=ay*kb*e->kf; if(e->chan>0)e->cd+=dm;
    burst(e->x,e->y,4,C(0xff8a2a),160,.25f,2);
    num(e->x,e->y-12,to_string(std::max(1,iround(fminf(dm,999999)))),WHITE,12,.6f);
    snd(cr(220,280),.06f,Au::SQUARE,.03f,-100);
    if(e->hp<=0)kill(e,dp);
    else if(sw&&has("chain")){
        int c=0; int lv=p.ab["chain"];
        for(size_t i=0;i<E.size();i++){ EP o=E[i];
            if(!o->dead&&o!=e&&c<1+lv&&D(o->x,o->y,e->x,e->y)<100+20*lv){
                c++; FX.push_back({(o->x+e->x)/2,(o->y+e->y)/2,0,0,.1f,C(0x7fd0ff),6}); hitE(o,dm*.5f,0,0,0,1);
            }
        }
    }
}
void grantRelic(){
    vector<Relic> left; for(auto& r:RELICS) if(!rel(r.id))left.push_back(r);
    if(!left.empty()){
        auto r=left[std::min((int)left.size()-1,(int)(rnd(0,1)*left.size()))]; p.rel.push_back(r.id);
        string u=r.name; for(auto& ch:u)ch=toupper(ch);
        banner("RELIC: "+u+" - "+r.desc,C(0xffc84a),2.4f);
    }
    if(rel("heal5")&&!HC){ heal(5); num(p.x,p.y-30,"+5",C(0x6fe06f),14,.9f); }
}
void stinger(){
    snd(523,.5f,Au::TRI,.05f,0,0); snd(659,.5f,Au::TRI,.05f,0,.25f); snd(784,.5f,Au::TRI,.05f,0,.5f); snd(1047,1.4f,Au::TRI,.05f,0,.8f);
    snd(130,2,Au::SINE,.06f,-40);
}
void bossDie(EP e){
    if(e->n=="SWARM"){
        snd(300,.4f,Au::TRI,.05f,200);
        for(int i=0;i<3;i++)OB.push_back({e->x+rnd(-30,30),e->y+rnd(-30,30),0,-40,8,8});
        CP.push_back({e->x+20,e->y,'c',(wave+3)/4}); return;
    }
    stinger();
    OB.push_back({e->x,e->y,0,-60,8,16});
    if(!HC&&!asc(1)&&e->n!="NECRO"){
        HD.push_back({e->x,e->y-20,6,40});
        for(int i=0;i<3;i++)HD.push_back({e->x+rnd(-40,40),e->y+rnd(-40,40),6,8});
    }
    HZ.clear(); PR.clear();
    if(e->n=="NECRO"){
        dark=0; for(auto& o:E) if(o!=e)o->dead=true;
        bank("coins",50); endRun(true); return;
    }
    TK.push_back({e->x,e->y}); S.bk++; grantRelic();
    if(wave==10||wave==25||wave==35) CP.push_back({e->x+30,e->y,'d',wave/5}); else CP.push_back({e->x+30,e->y,'c',wave});
    ckpt(); banner("BOSS DEFEATED",C(0xffc84a),2); slowT=.8f;
}
void kill(EP e,int dp){
    e->dead=true; kills++;
    if(DC.size()>140)DC.erase(DC.begin());
    DC.push_back({e->x,e->y,cr(0,TAU),e->boss?1.8f:e->r/9,25});
    bes(e->boss?"bosses":"enemies",e->boss?e->n:e->ty,"kills");
    hs_=e->boss?.12f:.04f; shake=fmaxf(shake,e->boss?16:5);
    burst(e->x,e->y,e->boss?40:9,C(0xe8e4d4),e->boss?360:220,.6f,3); snd(120,.15f,Au::SAW,.04f,-70);
    if(e->boss){ bossDie(e); return; }
    score+=iround(10*tier().m*(1+2*greed/100)*(p.nh?1.25f:1)*ascMult());
    int v=T[e->ty].o; if(rnd(0,1)<.05f)v=16;
    v=std::max(1,iround(v*(1+2*greed/100)));
    OB.push_back({e->x,e->y,rnd(-80,80),rnd(-80,80),8,v});
    greed=fminf(100,greed+4); cbAdd(1); if(wtL>0&&wtL<3)wtL+=3;
    if(!HC&&(e->ty=="brute"||e->ty=="bomber")&&rnd(0,1)<.25f)HD.push_back({e->x,e->y,6,8});
    if(e->ty=="splitter")for(int i=0;i<2;i++)mkE("splitlet",e->x+(i?12:-12),e->y);
    if(wmod=="SHATTER")for(int i=0;i<3;i++)shoot("fire",e->x,e->y,rnd(0,TAU),200,.15f,2,.6f);
    if(has("vamp")){ int lv=p.ab["vamp"]; if(kills%(lv>2?7:10)==0){ heal(3+2*lv); num(p.x,p.y-24,"+"+to_string(3+2*lv),C(0xee5555),14,.8f);} }
    if(has("drain")){ if(kills%5==0)heal(3); p.rc=fmaxf(0,p.rc-.4f); }
    if(has("shatter")&&dp<3){
        burst(e->x,e->y,8,C(0xff8a2a),260,.35f,3);
        for(size_t i=0;i<E.size();i++){ EP o=E[i];
            if(!o->dead&&D(o->x,o->y,e->x,e->y)<40+15*p.ab["shatter"]){
                float a=atan2f(o->y-e->y,o->x-e->x); hitE(o,2,cosf(a),sinf(a),120,dp+1);
            }
        }
    }
}

// ---------- player actions ----------
bool keyR(){ return IsKeyDown(KEY_D)||IsKeyDown(KEY_RIGHT); }
bool keyL(){ return IsKeyDown(KEY_A)||IsKeyDown(KEY_LEFT); }
bool keyD(){ return IsKeyDown(KEY_S)||IsKeyDown(KEY_DOWN); }
bool keyU(){ return IsKeyDown(KEY_W)||IsKeyDown(KEY_UP); }
void startRoll(){
    if(!dbg){
        if(souls<1){ num(p.x,p.y-26,"NO SOUL",C(0x99aaaa),12,.6f); snd(120,.08f,Au::SQUARE,.03f,-40); return; }
        rollT.erase(std::remove_if(rollT.begin(),rollT.end(),[](float q){return rt-q>=4;}),rollT.end());
        bool sp=rollT.size()>=3; rollT.push_back(rt);
        souls=fmaxf(0,souls-(rel("roll20")?.8f:1)-(sp?2:0));
        if(sp)num(p.x,p.y-38,"SOUL DRAIN",C(0xc27bff),11,.6f);
    }
    p.idle=0;p.mvx=0;p.mvy=0;
    float dx=keyR()-keyL(),dy=keyD()-keyU();
    if(!dx&&!dy){ dx=cosf(p.face);dy=sinf(p.face); }
    float l=hypotf(dx,dy); p.rx=dx/l;p.ry=dy/l;p.roll=p.rd;p.rc=p.rcd+(p.sw>0?.2f:0);p.sw=0;p.post=0;p.rh=false;p.fl=.1f;p.root=0;rid++;
    burst(p.x,p.y+8,8,C(0x8a8678),90,.4f,3); snd(180,.18f,Au::TRI,.04f,300);
    if(has("blink")){
        p.x+=p.rx*(100+50*p.ab["blink"]); p.y+=p.ry*(100+50*p.ab["blink"]);
        if(!(dbg&&dg.nc)){ p.x=clampf(p.x,BL,BR); p.y=clampf(p.y,BT,BB); }
        p.roll=fmaxf(p.rd,.12f); burst(p.x,p.y,12,C(0x7fd0ff),200,.3f,3);
    }
}
void rising(){
    if(st!=PLAY||!((p.roll>0&&p.roll<=p.rd*.6f)||p.post>0))return;
    float a=atan2f(p.ry,p.rx),R2=p.range*1.15f; int n=0;
    p.col=C(0xff8a2a);p.idle=0;p.roll=0;p.post=0;p.nr=.25f;p.sw=.2f;p.sa=a;p.face=a;p.sspin=false;p.sh=1.92f;p.at=fmaxf(p.at,.3f);S.rs++;swing++;
    for(size_t i=0;i<E.size();i++){ EP e=E[i];
        float dx=e->x-p.x,dy=e->y-p.y,d=hypotf(dx,dy); if(d>R2+e->r)continue;
        if(adf(atan2f(dy,dx),a)<1.92f||d<e->r+8){
            float dm=p.dmg*p.dm*(1+p.sb)*1.5f; S.rsd+=dm; n++; float q=d?d:1; hitE(e,dm,dx/q,dy/q,260,0,true);
        }
    }
    if(n){ rollT.clear(); souls=fminf(100,souls+(n>1?2:1)); }
    burst(p.x,p.y,14,C(0xffd9a0),260,.3f,3); shake=fmaxf(shake,6); snd(300,.14f,Au::SAW,.04f,300);
}
bool parry(){
    float reach=rel("parry50")?106:71; PP b; float bd=reach*reach;
    for(auto& q:PR){ if(!q->enemy||q->d>0)continue; float d=(q->x-p.x)*(q->x-p.x)+(q->y-p.y)*(q->y-p.y); if(d<bd){bd=d;b=q;} }
    if(!b)return false;
    p.face=atan2f(b->y-p.y,b->x-p.x);p.sa=p.face;
    bool perf=sqrtf(bd)<=34;
    PR.erase(std::find(PR.begin(),PR.end(),b)); S.par++; p.fl=.08f;
    burst(b->x,b->y,perf?14:8,perf?C(0xfff6a0):WHITE,240,.3f,3);
    if(perf){
        S.perf++; souls=fminf(100,souls+2); cbAdd(3); num(b->x,b->y-14,"PERFECT PARRY",C(0xfff6a0),13,.8f); snd(1400,.2f,Au::SINE,.06f,600);
        EP t; float td=1e9f;
        for(auto& e:E){ float dd=(e->x-b->x)*(e->x-b->x)+(e->y-b->y)*(e->y-b->y); if(!e->dead&&dd<td){td=dd;t=e;} }
        shoot("pb",b->x,b->y,t?atan2f(t->y-b->y,t->x-b->x):b->a+PI,560,0,p.dmg*p.dm*(1+p.sb)*3,1,false,false);
    } else{ cbAdd(2); num(b->x,b->y-14,"PARRY",WHITE,12,.6f); snd(900,.1f,Au::TRI,.05f,200); }
    return true;
}
void pressAtk(){ if(st!=PLAY)return; if(parry())return; rising(); }

// ---------- boss AI ----------
void tp(EP e){
    int k=0; do{ e->x=rnd(BL+60,BR-60); e->y=rnd(BT+50,BB-100);}while(D(e->x,e->y,p.x,p.y)<220&&k++<30);
    e->tx=e->x;e->ty2=e->y; burst(e->x,e->y,20,C(0xc9a0ff),260,.5f,3);
}
void adds(EP e,int n){ for(int i=0;i<n;i++){ bool run=R_()<.4f&&wave>=3; float x=e->x+rnd(-50,50),y=e->y+rnd(-30,50); mkE(run?"runner":"grunt",x,y);} }
void spears(EP e,int n,float sp,float spd,float d){
    float a=atan2f(p.y-e->y,p.x-e->x);
    for(int i=0;i<n;i++)shoot("spear",e->x,e->y,a+(i-(n-1)/2.f)*sp,spd,d,3,3);
}
void orbsAt(EP e,int n,float sp){ for(int i=0;i<n;i++)shoot("orb",e->x,e->y,i*TAU/n,sp,.6f,2,7,true); }
Pt nearP(float mn,float mx){ float a=rnd(0,TAU),d=rnd(mn,mx); return {clampf(p.x+cosf(a)*d,BL,BR),clampf(p.y+sinf(a)*d,BT,BB)}; }
void rain(int n,float r,float w,int dm){ for(int i=0;i<n;i++){ Pt q=nearP(70,200); hz(circ(q.x,q.y,r,w,dm)); } }
void perim(EP e){
    int q=ri(0,3); e->tx=q<2?rnd(BL+40,BR-40):(q==2?BL+30:BR-30); e->ty2=q>=2?rnd(BT+40,BB-40):(q==0?BT+30:BB-30);
}
void dash(EP e,float pa,float len,float wd,float w,float stg){
    float ca=cosf(pa),sa=sinf(pa);
    float ax=ca>.001f?(BR-e->x)/ca:ca<-.001f?(BL-e->x)/ca:1e9f, ay=sa>.001f?(BB-e->y)/sa:sa<-.001f?(BT-e->y)/sa:1e9f;
    float t=fmaxf(60,fminf(fminf(ax,ay),len));
    e->hold=w+.3f;
    Hz h=lineH(e->x,e->y,e->x+ca*t,e->y+sa*t,wd,w,0);
    h.fn=[e,stg](Hz& h){ e->dashing=true;e->dx1=h.x;e->dy1=h.y;e->dx2=h.x2;e->dy2=h.y2;e->dt_=0;e->dstg=stg; };
    hz(h);
}
void bossDo(EP e,const string& a,float pa){
    float ca=cosf(pa),sa=sinf(pa);
    auto rooted=[](Hz h,float t){ h.root=true;h.rt=t;return h; };
    if(a=="hex"){ tp(e); hz(circ(p.x,p.y,70,1,4)); }
    else if(a=="orbs")orbsAt(e,3,95);
    else if(a=="runes"){ Trap t; t.k="fr";t.x=p.x+rnd(-60,60);t.y=p.y+rnd(-60,60);t.r=60;t.arm=.8f;t.life=9;TR.push_back(t); }
    else if(a=="chains")hz(rooted(circ(p.x,p.y,55,.9f,0),1.3f));
    else if(a=="slam"){ Hz h=circ(e->x,e->y,260,1,0); h.fn=[](Hz& h){ring(h.x,h.y,300,4,0,h.src,260);}; hz(h); }
    else if(a=="charge")dash(e,pa,900,43,.6f,.9f);
    else if(a=="adds")adds(e,4);
    else if(a=="blades"){ e->blade=5.8f;e->ba=0; }
    else if(a=="bash")dash(e,pa,330,48,.7f,.5f);
    else if(a=="icicles")rain(5,30,1,2);
    else if(a=="avalanche"){ float hh=(BB-BT)*.4f; hz(lineH(BL-20,BT+hh/2,BR+20,BT+hh/2,hh/2,1.5f,4)); banner("AVALANCHE - STAY BELOW THE BAND",C(0xbfe8ff),1.5f); }
    else if(a=="hamthrow")shoot("fire",e->x,e->y,pa,300,.6f,2,4);
    else if(a=="rain"){ rain(5,40,1,2); if(!e->summoned){e->summoned=true;adds(e,2);} }
    else if(a=="forge"){ Hz h=circ(W/2,H/2,100,.9f,0); h.fn=[](Hz& h){ring(h.x,h.y,280,4,0,h.src,500);}; hz(h); rain(3,40,1,2); e->pt=2; }
    else if(a=="wrap"){ e->hold=.9f; hz(rooted(lineH(e->x,e->y,e->x+ca*420,e->y+sa*420,28,.8f,0),.6f)); }
    else if(a=="tent")for(int i=-1;i<=1;i++)hz(cone(e->x,e->y,pa+i*.9f,.3f,320,.9f,4));
    else if(a=="curse")hz(circ(p.x,p.y,80,1,2,3));
    else if(a=="rush")dash(e,pa,1000,48,.8f,1.4f);
    else if(a=="sweep"){ e->hold=1; hz(cone(e->x,e->y,pa,1.57f,140,.8f,4)); }
    else if(a=="roar"){ e->hold=.9f; hz(rooted(circ(e->x,e->y,220,.9f,0),.6f)); adds(e,2); }
    else if(a=="bite")dash(e,pa,420,45,.8f,0);
    else if(a=="spout")hz(lineH(e->x,e->y,e->x+ca*600,e->y+sa*600,20,1,2));
    else if(a=="tail"){ float ox=W-e->x,oy=H-e->y; hz(cone(ox,oy,atan2f(H/2-oy,W/2-ox),.5f,380,1,4)); }
    else if(a=="tide"){ bool top=rnd(0,1)<.5f; float y=top?BT+(BB-BT)/4:BB-(BB-BT)/4;
        hz(lineH(BL-20,y,BR+20,y,(BB-BT)/4,1.8f,4)); banner(string("TIDAL WAVE - CROSS TO THE ")+(top?"LOWER":"UPPER")+" HALF",C(0x7fe0ff),1.6f); }
    else if(a=="combo"){ e->hold=1.5f; hz(cone(e->x,e->y,pa,.6f,110,.5f,2)); hz(cone(e->x,e->y,pa,1,130,.9f,2)); hz(circ(e->x,e->y,110,1.3f,4)); }
    else if(a=="rdash")dash(e,pa,480,40,.5f,.8f);
    else if(a=="kunai")for(int i=-1;i<=1;i++)shoot("arrow",e->x,e->y,pa+i*.15f,520,.6f,2,2);
    else if(a=="snap")hz(cone(e->x,e->y,pa,.5f,380,.9f,4));
    else if(a=="palm")hz(circ(p.x,p.y,120,1.3f,4));
    else if(a=="walk")tp(e);
    else if(a=="crush"){ bool l=rnd(0,1)<.5f; float x=l?BL+(BR-BL)/4:BR-(BR-BL)/4;
        hz(lineH(x,BT-20,x,BB+20,(BR-BL)/4,1.6f,4)); banner("CRUSH - GET TO THE OTHER SIDE",C(0xff9a7a),1.5f); }
}
void bossAct(EP e,float dt){
    if(e->n=="NECRO"){
        int ph=e->hp>e->max*.66f?1:e->hp>e->max*.33f?2:3;
        if(ph!=e->ph){ e->ph=ph; banner(ph==2?"PHASE II":"PHASE III - ENRAGED",C(0x9fff9f),2); shake=14; if(ph==3)dark=.45f; if(ph==2)tp(e); }
        if(e->chan>0){
            e->chan-=dt;
            if(e->cd>=e->max*.03f){ e->chan=0;e->stun=3;e->pt=3; banner("SPELL INTERRUPTED",C(0xffc84a),1.5f); shake=12; burst(e->x,e->y,30,C(0x9fff9f),300,.6f,3); }
            else if(e->chan<=0){
                for(int i=0;i<3;i++)ring(e->x,e->y,320,100,-i*260,"GRIME - DEATH SPELL",0);
                banner("DEATH SPELL - ROLL THE RINGS!",C(0xff4040),1.5f); e->pt=2.8f;
            }
            return;
        }
        e->pt-=dt; if(e->pt>0)return;
        if(ph==1){ if(e->seq++%2)spears(e,3,.2f,380,.7f); else adds(e,5); e->pt=2.6f; }
        else if(ph==2){
            int s=e->seq++%3;
            if(s==0){ tp(e);p.wslow=5;e->chan=6;e->cd=0;banner("INTERRUPT THE DEATH SPELL!",C(0xc9a0ff),2); }
            else if(s==1)spears(e,3,.2f,420,.7f); else adds(e,3);
            e->pt=2.2f;
        } else{ orbsAt(e,6,110); spears(e,5,.16f,480,.6f); adds(e,3); e->pt=3; }
        return;
    }
    e->pt-=dt; if(e->pt>0)return;
    if(e->n=="LEVI"&&e->inv){ e->pt=.5f; return; }
    if(e->n=="ALERD"&&!e->p2&&e->hp<e->max*.5f){ e->p2=true;e->stun=2;e->pt=2;banner("SIR ALERD KNEELS - STRIKE!",C(0xcfd8e8),1.6f);return; }
    auto& L=BLS[e->n]; float hr=e->hp/e->max; string a=L[ri(0,(int)L.size()-1)];
    if((a=="tent"||a=="curse")&&hr>.5f)a="wrap";
    if(e->n=="SMITH")a=hr<.25f?(e->seq++%2?"forge":"rain"):hr<.5f?(e->seq++%2?"rain":"slam"):(a=="rain"?"slam":a);
    if((a=="tide"||a=="crush")&&hr>.35f)a=e->n=="LEVI"?"bite":"palm";
    e->pt=fmaxf(1.4f,2.6f-wave*.02f)*(e->p2?.7f:1);
    float pa=atan2f(p.y-e->y,p.x-e->x);
    curSrc=NAME[e->n]+" - "+AN[a];
    bossDo(e,a,pa);
}

// ---------- hazards over time ----------
void biomeHaz(float dt){
    bhT-=dt; if(bhT>0)return;
    int k=bi; if(bi==9){ int o[]={0,4,6,7}; k=o[ri(0,3)]; }
    auto sp=[](float r,float w,int dm,const char* src){
        float x,y; int n=0; do{ x=rnd(BL+30,BR-30);y=rnd(BT+30,BB-30);}while(D(x,y,p.x,p.y)<90&&n++<12);
        Hz h=circ(x,y,r,w,dm); h.src=src; hz(h); };
    if(k==0){ sp(40,.8f,2,"FALLING DEBRIS");bhT=3; }
    else if(k==4){ sp(45,1,2,"LAVA ERUPTION");bhT=2.6f; }
    else if(k==7){ sp(75,1.3f,4,"FALLING CHANDELIER");bhT=7; }
    else if(k==6){ float x=rnd(BL+30,BR-30); if(fabsf(x-p.x)>40){ Hz h=lineH(x,BT,x,BB,10,1,2);h.src="CAUSTIC BEAM";hz(h);} bhT=4; }
    else if(k==5){ float a=rnd(0,TAU); p.wind={cosf(a)*90,sinf(a)*90,1,2.5f,a}; bhT=9; }
    else if(k==3){ Trap t; t.k="st";t.y=rnd(BT+60,BB-60);t.x=BL-120;t.arm=1.2f;TR.push_back(t); bhT=20; }
    else bhT=5;
    if(bi==9)bhT*=2;
}
void waveTimer(float dt){
    if(wave%5==0)return;
    for(auto& e:E) if(e->boss)return;
    wtL-=dt; if(wtL>0)return;
    if(ar.shr<FLR()){ ar.shr=fminf(FLR(),ar.shr+.025f); ar.ts=1-ar.shr; banner("THE DARK CLOSES IN",C(0xb3202a),1.5f); rpul=.6f; snd(70,.5f,Au::SAW,.05f,-20); wtL=20; }
    else{ wtL=4; for(int i=0;i<2;i++){ Pt q=nearP(180,260); PD.push_back({q.x,q.y,"brute",.9f,.9f}); } banner("THE DARK SENDS ELITES",C(0xb3202a),1); }
}
void soulUp(){
    S.lv++; p.sb=fminf(.2f,.02f*S.lv); int h=0;
    if(!HC){ int b=p.hp; heal((int)(p.max*.15f)); h=p.hp-b; }
    S.hs+=h; vfl=.3f;
    num(p.x,p.y-30,h?"+"+to_string(h):"SOUL LEVEL UP",C(0xc27bff),16,1);
    if(h)num(p.x,p.y-46,"SOUL LEVEL UP",C(0xc27bff),12,1);
    snd(700,.25f,Au::SINE,.05f,500);
}
void chorusAct(EP e){
    for(auto& o:E) if(o!=e&&!o->dead&&!o->boss&&o->hp<o->max&&D(o->x,o->y,e->x,e->y)<230){
        o->hp=fminf(o->max,o->hp+4); e->bx=o->x;e->by=o->y;e->bat=rt; num(o->x,o->y-14,"+4",C(0x6fe06f),11,.6f); e->ct=2.2f; return; }
    e->ct=.8f;
}

// ---------- ability picks ----------
int sel=0;
void buildOffers(){
    vector<Ability> pool;
    for(int i=0;i<NAB;i++){ auto& a=ALL[i];
        if((a.rar<2||wave>=15)&&p.ab[a.id]<(STK.count(a.id)||TIERED.count(a.id)?3:1)&&!(HC&&HCB.count(a.id)))pool.push_back(a); }
    offers.clear();
    Rng orn=mul((uint64_t)hsh(seedStr)+abN*131+7+rrN*977);
    size_t want=(asc(3)?2:3)+(rel("slot")?1:0);
    while(offers.size()<want&&!pool.empty()){
        float tot=0; for(auto& a:pool)tot+=RW[a.rar]*(has(a.id)?2:1);
        float r=orn()*tot; size_t j=0;
        for(;j+1<pool.size();j++){ r-=RW[pool[j].rar]*(has(pool[j].id)?2:1); if(r<=0)break; }
        offers.push_back(pool[j]); pool.erase(pool.begin()+j);
    }
    if(scrN%3==0&&!offers.empty())offers.back()=ALL[NAB+(int)(orn()*NCURSE)];
    sel=0; st=PICK; snd(500,.2f,Au::SINE,.04f,300);
}
void offerPick(){ pickQ.erase(pickQ.begin()); rrN=0;rrC=0;scrN++; buildOffers(); }
void choose(int i){
    if(i<0||i>=(int)offers.size())return;
    Ability a=offers[i]; p.ab[a.id]++; order_.push_back(a); if(a.fn)a.fn(p);
    p.hp=std::min(p.hp,p.max); abN++; st=PLAY; snd(440,.1f,Au::SQUARE,.04f,200); ckpt();
}
void doReroll(){
    if(p.rr>0)p.rr--; else if(cb>=20&&!rrC){ cb=0;rrC=1; } else{ Toast("No reroll available"); return; }
    rrN++; buildOffers(); snd(600,.1f,Au::SQUARE,.04f,200);
}

// ---------- run lifecycle ----------
void applyArmory(){
    if(HC||dbg||dailyRun||prac)return;
    auto L=[](const string& id){ return (int)Save::num("arm.normal."+id); };
    p.dm*=1+.05f*L("steel"); p.spd*=1+.03f*L("boots"); p.rcd*=1-.04f*L("shadow");
    int hp=std::min(140,100+10*L("iron")); p.max=hp;p.hp=hp;p.gh=hp; p.pr*=1+.1f*L("orb"); souls=10+5*L("rem"); p.rr=L("dh");
    if(L("oath")){
        vector<Ability> pool; for(int i=0;i<NAB;i++) if(ALL[i].rar==0)pool.push_back(ALL[i]);
        Rng r=mul((uint64_t)hsh(seedStr)+99); Ability a=pool[(int)(r()*pool.size())];
        p.ab[a.id]=1; if(a.fn)a.fn(p); order_.push_back(a); abN++;
    }
}
void reset(){
    p=Player();
    noBank=!nextSeed.empty(); seedStr=nextSeed.empty()?rs():nextSeed; nextSeed.clear();
    dailyRun=seedStr.size()==9&&seedStr[0]=='D'&&seedStr.find_first_not_of("0123456789",1)==string::npos;
    rg=mul(hsh(seedStr));
    S=Stats(); ar=Arena(); BL=16;BR=W-16;BT=16;BB=H-16;
    DC.clear();E.clear();PR.clear();OB.clear();TR.clear();HZ.clear();FX.clear();NM.clear();PD.clear();TK.clear();CP.clear();HD.clear();pH.clear();
    PT.on=false;fade=0;bi=0;bhT=3;esm=1;dtm=1;scrN=0;score=0;swarmQ=0;wmod="";souls=10;cb=0;cbT=0;greed=0;rollT.clear();wtL=45;rpul=0;
    wave=1;kills=0;rt=0;hs_=0;shake=0;slowT=0;hurtFl=0;ban.on=false;pickQ.clear();offers.clear();order_.clear();orbs=0;abN=0;gap=0;clr=false;calm=0;dark=0;introT=0;introN="";swing=0;rid=0;bossType="";ts_=1;
    startWave(); applyArmory();
}
void jumpWave(int w){
    wave=w;PD.clear();E.clear();PR.clear();HZ.clear();TR.clear();clr=false;PT.on=false;gap=0;startWave();introT=0;
    if(LAD.count(w))spawnBoss();
}
int bossWave(string n){ for(auto& c:n)c=toupper(c); for(auto& [w,b]:LAD) if(b==n)return w; return 0; }
void begin(){
    if(!prac&&!dbg)Save::erasePrefix("run.");
    if(nextSeed.empty()){ nextSeed=seedIn; }
    reset(); st=PLAY;
    if(prac&&!pracBoss.empty())jumpWave(bossWave(pracBoss));
}
void ckpt(){
    if(dbg||prac||st==OVER||st==WIN)return;
    bool bd=false; for(auto& e:E) if(e->boss&&!e->dead)bd=true;
    int w=wave+((clr&&wave%5!=0)?1:(!bd&&!bossType.empty()&&wave%5==0&&introT<=0&&swarmQ<=0)?1:0);
    Save::erasePrefix("run.");
    Save::set("run.seed",seedStr); Save::set("run.wave",w); Save::set("run.hp",p.hp); Save::set("run.max",p.max);
    Save::set("run.orbs",orbs); Save::set("run.lv",S.lv); Save::set("run.collected",S.orbs); Save::set("run.sb",p.sb);
    Save::set("run.time",rt); Save::set("run.hc",HC?1:0); Save::set("run.savedAt",(double)time(nullptr));
    string ab; for(auto& [k,v]:p.ab) if(v>0)ab+=k+":"+to_string(v)+",";
    Save::set("run.ab",ab);
    Save::set("run.score",score); Save::set("run.kills",kills); Save::set("run.souls",souls); Save::set("run.rr",p.rr);
    Save::set("run.scrN",scrN); Save::set("run.nobank",noBank?1:0); Save::set("run.used",p.used?1:0);
    Save::set("run.picks",(double)(pickQ.size()+TK.size()+(st==PICK?1:0)));
    int am=0; for(int i=0;i<5;i++)am|=ascOn[i]<<i;
    Save::set("run.asc",am);
    string rl; for(auto& r:p.rel)rl+=r+",";
    Save::set("run.rel",rl);
    Save::flush();
}
bool resumable(){ return Save::num("run.wave")>=1&&Save::num("run.max")>0; }
void resume(){
    if(!resumable())return;
    auto saved=Save::data;
    auto N=[](const string& k){ return Save::num("run."+k); };
    prac=false; HC=N("hc")!=0; best=HC?bH:bN;
    for(int i=0;i<5;i++)ascOn[i]=((int)N("asc")>>i)&1;
    nextSeed=Save::str("run.seed"); reset(); noBank=N("nobank")!=0;
    PD.clear();TR.clear();HZ.clear();PR.clear();E.clear();
    wave=std::max(1,(int)N("wave")); ar.shr=0;
    for(int w=3;w<wave;w++) if(w%5)ar.shr=fminf(FLR(),ar.shr+.012f);
    ar.s=ar.ts=1-ar.shr;
    order_.clear(); p.ab.clear(); abN=0;
    std::istringstream in(Save::str("run.ab")); string it;
    while(std::getline(in,it,',')){
        auto c=it.find(':'); if(c==string::npos)continue;
        string id=it.substr(0,c); int t=atoi(it.c_str()+c+1);
        for(auto& d:ALL) if(d.id==id){
            for(int i=0;i<t;i++){ p.ab[id]=i+1; if(d.fn)d.fn(p); }
            order_.push_back(d); abN+=t; break; }
    }
    p.max=N("max"); p.hp=std::min((int)N("hp"),p.max); p.gh=p.hp; S.orbs=N("collected");
    p.rel.clear(); std::istringstream ir(Save::str("run.rel")); while(std::getline(ir,it,',')) for(auto& r:RELICS) if(r.id==it)p.rel.push_back(it);
    S.lv=N("lv"); p.sb=N("sb"); orbs=N("orbs"); rt=N("time");
    score=N("score"); kills=N("kills"); souls=N("souls"); p.rr=N("rr"); scrN=N("scrN"); p.used=N("used")!=0;
    for(int i=0;i<(int)N("picks");i++)pickQ.push_back("saved");
    noHeal=true; startWave(); noHeal=false; st=PLAY;
}

// ---------- update ----------
void update(float rdt){
    ar.s+=(ar.ts-ar.s)*fminf(1,rdt*3);
    BL=W/2-W*ar.s/2+16;BR=W/2+W*ar.s/2-16;BT=H/2-H*ar.s/2+16;BB=H/2+H*ar.s/2-16;
    slowT=fmaxf(0,slowT-rdt); ts_=(!SET.rm&&(slowT>0||introT>0||(clr&&gap>1.5f)))?.35f:1;
    float dt=rdt*ts_;
    rt+=rdt; hurtFl=fmaxf(0,hurtFl-rdt); shake=fmaxf(0,shake-rdt*40);
    if(ban.on){ ban.t-=rdt; if(ban.t<=0)ban.on=false; }
    if(swarmQ>0){ swarmQ-=dt; if(swarmQ<=0){ bossType="SWARM"; spawnBoss(); } }
    if(introT>0){ introT-=rdt; shake=fmaxf(shake,5); if(introT<=0)spawnBoss(); }
    // player
    float ix=keyR()-keyL(),iy=keyD()-keyU();
    p.rc=dbg?0:fmaxf(0,p.rc-dt); p.post=fmaxf(0,p.post-dt); p.nr=fmaxf(0,p.nr-dt); p.buf=fmaxf(0,p.buf-rdt);
    if(p.buf>0&&p.rc<=0&&p.roll<=0&&p.nr<=0&&!clr){ p.buf=0;startRoll(); }
    p.hurt=fmaxf(0,p.hurt-dt); p.fl=fmaxf(0,p.fl-dt); p.sw=fmaxf(0,p.sw-dt);
    pHt+=dt; if(pHt>.1f){ pHt=0; pH.push_back({p.x,p.y}); if(pH.size()>10)pH.erase(pH.begin()); }
    p.at-=dt; p.idle+=dt; souls=fminf(100,souls+dt/2.5f);
    if(cb>0&&rt-cbT>2){ cb--; cbT=rt; }
    p.root=fmaxf(0,p.root-dt); p.wslow=fmaxf(0,p.wslow-dt); p.tt+=dt;
    if(p.roll>0){
        p.roll-=dt; if(p.roll<=0)p.post=.12f;
        p.x+=p.rx*520*dt; p.y+=p.ry*520*dt;
        if(!SET.rm&&SET.gx&&((int)(p.tt*40))%2==0)p.tr.push_back({p.x,p.y,.25f});
    } else if((ix||iy)&&p.root<=0){
        float l=hypotf(ix,iy),m=p.spd*(p.idle>=3?1.1f:1);
        if(p.sw>0&&!dbg)m*=.45f;
        if(dbg&&(IsKeyDown(KEY_LEFT_SHIFT)||IsKeyDown(KEY_RIGHT_SHIFT)))m*=3;
        if(p.slow)m*=.5f;
        if(p.wslow>0)m*=.6f;
        float vx=ix/l*m,vy=iy/l*m;
        if(p.slick){ p.mvx+=(vx-p.mvx)*fminf(1,dt*2); p.mvy+=(vy-p.mvy)*fminf(1,dt*2); vx=p.mvx;vy=p.mvy; }
        else{ p.mvx=vx;p.mvy=vy; }
        p.x+=vx*dt; p.y+=vy*dt; p.face=atan2f(iy,ix);
    }
    if(!(dbg&&dg.nc)){ p.x=clampf(p.x,BL,BR); p.y=clampf(p.y,BT,BB); }
    if(p.wind.t>0){ if(p.wind.w>0)p.wind.w-=dt; else{ p.wind.t-=dt; p.x=clampf(p.x+p.wind.vx*dt,BL,BR); p.y=clampf(p.y+p.wind.vy*dt,BT,BB); } }
    for(int i=(int)p.tr.size()-1;i>=0;i--){ p.tr[i].t-=rdt; if(p.tr[i].t<=0)p.tr.erase(p.tr.begin()+i); }
    // auto attack
    if(p.roll<=0&&p.at<=0){
        EP b; float bd=(p.range+40)*(p.range+40);
        for(auto& e:E){ float d=(e->x-p.x)*(e->x-p.x)+(e->y-p.y)*(e->y-p.y); if(d<bd){bd=d;b=e;} }
        if(b){
            swing++; p.sn++; bool spin=has("spin"); float m=1;
            if(has("storm")&&p.sn%5==0){ spin=true;m=2; }
            bool ust=p.idle>=3,brk=p.spam>=3; if(ust)m*=3; if(brk)m*=.2f;
            float ai=p.ai*(has("over")?1-(.3f+.15f*p.ab["over"])*(1-(float)p.hp/p.max):1);
            p.at=ai;p.sw=.16f;p.sa=atan2f(b->y-p.y,b->x-p.x);p.face=p.sa;p.sspin=spin;p.sh=ust?1.4f:.95f;p.col=C(brk?0x777777:ust?0xfff3b0:0xff8a2a);
            if(ust)snd(900,.2f,Au::SAW,.05f,900);
            snd(400,.07f,Au::TRI,.03f,-200);
            int hitN=0;
            for(size_t j=0;j<E.size();j++){ EP e=E[j];
                float dx=e->x-p.x,dy=e->y-p.y,d=hypotf(dx,dy); if(d>p.range+e->r)continue;
                if(spin||adf(atan2f(dy,dx),p.sa)<p.sh||d<e->r+8){ hitN++; float q=d?d:1; hitE(e,p.dmg*p.dm*(1+p.sb)*m,dx/q,dy/q,220,0,true); }
            }
            if(hitN){ p.spam=0; if(ust){S.us++;num(p.x,p.y-30,"SHING",C(0xffe9a0),14,.8f);} else if(brk)num(p.x,p.y-30,"BROKEN STANCE",C(0x888888),12,.8f); }
            else{ p.spam++; if(p.spam==3)num(p.x,p.y-30,"BROKEN STANCE",C(0x888888),12,.8f); }
            p.idle=0;
            if(has("phantom")&&p.sn%3==0){ int lv=p.ab["phantom"];
                for(int i=0;i<lv;i++)shoot("pb",p.x,p.y,p.sa+(i-(lv-1)/2.f)*.25f,420,0,p.dmg*p.dm*(1+p.sb),.5f+.1f*lv,false,false); }
        }
    }
    // spawns
    for(int i=(int)PD.size()-1;i>=0;i--){
        auto& s=PD[i]; s.x=clampf(s.x,BL,BR); s.y=clampf(s.y,BT,BB); s.w-=dt;
        if(s.w<=0&&E.size()<140){ mkE(s.ty,s.x,s.y); PD.erase(PD.begin()+i); }
    }
    // enemies
    bool nearBy=false;
    for(size_t i=0;i<E.size();i++){
        EP e=E[i]; if(e->dead)continue;
        float dx=p.x-e->x,dy=p.y-e->y,d=hypotf(dx,dy); if(d==0)d=1;
        if(d<170)nearBy=true;
        float sp=e->sp,mx=0,my=0;
        if(has("frost")&&d<50+40*p.ab["frost"])sp*=(p.ab["frost"]>2?.5f:.6f);
        EType b=e->boss?EType{}:T[e->ty];
        e->fl=fmaxf(0,e->fl-rdt); e->th-=dt;
        if(e->ty=="shielder"){ float da=atan2f(dy,dx)-e->sf; da=atan2f(sinf(da),cosf(da)); e->sf+=clampf(da,-1.6f*dt,1.6f*dt); }
        if(e->boss){
            e->stun=fmaxf(0,e->stun-dt);
            if(e->dashing){
                e->dt_+=dt/.5f; float k=fminf(1,e->dt_);
                e->x=e->dx1+(e->dx2-e->dx1)*k; e->y=e->dy1+(e->dy2-e->dy1)*k;
                if(k>=1){ float sg=e->dstg; e->dashing=false; e->tx=e->x;e->ty2=e->y; if(sg>0){e->stun=sg;num(e->x,e->y-50,"STAGGERED",C(0xffc84a),16,sg);} }
            } else if(CH.count(e->n)){
                if(e->hold>0)e->hold-=dt; else{ mx=dx/d;my=dy/d;sp=CH[e->n]; }
            } else{ e->x+=(e->tx-e->x)*fminf(1,dt*2.5f); e->y+=(e->ty2-e->y)*fminf(1,dt*2.5f); }
            if(e->stun<=0&&introT<=0)bossAct(e,dt);
            if(e->n=="LEVI"&&introT<=0){
                e->dv-=dt;
                if(e->dv<=0){ e->inv=!e->inv; e->dv=e->inv?3.5f:3; if(!e->inv){ perim(e); num(e->x,e->y-50,"SURFACED",C(0x7fe0ff),14,1); } }
            }
            if(e->blade>0){
                e->blade-=dt; e->ba+=dt*2.2f;
                if(e->blade<4.9f)for(int k=0;k<2;k++){ float a=e->ba+k*PI,bx=e->x+cosf(a)*100,by=e->y+sinf(a)*100;
                    if(D(bx,by,p.x,p.y)<20)hurt(DMG::TRAP,"SKELETON KING - SPINNING BLADES"); }
            }
        } else if(b.rng){
            int dir=d<b.rng-40?-1:d>b.rng+40?1:0; mx=dx/d*dir;my=dy/d*dir;
            if(!dir){ mx=-dy/d*.5f;my=dx/d*.5f; }
            e->ct-=dt;
            if(e->ct<=0&&d<560){
                float a=atan2f(dy,dx);
                if(e->ty=="archer"){ shoot("arrow",e->x,e->y,a,520,.7f,2,2); e->ct=2.8f; }
                else if(e->ty=="hexer"){ shoot("orb",e->x,e->y,a,95,.5f,2,7,true); e->ct=4; }
                else if(e->ty=="bomber"){ Hz h=circ(p.x,p.y,55,1.1f,4); h.bomb=true;h.sx=e->x;h.sy=e->y;h.src="BOMBARDIER - BOMB"; hz(h); e->ct=3.8f; }
                else chorusAct(e);
            }
        } else{
            float tx_=p.x,ty_=p.y;
            if(d>150){ tx_+=cosf(e->ang)*100; ty_+=sinf(e->ang)*100; }
            if(e->ty=="mirror"){ Pt q=pH.empty()?Pt{p.x,p.y}:pH[0]; tx_=W-q.x; ty_=H-q.y; }
            float ux=tx_-e->x,uy=ty_-e->y,ul=hypotf(ux,uy); if(ul==0)ul=1; mx=ux/ul;my=uy/ul;
            if(e->ty=="grabber"){
                e->ct-=dt;
                if(e->gw>0){ e->gw-=dt;mx=my=0; if(e->gw<=0){e->lg=.25f;e->lx=dx/d;e->ly=dy/d;} }
                else if(e->lg>0){ e->lg-=dt;mx=e->lx;my=e->ly;sp=700; }
                else if(e->ct<=0&&d<280){ e->gw=.7f;e->ct=3.5f; }
            }
        }
        float vx=mx*sp+e->kx,vy=my*sp+e->ky;
        for(size_t j=i+1;j<E.size();j++){
            Enemy* o=E[j].get(); float ox=e->x-o->x,oy=e->y-o->y,md=e->r+o->r;
            if(ox*ox+oy*oy<md*md&&!o->dead){
                float od=hypotf(ox,oy); if(od==0)od=1; float ps=(md-od)*6;
                vx+=ox/od*ps;vy+=oy/od*ps; if(!o->boss){ o->x-=ox/od*ps*dt;o->y-=oy/od*ps*dt; }
            }
        }
        if(!e->dashing){ e->x+=vx*dt;e->y+=vy*dt; }
        e->x=clampf(e->x,BL,BR);e->y=clampf(e->y,BT,BB);
        e->kx*=fmaxf(0,1-8*dt);e->ky*=fmaxf(0,1-8*dt);
        if(!b.rng&&!e->inv&&d<e->r+9){
            if(p.roll>0){
                if(!p.rh){
                    p.rh=true; slowT=has("dilate")?.6f:.1f; num(p.x,p.y-26,"DODGE!",C(0x7fb0ff),14,.8f); snd(600,.12f,Au::SINE,.04f,400);
                    if(has("riposte")){
                        int lv=p.ab["riposte"]; burst(p.x,p.y,16,C(0x7fb0ff),300,.4f,3);
                        for(size_t j=0;j<E.size();j++){ EP o=E[j];
                            if(!o->dead&&D(o->x,o->y,p.x,p.y)<90+20*lv)hitE(o,p.dmg*p.dm*(1+p.sb)*(1+.5f*lv),(o->x-p.x)/110,(o->y-p.y)/110,260,1); }
                    }
                }
                if(has("shock")&&e->rid!=rid){ e->rid=rid; hitE(e,p.dmg*p.dm*(1+p.sb)*p.ab["shock"],-dx/d,-dy/d,260,0); }
            } else{
                if(has("thorns")&&e->th<=0){ e->th=.5f; hitE(e,2+2*p.ab["thorns"],-dx/d,-dy/d,160,1); }
                if(!e->dead){
                    int hp0=p.hp;
                    hurt(e->boss||T[e->ty].d>=4?DMG::BIG:DMG::SMALL,NAME[e->boss?e->n:e->ty]+" - CONTACT");
                    if(p.hp<hp0){ e->kx-=dx/d*300;e->ky-=dy/d*300; if(e->ty=="grabber")p.root=1; }
                }
            }
        }
    }
    E.erase(std::remove_if(E.begin(),E.end(),[](const EP& e){return e->dead;}),E.end());
    if(nearBy||p.hurt>0)calm=0; else calm+=dt;
    if(calm>6&&!clr&&introT<=0&&PD.empty()&&E.size()<100){
        calm=0; float a=rnd(0,TAU);
        for(int i=0;i<5;i++){ float x=p.x+cosf(a)*270+rnd(-40,40),y=p.y+sinf(a)*270+rnd(-40,40);
            PD.push_back({x,y,R_()<.4f&&wave>=3?"runner":"grunt",.9f,.9f}); }
        banner("THEY CLOSE IN",C(0xb3202a),1);
    }
    // projectiles
    for(int i=(int)PR.size()-1;i>=0;i--){
        if(i>=(int)PR.size())continue;
        PP q=PR[i];
        if(!q->sn){ q->sn=true; bes("projectiles",q->k,"seen"); }
        if(q->d>0){ q->d-=dt; if(q->k=="arrow"&&q->d>.15f)q->a=atan2f(p.y-q->y,p.x-q->x); continue; }
        if(q->home){ float ta=atan2f(p.y-q->y,p.x-q->x),da=ta-q->a; da=atan2f(sinf(da),cosf(da)); q->a+=clampf(da,-1.6f*dt,1.6f*dt); }
        float pm=asc(4)&&q->enemy?1.25f:1;
        q->x+=cosf(q->a)*q->sp*dt*pm; q->y+=sinf(q->a)*q->sp*dt*pm; q->life-=dt;
        bool rm=q->life<=0||q->x<BL-20||q->x>BR+20||q->y<BT-20||q->y>BB+20;
        if(!q->enemy){
            for(size_t j=0;j<E.size();j++){ EP e=E[j];
                if(!e->dead&&!q->hit.count(e->id)&&D(q->x,q->y,e->x,e->y)<e->r+8){ q->hit.insert(e->id); hitE(e,q->dmg,cosf(q->a),sinf(q->a),160,0); } }
        } else if(!rm){
            if(D(q->x,q->y,p.x,p.y)<11){ hurt(DMG::PROJECTILE,PS.count(q->k)?PS[q->k]:"PROJECTILE"); rm=true; }
            else if(p.sw>0&&inArc(q->x,q->y)){
                rm=true; burst(q->x,q->y,10,C(0xffd9a0),240,.3f,3); OB.push_back({q->x,q->y,0,0,8,1});
                num(q->x,q->y-10,"PARRY",C(0xffd9a0),12,.6f); snd(800,.08f,Au::TRI,.04f,300);
            }
        }
        if(rm){ auto it=std::find(PR.begin(),PR.end(),q); if(it!=PR.end())PR.erase(it); }
    }
    // hazards
    for(int i=(int)HZ.size()-1;i>=0;i--){
        if(i>=(int)HZ.size())continue;
        HzPtr h=HZ[i];
        auto drop=[&]{ auto it=std::find(HZ.begin(),HZ.end(),h); if(it!=HZ.end())HZ.erase(it); };
        if(h->s=='r'){
            h->rad+=h->sp*dt;
            if(!h->done&&h->rad>0&&fabsf(D(p.x,p.y,h->x,h->y)-h->rad)<10){ h->done=true; hurt(hd(h->dmg),h->src); }
            if(h->rad>(h->mx>0?h->mx:760))drop();
            continue;
        }
        if(h->w>0){
            h->w-=dt;
            if(h->w<=0){
                if(h->fn)h->fn(*h);
                if(inHz(*h)){
                    if(h->root){ p.root=h->rt; num(p.x,p.y-24,"ROOTED",C(0x99ffdd),12,.8f); }
                    if(h->dmg&&h->life<=0)hurt(hd(h->dmg),h->src);
                }
                burst(h->x,h->y,8,C(0xff6a2a),200,.3f,3); shake=fmaxf(shake,4); caT=fmaxf(caT,.07f); h->gone=.15f;
            }
        } else if(h->life>0){
            h->life-=dt; h->tk-=dt;
            if(h->tk<=0){ h->tk=.5f; if(inHz(*h)&&h->dmg)hurt(hd(h->dmg),h->src); }
            if(h->life<=0)drop();
        } else{ h->gone-=dt; if(h->gone<=0)drop(); }
    }
    // traps
    p.slow=0;p.slick=false;
    for(int i=(int)TR.size()-1;i>=0;i--){
        Trap& t=TR[i];
        if(!t.sn){ t.sn=true; bes("traps",t.k,"seen"); }
        if(t.arm>0){ t.arm-=dt; continue; }
        if(t.k=="spk"){
            t.ph=fmodf(t.ph+dt,2.2f); if(t.ph<.05f)t.hit=false;
            if(t.ph>=2&&!t.hit&&D(p.x,p.y,t.x,t.y)<t.r+8){ t.hit=true; hurt(DMG::TRAP,"SPIKE PLATE"); }
        } else if(t.k=="fr"){ t.life-=dt; if(D(p.x,p.y,t.x,t.y)<t.r)p.slow=1; if(t.life<=0)TR.erase(TR.begin()+i); }
        else if(t.k=="ice"){ if(D(p.x,p.y,t.x,t.y)<t.r)p.slick=true; }
        else if(t.k=="mire"){ if(D(p.x,p.y,t.x,t.y)<t.r){ p.slow=1; t.pt-=dt; if(t.pt<=0){ t.pt=1; hurt(5,"BOG MIRE"); } } }
        else if(t.k=="st"){ t.x+=170*dt; if(t.x>BR+150)TR.erase(TR.begin()+i); else if(fabsf(p.y-t.y)<45&&fabsf(p.x-t.x)<90)p.slow=1; }
        else{ t.a+=dt*.35f*t.dir; if(segD(p.x,p.y,W/2,H/2,W/2+cosf(t.a)*440,H/2+sinf(t.a)*440)<14)hurt(DMG::TRAP,"SWINGING BLADE"); }
    }
    // orbs & pickups
    for(int i=(int)OB.size()-1;i>=0;i--){
        Orb& o=OB[i]; o.t-=dt; o.x+=o.vx*dt;o.y+=o.vy*dt;o.vx*=.92f;o.vy*=.92f;
        float d=D(o.x,o.y,p.x,p.y);
        if(d<p.pr&&d>0){ o.x+=(p.x-o.x)/d*320*dt; o.y+=(p.y-o.y)/d*320*dt; }
        if(d<14){
            int v=o.v; OB.erase(OB.begin()+i); orbs+=v;S.orbs+=v;souls=fminf(100,souls+v);
            while(S.orbs>=30+45*S.lv)soulUp();
            snd(900+orbs*10%300,.04f,Au::SINE,.015f);
            if(orbs>=cost()){ orbs=0; pickQ.push_back("orb"); banner("SHADOW SURGE",C(0xc27bff),1); }
        } else if(o.t<=0)OB.erase(OB.begin()+i);
    }
    for(int i=(int)TK.size()-1;i>=0;i--) if(D(TK[i].x,TK[i].y,p.x,p.y)<26){ TK.erase(TK.begin()+i); pickQ.push_back("token"); }
    for(int i=(int)CP.size()-1;i>=0;i--){
        Coin& c=CP[i]; float d=D(c.x,c.y,p.x,p.y); if(d==0)d=1;
        if(d<200){ c.x+=(p.x-c.x)/d*300*dt; c.y+=(p.y-c.y)/d*300*dt; }
        if(d<20){ bank(c.k=='c'?"coins":"diamonds",c.n); num(p.x,p.y-30,c.k=='c'?"+COIN":"+DIAMOND",C(c.k=='c'?0xffd84a:0x7fe0ff),14,1); snd(900,.1f,Au::SINE,.04f,400); CP.erase(CP.begin()+i); }
    }
    if(PT.on){
        PT.t+=rdt;
        if(PT.t>5||(IsKeyDown(KEY_ENTER)&&D(p.x,p.y,PT.x,PT.y)<44)){ PT.on=false; gap=0; fade=1; snd(300,.4f,Au::SINE,.05f,600); }
    }
    if(st==PLAY&&introT<=0&&!clr){ biomeHaz(dt); waveTimer(dt); }
    for(int i=(int)HD.size()-1;i>=0;i--){
        Drop& h=HD[i]; float d=D(h.x,h.y,p.x,p.y); if(d==0)d=1; h.t-=dt;
        if(d<150){ h.x+=(p.x-h.x)/d*260*dt; h.y+=(p.y-h.y)/d*260*dt; }
        if(d<18){ int b=p.hp; heal(h.v); int g2=p.hp-b; S.ho+=g2; num(p.x,p.y-30,"+"+to_string(g2),C(0x6fe06f),14,.8f); gfl=.15f; snd(520,.15f,Au::SINE,.04f,300); HD.erase(HD.begin()+i); }
        else if(h.t<=0)HD.erase(HD.begin()+i);
    }
    for(int i=(int)FX.size()-1;i>=0;i--){
        Fx& q=FX[i]; q.t-=rdt; q.x+=q.vx*rdt;q.y+=q.vy*rdt;q.vx*=.94f;q.vy*=.94f;
        if(q.t<=0){ FX[i]=FX.back(); FX.pop_back(); }
    }
    for(int i=(int)NM.size()-1;i>=0;i--){ NM[i].t-=rdt; NM[i].y-=30*rdt; if(NM[i].t<=0)NM.erase(NM.begin()+i); }
    // wave flow
    if(st==PLAY){
        if(!clr&&E.empty()&&PD.empty()&&introT<=0&&swarmQ<=0&&wave<50){
            clr=true; gap=2; slowT=.5f; banner("WAVE CLEARED",C(0x7fb0ff),1.6f);
            if(wave%5==0&&!bossType.empty()){ gap=1e9f; PT={true,W/2,H/2,0,std::min(9,wave/5)}; }
        }
        if(clr){ gap-=rdt; if(gap<=0){ clr=false; wave++; startWave(); ckpt(); } }
        if(!pickQ.empty())offerPick();
    }
}
