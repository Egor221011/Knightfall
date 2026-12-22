// KNIGHTFALL - menus, bestiary, armory, settings, save screen
#pragma once
#include "account.hpp"
string scr="main";
string fld[3]; int focus=0; string authErr; int ms=0; bool editSeed=false; string amode="normal",bmode="normal";
Vector2 mouse{0,0}; bool quitApp=false;
struct Ask{ bool on=false,mask=false; string t,v; std::function<void(string)> cb; } askS;
void ask(const string& t,std::function<void(string)> cb,bool m=false){ askS={true,m,t,"",cb}; }

struct Ent{ const char *id,*cat,*name,*tier,*flavor,*tip; };
const vector<Ent> ENT={
{"grunt","enemies","Skeleton Grunt","Enemy","A rattling footsoldier.","Flanks in packs. Two hits. Roll out of crowds."},
{"runner","enemies","Skeleton Runner","Enemy","Thin, hunched, fast.","Outruns your walk. Roll through it or cut it down."},
{"brute","enemies","Skeleton Brute","Elite","Slow, heavy, hits for 20.","Resists knockback. Kite it and strike from range."},
{"archer","enemies","Bone Archer","Enemy","Keeps its distance.","Red aim line shows 0.7s before the shot. Roll or parry."},
{"hexer","enemies","Hexer","Enemy","A floating caster.","Fires a slow homing orb. Roll through it or cut it."},
{"bomber","enemies","Bombardier","Enemy","Lobs arcing bombs.","Red circle lands in 1.1s. Walk out of it."},
{"shielder","enemies","Shielder","Elite","Castle guard with a frontal shield.","Front hits show BLOCKED. Circle around and strike its flank."},
{"splitter","enemies","Splitter","Elite","Bog horror that bursts apart.","Dies into two fast splitlings. Keep room to roll."},
{"chorus","enemies","Chorus","Elite","Sings the dead back to health.","Green beam heals allies. Kill it first."},
{"mirror","enemies","Mirror","Elite","Echo from the void.","Copies your position from 1s ago, mirrored. Bait it into a wall."},
{"grabber","enemies","Grabber","Elite","Lunges and pins you.","Red arm glow = lunge in 0.7s. Roll sideways to break away."},
{"SWARM","bosses","Swarm Elite","Mini Boss","A champion that leads the swarm.","Slam, charge, summons. Appears on waves 8, 13, 18 and onward."},
{"KING","bosses","Skeleton King","Mini Boss","Crowned lord of the keep.","Beam = dash line, then he is staggered. Roll sideways, then strike."},
{"GOLEM","bosses","Ice Golem","Boss","A walking glacier.","Bash, icicles and an avalanche over the top 40%: stay low."},
{"WITCH","bosses","The Witch","Mini Boss","Bog sorceress.","Teleports, hex circles, homing orbs. Roll out of marked ground."},
{"MUMMY","bosses","The Mummy","Mini Boss","Bound in sand and cloth.","Bandage lines root you; at half HP tentacles sweep. Keep moving."},
{"SMITH","bosses","The Blacksmith","Boss","Master of the volcano forge.","Slams, thrown hammer, lava rain. Phases at 50% and 25%."},
{"MINO","bosses","The Minotaur","Mini Boss","Bullrush brute.","Charges into the wall and is stunned. Roll under the axe sweep."},
{"LEVI","bosses","The Leviathan","Boss","Serpent of the deep.","Only hurt while surfaced. Watch bubbling lines and tail shadows."},
{"ALERD","bosses","Sir Alerd","Mini Boss","A knight who mirrors you.","Three-hit combo, roll-dash, kunai. Kneels at half HP: punish."},
{"HAND","bosses","The Right Hand","Mini Boss","A giant severed hand.","Cone snap, palm slam, and a crush that moves the safe side."},
{"NECRO","bosses","Grime","Final Boss","Herald of bone.","Interrupt the glowing death spell with damage or roll its rings."},
{"arrow","projectiles","Arrow","Projectile","Triangle. Fast.","Fired after a red aim line. Roll through or parry."},
{"orb","projectiles","Homing Orb","Projectile","Diamond. Slow, turns.","Outpace it, roll through it, or cut it."},
{"spear","projectiles","Bone Spear","Projectile","Triangle, green. Fan volleys.","Aim lines are fixed. Step out of the fan."},
{"fire","projectiles","Fireball","Projectile","Circle with a ring.","Hammers and fire barrages. Sidestep or parry."},
{"pb","projectiles","Phantom Blade","Projectile","Your own spectral slash.","Fired by the Phantom Blade ability."},
{"spk","traps","Spike Plate","Trap","Pulses red, then erupts.","Leave the plate when it glows."},
{"fr","traps","Frost Rune","Trap","Icy slowing zone.","Slows you by half. Route around it."},
{"pen","traps","Pendulum","Trap","A slow sweeping blade.","Cross behind it or roll through."},
{"ice","traps","Ice Patch","Trap","Slick ice.","You slide. Plan turns early."},
{"mire","traps","Bog Mire","Trap","Poisonous mud.","Slows and drains 5 HP a second."},
{"st","traps","Sand Storm","Trap","A sweeping lane of sand.","Slows you. Step out of the lane."}};
bool seenEnt(const Ent& e){ return Save::data.count(string("bes.")+bmode+"."+e.cat+"."+e.id+".first"); }
bool knownEnt(const Ent& e){ string id=e.id; return seenEnt(e)||id=="grunt"||id=="runner"; }

void loadSettings(){
    auto G=[](const char* k,int& v,int hi){ v=std::max(0,std::min(hi,(int)Save::num(string("set.")+k,v))); };
    SET=Settings();
    G("mv",SET.mv,100);G("sv",SET.sv,100);G("mu",SET.mu,100);G("sh",SET.sh,100);G("fl",SET.fl,100);
    G("hs",SET.hs,1);G("rm",SET.rm,1);G("bs",SET.bs,1);G("fps",SET.fps,1);G("gx",SET.gx,1);G("bm",SET.bm,1);G("hcb",SET.hcb,1);G("gr",SET.gr,1);
}
bool mute=false;
void applyVol(){ float m=mute?0:SET.mv/100.f; Au::musVol=m*SET.mu/100.f; Au::sfxVol=m*SET.sv/100.f*1.6f; }
void sv(){
    auto P=[](const char* k,int v){ Save::set(string("set.")+k,v); };
    P("mv",SET.mv);P("sv",SET.sv);P("mu",SET.mu);P("sh",SET.sh);P("fl",SET.fl);P("hs",SET.hs);P("rm",SET.rm);P("bs",SET.bs);P("fps",SET.fps);P("gx",SET.gx);P("bm",SET.bm);P("hcb",SET.hcb);P("gr",SET.gr);
    applyVol();
}
void syncSave(){ loadSettings(); applyVol(); bN=Save::num("best.normal"); bH=Save::num("best.hardcore"); best=HC?bH:bN; }
void authGo(const string& s){ scr=s; ms=0; focus=0; authErr=""; for(auto& f:fld)f.clear(); }
void entered(){ syncSave(); HC=false; seedIn=""; for(int& a:ascOn)a=0; dbg=false; scr="main"; ms=0; Toast("Welcome, "+Acc::user+"!"); }
void submitAuth(){
    authErr=scr=="register"?Acc::reg(fld[0],fld[1],fld[2]):Acc::login(fld[0],fld[1]);
    if(authErr.empty()){ for(auto& f:fld)f.clear(); entered(); }
}
void saveAndQuit(){ if(!prac&&!dbg)ckpt(); st=MENU; scr="main"; ms=0; }
void toMenu(){ if(st==PLAY)Save::erasePrefix("run."); st=MENU; scr="main"; ms=0; }
void go(bool hc){ prac=false; HC=hc; best=hc?bH:bN; begin(); }
void back(){ if(scr=="main"||scr=="auth")return; if(scr=="login"||scr=="register"){ authGo("auth"); return; } scr=(scr=="conf"||scr=="asc")?"mode":"main"; ms=0; editSeed=false; }
void buyArm(const Arm& a){
    if(amode=="hardcore"){ Toast("Armory is disabled in Hardcore"); return; }
    string k="arm."+amode+"."+a.id; int l=Save::num(k);
    if(a.mx==0||l>=a.mx)return;
    string c="cur."+amode+(a.cur=='c'?".coins":".diamonds"); int price=a.cost*(l+1);
    if(Save::num(c)>=price){ Save::add(c,-price); Save::set(k,l+1); Save::flush(); snd(700,.12f,Au::SINE,.05f,300); }
    else Toast(string("Not enough ")+(a.cur=='c'?"coins":"diamonds"));
}
struct Item{ char k; string t; float x,y,w,h; std::function<void()> f; int* val=nullptr; int i=0; };
vector<Item> items(){
    vector<Item> it;
    auto B=[&](const string& t,float y,std::function<void()> f,float x=W/2-130,float w=260,float h=40){ it.push_back({'b',t,x,y,w,h,f}); };
    auto goTo=[](string s){ return [s]{ scr=s; ms=0; }; };
    if(st==PAUSE){
        B("RESUME",210,[]{ st=PLAY; },W/2-170,340);
        B(prac||dbg?"QUIT TO MENU":"SAVE & QUIT TO MENU",265,saveAndQuit,W/2-170,340);
        B("GIVE UP (DELETES THIS RUN)",320,[]{ st=PLAY; toMenu(); },W/2-170,340);
        return it;
    }
    if(scr=="auth"){
        B("LOG IN",250,[]{ authGo("login"); },W/2-150,300,46);
        B("REGISTER",310,[]{ authGo("register"); },W/2-150,300,46);
        B("QUIT GAME",370,[]{ quitApp=true; },W/2-150,300,46);
        return it;
    }
    if(scr=="login"||scr=="register"){
        bool r=scr=="register"; int n=r?3:2;
        const char* lab[]={"USERNAME","PASSWORD","REPEAT PASSWORD"};
        for(int i=0;i<n;i++)it.push_back({'f',lab[i],W/2-180,150+i*76.f,360,42,nullptr,nullptr,i});
        B(r?"CREATE ACCOUNT":"LOG IN",150+n*76.f+22,submitAuth,W/2-180,360,42);
        B("BACK",150+n*76.f+78,back,W/2-180,360,38);
        return it;
    }
    if(st==OVER||st==WIN){
        B("RETRY (SAME SEED)",430,[]{ nextSeed=seedStr; begin(); },100,240);
        B("NEW RUN",430,[]{ seedIn=""; begin(); },360,200);
        B("MAIN MENU",430,toMenu,580,240);
        B("VIEW BESTIARY",478,[]{ toMenu(); scr="best"; ms=0; },300,360);
        return it;
    }
    if(scr=="main"){
        vector<std::pair<string,std::function<void()>>> L;
        if(resumable())L.push_back({string("CONTINUE: ")+BIOMES[std::min(9,((int)Save::num("run.wave")-1)/5)]+" W"+to_string((int)Save::num("run.wave")),resume});
        const char* names[][2]={{"START","mode"},{"THE ARMORY","arm"},{"BESTIARY","best"},{"PRACTICE","prac"},{"SETTINGS","set"},{"CREDITS","cred"},{"HOW TO PLAY","how"}};
        for(auto& a:names)L.push_back({a[0],goTo(a[1])});
        L.push_back({"LOG OUT  ("+Acc::user+")",[]{ Acc::logout(); syncSave(); authGo("auth"); }});
        L.push_back({"QUIT GAME",[]{ quitApp=true; }});
        for(size_t i=0;i<L.size();i++)B(L[i].first,188+i*34.5f,L[i].second,W/2-170,340,29);
    } else if(scr=="mode"){
        it.push_back({'c',"",120,110,330,210,[]{ go(false); },nullptr,0});
        it.push_back({'c',"",510,110,330,210,[]{ scr="conf";ms=1; },nullptr,1});
        it.push_back({'e',"",240,345,480,34,nullptr});
        B("DAILY SEED",410,[]{ seedIn="D"+today("%Y%m%d"); go(false); },160,300);
        B("BACK",410,back,500,300);
        if(Save::num("unlock.ascension")){ int n=0; for(int v:ascOn)n+=v; char b[64]; snprintf(b,64,"ASCENSION  (score x%.1f)",1+.2*n); B(b,460,goTo("asc"),330,300); }
    } else if(scr=="conf"){
        B("YES - ONE HIT KILLS",240,[]{ go(true); },W/2-170,340);
        B("NO, GO BACK",300,[]{ scr="mode";ms=1; },W/2-170,340);
    } else if(scr=="set"){
        struct R{ int* v; const char* t; char k; };
        R rows[]={{&SET.mv,"MASTER VOLUME",'s'},{&SET.sv,"SFX VOLUME",'s'},{&SET.mu,"MUSIC VOLUME",'s'},{&SET.sh,"SCREEN SHAKE",'s'},{&SET.hs,"HITSTOP",'t'},{&SET.fl,"DAMAGE FLASH",'s'},{&SET.rm,"REDUCED MOTION",'t'},{&SET.bs,"BULLET SHAPES",'t'},{&SET.fps,"SHOW FPS",'t'},{&SET.gx,"GRAPHICS (ON=HIGH OFF=LOW)",'t'},{&SET.bm,"BLOOM",'t'},{&SET.hcb,"HIGH-CONTRAST BULLETS",'t'},{&SET.gr,"FILM GRAIN",'t'}};
        for(int i=0;i<13;i++)it.push_back({rows[i].k,rows[i].t,180,50+i*28.f,600,26,nullptr,rows[i].v});
        it.push_back({'e',"",180,50+13*28,600,28,nullptr});
        B("RESET DEFAULTS",50+14*28,[]{ SET=Settings(); sv(); },130,220);
        B("SAVE DATA",50+14*28,goTo("save"),380,200);
        B("BACK",50+14*28,back,630,200);
    } else if(scr=="arm"){
        for(size_t i=0;i<ARM.size();i++){ const Arm& a=ARM[i];
            int l=Save::num("arm."+amode+"."+a.id);
            string tag=amode=="hardcore"?"DISABLED IN HARDCORE":a.mx==0?"NOT AVAILABLE YET":l>=a.mx?"MAXED":to_string(a.cost*(l+1))+(a.cur=='c'?" coins":" diamonds");
            B(a.name+"  "+a.desc+"  ["+to_string(l)+"/"+to_string(a.mx)+"]  "+tag,92+i*34.f,[&a]{ buyArm(a); },W/2-440,880,30);
        }
        B(string("MODE: ")+(amode=="normal"?"NORMAL":"HARDCORE"),440,[]{ amode=amode=="normal"?"hardcore":"normal"; },160,300);
        B("BACK",440,back,500,300);
    } else if(scr=="asc"){
        const char* t[]={"Enemies +20% speed","No boss heal drops","Arena floor 50%","One ability slot locked","Enemy projectiles +25% speed"};
        for(int i=0;i<5;i++)B(string(t[i])+":  "+(ascOn[i]?"ON":"OFF"),110+i*44.f,[i]{ ascOn[i]^=1; },W/2-250,500,38);
        B("BACK",350,back);
    } else if(scr=="prac"){
        int i=0;
        for(auto& [w,k]:LAD) if(Save::data.count("bes.normal.bosses."+k+".first")){
            string key=k; B(NAME[k],90+i*34.f,[key]{ prac=true;HC=false;pracBoss=key;begin(); },W/2-180,360,30); i++; }
        B(string("INVINCIBLE: ")+(pracInv?"ON":"OFF"),440,[]{ pracInv=!pracInv; },160,300);
        B("BACK",440,back,500,300);
    } else if(scr=="best"){
        for(int i=0;i<(int)ENT.size();i++)it.push_back({'x',"",108+(i%12)*62.f,60+(i/12)*62.f,56,56,nullptr,nullptr,i});
        B(string("MODE: ")+(bmode=="normal"?"NORMAL":"HARDCORE"),440,[]{ bmode=bmode=="normal"?"hardcore":"normal"; },160,300);
        B("BACK",440,back,500,300);
    } else if(scr=="save"){
        B("EXPORT SAVE",160,[]{ SetClipboardText(Save::dump().c_str()); Toast("Save copied to clipboard"); });
        B("IMPORT SAVE",216,[]{ ask("Copy your save text first, then type YES to replace ALL save data",[](string v){
            if(v!="YES")return;
            const char* c=GetClipboardText();
            if(c&&Save::parse(c)){ Save::flush(); syncSave(); Toast("Import OK"); } else Toast("Import failed: invalid save"); }); });
        B("RESET ALL SAVE DATA",272,[]{ ask("Type RESET to wipe ALL save data",[](string v){
            if(v!="RESET")return;
            Save::data.clear(); Save::flush(); syncSave(); Toast("Save data wiped"); }); });
        B("BACK",440,goTo("set"));
    } else B("BACK",450,back);
    return it;
}
void adj(Item& o,int d){
    if(o.k=='s'){ *o.val=std::max(0,std::min(100,*o.val+d*10)); sv(); snd(500,.05f); }
    else if(o.k=='t'){ *o.val=*o.val?0:1; sv(); snd(500,.05f); }
}
void use(Item o,bool m){
    if(o.k=='b'||o.k=='c')o.f();
    else if(o.k=='s'&&m){ *o.val=std::max(0,std::min(100,iround((mouse.x-480)/300*20)*5)); sv(); snd(500,.05f); }
    else if(o.k=='e')editSeed=true;
    else if(o.k=='f')focus=o.i;
    else if(o.k!='x')adj(o,1);
}
void nav(int c){
    auto it=items(); int n=it.size(); if(ms>=n)ms=0; Item o=it[ms];
    if(c==KEY_ESCAPE){ if(st==MENU)back(); else toMenu(); return; }
    bool L=c==KEY_LEFT||c==KEY_A,Rt=c==KEY_RIGHT||c==KEY_D,U=c==KEY_UP||c==KEY_W,Dn=c==KEY_DOWN||c==KEY_S;
    if(st==MENU&&scr=="set"&&(L||Rt)){ adj(o,L?-1:1); return; }
    if(st==MENU&&scr=="mode"&&ms<2&&(L||Rt)){ ms=1-ms; return; }
    if(U||L)ms=(ms+n-1)%n; else if(Dn||Rt)ms=(ms+1)%n; else if(c==KEY_ENTER||c==KEY_SPACE)use(o,false);
}
bool hitItem(Item& o){ return mouse.x>=o.x&&mouse.x<=o.x+o.w&&mouse.y>=o.y&&mouse.y<=o.y+o.h; }
void hov(){ auto it=items(); for(size_t i=0;i<it.size();i++) if(hitItem(it[i])){ ms=i; return; } }
void menuClick(){
    if((st==OVER||st==WIN)&&mouse.y>350&&mouse.y<385){ SetClipboardText(seedStr.c_str()); copied=GetTime(); return; }
    auto it=items(); for(size_t i=0;i<it.size();i++) if(hitItem(it[i])){ ms=i; use(it[i],true); return; }
}
void portrait(const Ent& en,float cx,float cy){
    rlPushMatrix(); rlTranslatef(cx,cy,0); string cat=en.cat,id=en.id;
    if(cat=="enemies"){ rlScalef(2.2f,2.2f,1); Enemy e; e.ty=id;e.r=T[id].r; drawSk(e); }
    else if(cat=="bosses"){ rlScalef(.5f,.5f,1); Enemy e; e.n=id; drawBoss(e); }
    else if(cat=="projectiles"){ rlScalef(1.8f,1.8f,1); shapeProj(id); }
    else{
        Color c=C(id=="spk"?0xb3202a:id=="fr"?0x7fd0ff:id=="pen"?0xe8e4d4:id=="ice"?0xcfeaff:id=="mire"?0x7fe06a:0xc8a050,.7f);
        if(id=="spk"||id=="st")fillRect(-18,-18,36,36,c); else fillCircle(0,0,18,c);
        if(id=="pen"){ c.a=255; line(-20,-20,18,18,4,c); }
    }
    rlPopMatrix();
}
void drawItems(vector<Item>& it){
    for(int i=0;i<(int)it.size();i++){
        Item& o=it[i]; bool on=i==ms;
        if(o.k=='b'){
            fillRect(o.x,o.y,o.w,o.h,C(on?0x2a1c10:0x12151d)); strokeRect(o.x,o.y,o.w,o.h,2,C(on?0xff8a2a:0x2c3344));
            float sz=fminf(16,(o.w-12)/(o.t.size()*.6f));
            tx(o.t,o.x+o.w/2,o.y+o.h/2+sz*.35f,sz,C(on?0xff8a2a:0xe8e4d4));
        } else if(o.k=='f'){
            bool fo=o.i==focus;
            fillRect(o.x,o.y,o.w,o.h,C(0x0d0f16,.92f)); strokeRect(o.x,o.y,o.w,o.h,2,C(fo?0xff8a2a:0x2c3344));
            tx(o.t,o.x,o.y-8,12,C(fo?0xff8a2a:0x5b7fa6),-1);
            string v=o.i?string(fld[o.i].size(),'*'):fld[o.i];
            tx(v+(fo&&((int)(GetTime()*2.5))%2?"_":""),o.x+12,o.y+28,18,C(0xe8e4d4),-1);
        } else if(o.k=='x'){
            auto& en=ENT[o.i];
            fillRect(o.x,o.y,56,56,C(0x12151d)); strokeRect(o.x,o.y,56,56,on?3:1,C(on?0xff8a2a:0x2c3344));
            if(knownEnt(en)){ BeginScissorMode(o.x*SS,o.y*SS,56*SS,56*SS); portrait(en,o.x+28,o.y+32); EndScissorMode(); }
            else tx("?",o.x+28,o.y+38,26,C(0x444455));
        } else if(o.k=='c'){
            bool hc=o.i; Color c=C(hc?0xb3202a:0x5b7fa6); float cx=o.x+o.w/2;
            fillRect(o.x,o.y,o.w,o.h,C(hc?0x1a0a0c:0x12151d)); strokeRect(o.x,o.y,o.w,o.h,on?5:2,on?C(0xff8a2a):c);
            tx(hc?"HARDCORE":"NORMAL",cx,o.y+38,26,c);
            if(hc){ fillCircle(cx,o.y+88,22,C(0xe8e4d4)); fillRect(cx-12,o.y+98,24,16,C(0xe8e4d4)); fillRect(cx-13,o.y+82,9,9,c); fillRect(cx+4,o.y+82,9,9,c); }
            else fillRect(cx-16,o.y+66,32,40,c);
            tx(hc?"ONE HIT KILLS. NO HEALING.":"THE TUNED GAME",cx,o.y+138,14);
            tx(hc?"ENEMIES +10% SPEED":"100 HP, FULL ABILITIES",cx,o.y+160,12,C(0xaaaabb));
            tx("BEST WAVE: "+to_string(hc?bH:bN),cx,o.y+190,16,C(0xffc84a));
        } else{
            fillRect(o.x,o.y,o.w,o.h,C(on?0x1c2230:0x12151d));
            if(on)strokeRect(o.x,o.y,o.w,o.h,2,C(0xff8a2a));
            if(o.k=='e')tx("SEED (blank = random): "+(seedIn.empty()?string("RANDOM"):seedIn)+(editSeed&&on&&((int)(GetTime()*2.5))%2?"_":""),o.x+10,o.y+o.h/2+5,14,C(editSeed&&on?0xffc84a:0xe8e4d4),-1);
            else{
                tx(o.t,o.x+10,o.y+19,14,C(0xe8e4d4),-1);
                if(o.k=='s'){ fillRect(480,o.y+9,250,10,C(0x222222)); fillRect(480,o.y+9,2.5f**o.val,10,C(0xff8a2a)); tx(to_string(*o.val),o.x+o.w-10,o.y+19,14,C(0xe8e4d4),1); }
                else tx(*o.val?"ON":"OFF",o.x+o.w-10,o.y+19,14,C(*o.val?0x7fd07f:0x888888),1);
            }
        }
    }
}
void drawMenu(){
    auto it=items();
    drawFloor(0); fillRect(0,0,W,H,C(0,.45f)); DrawTexture(texVig,0,0,WHITE);
    float tm=GetTime(); rt=tm;
    for(int i=0;i<14;i++){ float t=tm/2.5f+i*7.3f; fillRect(fmodf(i*137+sinf(t)*30+W,W),H-fmodf(t*40+i*53,H),3,3,C(0xa050ff,.45f)); }
    const float cx=W/2;
    if(scr=="auth"){
        tx("KNIGHTFALL",cx,110,64); tx("ROLL. COLLAPSE. LEARN.",cx,140,15,C(0x5b7fa6));
        tx("Log in or create an account to save your progress",cx,215,14,C(0xaaaabb));
    } else if(scr=="login"||scr=="register"){
        tx(scr=="login"?"LOG IN":"CREATE ACCOUNT",cx,90,36);
        tx("TAB = next field     ENTER = confirm     ESC = back",cx,516,11,C(0x666677));
        if(!authErr.empty())tx(authErr,cx,495,14,C(0xff5a4a));
    } else if(scr=="main"){
        tx("KNIGHTFALL",cx,60,52); tx("ROLL. COLLAPSE. LEARN.",cx,84,14,C(0x5b7fa6));
        p.roll=0;p.hurt=0;p.fl=0;p.face=0;
        rlPushMatrix(); rlScalef(2,2,1); p.x=W/4;p.y=63;p.lx=p.x;p.ly=p.y; drawKnight(); rlPopMatrix();
        tx("BEST WAVE   NORMAL "+to_string(bN)+"   HARDCORE "+to_string(bH)+(dbg?"     [DEBUG ON]":""),cx,178,13,C(dbg?0xff4040:0xffc84a));
    } else if(scr=="mode"){ tx("SELECT MODE",cx,70,36); tx("Seeded and daily runs do NOT bank coins or diamonds",cx,397,12,C(0xaaaabb)); }
    else if(scr=="conf"){ tx("HARDCORE",cx,130,40,C(0xb3202a)); tx("ARE YOU SURE?",cx,180,26,C(0xff4040)); }
    else if(scr=="asc"){ tx("ASCENSION",cx,50,30); tx("Each active modifier adds +20% to your score. Not used in Daily or Practice.",cx,80,13,C(0xaaaabb)); }
    else if(scr=="prac"){
        tx("PRACTICE",cx,44,30);
        bool any=false; for(auto& [k,v]:Save::data) if(k.rfind("bes.normal.bosses.",0)==0)any=true;
        tx(any?"Bosses you have met. No score, coins, records or deaths.":"No bosses met yet - defeat or meet one in a real run first.",cx,70,13,C(0xaaaabb));
    } else if(scr=="arm"){
        tx("THE ARMORY",cx,40,28);
        tx((amode=="normal"?"NORMAL:  ":"HARDCORE:  ")+to_string((int)Save::num("cur."+amode+".coins"))+" coins   "+to_string((int)Save::num("cur."+amode+".diamonds"))+" diamonds",cx,66,14,C(0xffd84a));
    } else if(scr=="best"){
        int sn=0; for(auto& e:ENT) if(seenEnt(e))sn++;
        tx(string("BESTIARY - ")+(bmode=="normal"?"NORMAL":"HARDCORE")+"   "+to_string(iround(sn*100.f/ENT.size()))+"% COMPLETE",cx,40,20);
        if(ms<(int)ENT.size()){
            auto& en=ENT[ms]; bool ok=knownEnt(en);
            tx(ok?en.name:"???",cx,318,20,C(0xffc84a));
            if(ok){
                string t=en.tier; for(auto& c:t)c=toupper(c);
                tx(t+" - "+en.flavor,cx,342,13,C(0xaaaabb)); wrap(en.tip,cx,368,70);
                string k=string("bes.")+bmode+"."+en.cat+"."+en.id;
                tx(seenEnt(en)?"FIRST: WAVE "+to_string((int)Save::num(k+".first"))+"    KILLS "+to_string((int)Save::num(k+".kills"))+"    DEATHS "+to_string((int)Save::num(k+".deaths")):"NOT YET ENCOUNTERED",cx,414,13,C(0x7fd07f));
            } else tx("Not yet encountered.",cx,345,13,C(0x666677));
        }
    } else if(scr=="save"){ tx("SAVE DATA",cx,70,32); tx(Save::path(),cx,115,11,C(0xaaaabb)); }
    else if(scr=="set")tx("SETTINGS",cx,38,30);
    else if(scr=="cred"){
        tx("KNIGHTFALL  v3.0",cx,100,40);
        const char* L[]={"Design & Code: [YOUR NAME HERE]","Native app written in C++17 with raylib.","All visuals are drawn in code. No image assets.","All sound and music are synthesized in real time.","Special thanks: the bullet hell genre."};
        for(int i=0;i<5;i++)tx(L[i],cx,180+i*34,16,C(i?0xe8e4d4:0xffc84a));
    } else if(scr=="how"){
        tx("HOW TO PLAY",cx,70,34);
        const char* L[]={"WASD / ARROWS  move        SPACE  dodge roll (i-frames)","Sword swings automatically. Swinging slows you to 45%.","J / K / CLICK in the last 60% of a roll (or 0.12s after): RISING SLASH.","Roll during a swing: cancels recovery (+0.2s cooldown if mid-swing).","Repeat hits on one enemy deal 60%. Reposition.","Sweep up shadow orbs (they fade) to fill the bar: new ability.","Bosses every 5 waves drop a golden token: free ability.","The arena closes in from wave 3. Wave 50 ends the game.","Sword arc destroys projectiles (PARRY). M mutes. ESC pauses.","F11 toggles fullscreen."};
        for(int i=0;i<10;i++)tx(L[i],cx,122+i*31,14);
    }
    drawItems(it);
}
void drawRecap(){
    float a=fminf(1,(GetTime()-rcT)/.9); bool w=st==WIN;
    fillRect(0,0,W,H,C(w?0x001400:0x140000,.85f*a)); GA=a;
    tx(w?"VICTORY":"YOU FELL",W/2,62,52,C(w?0xffc84a:0xb3202a));
    if(!w)tx("KILLED BY: "+p.kl,W/2,100,22,C(0xff9a7a));
    std::pair<const char*,string> q[]={{"WAVE",to_string(wave)},{"TIME",clockStr()},{"KILLS",to_string(kills)},{"ORBS",to_string(S.orbs)},{"HITS TAKEN",to_string(S.hits)},{"RISING SLASH",to_string(S.rs)}};
    for(int i=0;i<6;i++){ float x=W/2-435+i*145; tx(q[i].second,x+72,165,34); tx(q[i].first,x+72,186,11,C(0x5b7fa6)); }
    tx("RISING SLASH DAMAGE "+to_string(iround(S.rsd))+"     MODE "+(HC?"HARDCORE":"NORMAL"),W/2,215,13,C(0xaaaabb));
    tx("HP AT DEATH "+to_string(p.hp)+"/"+to_string(p.max)+"     HEALED: waves "+to_string(S.hw)+" / souls "+to_string(S.hs)+" / orbs "+to_string(S.ho),W/2,232,12,C(0x7fd07f));
    tx("YOUR BUILD",W/2,248,12,C(0x5b7fa6));
    int n=std::min((int)order_.size(),24);
    for(int i=0;i<n;i++){ float x=W/2-n*13+i*26; fillRect(x,258,22,22,C(RC[order_[i].rar])); tx(order_[i].name.substr(0,1),x+11,274,13,C(0x0a0b0f)); }
    if(!n)tx("none",W/2,274,13,C(0x666677));
    if(newBest)tx("NEW BEST WAVE!",W/2,320,22,C(0xffc84a));
    tx("SCORE "+to_string(score)+(newSc?"  NEW BEST!":"")+"   (best "+to_string((int)Save::num("score."+MD()))+")",W/2,342,16,C(0xffd84a));
    tx("SEED "+seedStr+(GetTime()-copied<1.5?"  COPIED":"  (click to copy)"),W/2,372,16);
    auto it=items(); drawItems(it); GA=1;
}
void drawToast(){
    if(askS.on){
        fillRect(0,0,W,H,C(0,.8f)); fillRect(W/2-340,H/2-60,680,120,C(0x12151d)); strokeRect(W/2-340,H/2-60,680,120,2,C(0xff8a2a));
        tx(askS.t,W/2,H/2-28,fminf(12,660/(askS.t.size()*.6f)),C(0xffc84a));
        string sh=askS.mask?string(askS.v.size(),'*'):askS.v; if(sh.size()>40)sh=sh.substr(sh.size()-40);
        tx(sh+(((int)(GetTime()*2.5))%2?"_":" "),W/2,H/2+8,18);
        tx("ENTER = OK    ESC = cancel",W/2,H/2+44,11,C(0x666677));
    }
    if(toastT>0){ GA=fminf(1,toastT); fillRect(W/2-300,H-46,600,30,C(0,.85f)); tx(toastS,W/2,H-26,13,C(0xffc84a)); GA=1; }
}
