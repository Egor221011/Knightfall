// KNIGHTFALL - native C++ / raylib version
#include "gfx.hpp"
#include "save.hpp"
#include "audio.hpp"
#include "game.hpp"
#include "draw.hpp"
#include "menu.hpp"
#include "music.hpp"

void toggleDbg(){ dbg=!dbg; Toast(string("DEBUG ")+(dbg?"ON - runs will not save or bank":"OFF")); }
void cmd(const string& s){
    std::istringstream in(s); string c,a; in>>c>>a;
    if(c.empty())return;
    if(c=="god")dg.god=!dg.god;
    else if(c=="noclip")dg.nc=!dg.nc;
    else if(c=="kill_all"){ auto copy=E; for(auto& e:copy)hitE(e,1e9f,0,0,0,0); }
    else if(c=="spawn_boss"){ int w=bossWave(a); if(w)jumpWave(w); }
    else if(c=="set_wave"&&atoi(a.c_str())>=1)jumpWave(atoi(a.c_str()));
    else if(c=="give_coins")Save::add("cur."+MD()+".coins",atoi(a.c_str()));
    else if(c=="give_diamonds")Save::add("cur."+MD()+".diamonds",atoi(a.c_str()));
    else if(c=="save_clear")Save::erasePrefix("run.");
    else Toast("unknown command");
}
void dbgKey(int c){
    if(c==KEY_F1)ask("Boss: KING GOLEM WITCH MUMMY SMITH MINO LEVI ALERD HAND NECRO",[](string v){ int w=bossWave(v); if(w)jumpWave(w); });
    else if(c==KEY_F2)ask("Jump to wave (1-50)",[](string v){ int n=atoi(v.c_str()); if(n>=1&&n<=50)jumpWave(n); });
    else if(c==KEY_F3)ask("Ability id (heavy range quick blink frost chain storm shatter ...)",[](string v){
        for(int i=0;i<NAB;i++) if(ALL[i].id==v){ p.ab[v]++; if(ALL[i].fn)ALL[i].fn(p); order_.push_back(ALL[i]); return; }
        Toast("unknown ability"); });
    else ask("Command (god noclip kill_all spawn_boss set_wave give_coins ...)",cmd);
}
string gBuf; double gT=0;
void godCheck(char ch){
    if(st!=MENU||scr!="main")return;
    double n=GetTime(); if(gBuf.empty()||n-gT>3){ gBuf="";gT=n; }
    gBuf+=(char)toupper(ch);
    if(gBuf.size()>=7&&gBuf.compare(gBuf.size()-7,7,"GODMODE")==0){
        gBuf="";
        if(Save::num("unlock.debug"))toggleDbg();
        else ask("DEBUG PASSWORD",[](string v){
            if(v!="grime_dev_2025"){ Toast("Wrong password"); return; }
            Save::set("unlock.debug",1); toggleDbg(); },true);
    }
}
int cardAt(){
    for(int i=0;i<(int)offers.size();i++){ float x=cardX(i); if(mouse.x>x&&mouse.x<x+220&&mouse.y>150&&mouse.y<400)return i; }
    return -1;
}
void input(){
    float sc=fminf(GetScreenWidth()/(float)W,GetScreenHeight()/(float)H);
    Vector2 m=GetMousePosition();
    mouse={(m.x-(GetScreenWidth()-W*sc)/2)/sc,(m.y-(GetScreenHeight()-H*sc)/2)/sc};
    for(int ch;(ch=GetCharPressed())>0;){
        if(ch<32||ch>126)continue;
        if(!askS.on&&st==MENU&&(scr=="login"||scr=="register")){
            string& f=fld[focus];
            if(focus==0?(isalnum(ch)||ch=='_')&&f.size()<16:f.size()<32)f+=(char)ch;
            continue;
        }
        if(askS.on){ if(askS.v.size()<200)askS.v+=(char)ch; }
        else if(editSeed){ if((isalnum(ch)||ch=='-')&&seedIn.size()<10)seedIn+=(char)toupper(ch); }
        else godCheck(ch);
    }
    for(int k;(k=GetKeyPressed())>0;){
        if(k==KEY_F11){ ToggleBorderlessWindowed(); continue; }
        if(k==KEY_KP_ENTER)k=KEY_ENTER;
        if(askS.on){
            if(k==KEY_ENTER){ Ask a=askS; askS.on=false; a.cb(a.v); }
            else if(k==KEY_ESCAPE)askS.on=false;
            else if(k==KEY_BACKSPACE&&!askS.v.empty())askS.v.pop_back();
            continue;
        }
        if(editSeed){
            if(k==KEY_ENTER||k==KEY_ESCAPE)editSeed=false;
            else if(k==KEY_BACKSPACE&&!seedIn.empty())seedIn.pop_back();
            continue;
        }
        if(st==MENU&&(scr=="login"||scr=="register")){
            int n=scr=="register"?3:2;
            if(k==KEY_ESCAPE)back();
            else if(k==KEY_BACKSPACE){ if(!fld[focus].empty())fld[focus].pop_back(); }
            else if(k==KEY_TAB||k==KEY_DOWN)focus=(focus+1)%n;
            else if(k==KEY_UP)focus=(focus+n-1)%n;
            else if(k==KEY_ENTER){ if(focus<n-1)focus++; else submitAuth(); }
            continue;
        }
        if(st==PAUSE){ if(k==KEY_ESCAPE)st=PLAY; else nav(k); continue; }
        if(dbg&&st==PLAY&&k>=KEY_F1&&k<=KEY_F4){ dbgKey(k); continue; }
        if(st==MENU||st==OVER||st==WIN){ nav(k); continue; }
        if(k==KEY_M){ mute=!mute; applyVol(); }
        if(st==PICK){
            int n=offers.size();
            if(k==KEY_ENTER)choose(sel);
            else if(k==KEY_R)doReroll();
            else if(k>=KEY_ONE&&k<=KEY_FOUR)choose(k-KEY_ONE);
            else if((k==KEY_LEFT||k==KEY_A)&&n)sel=(sel+n-1)%n;
            else if((k==KEY_RIGHT||k==KEY_D)&&n)sel=(sel+1)%n;
            continue;
        }
        if(k==KEY_ESCAPE){ st=PAUSE; ms=0; continue; }
        if(k==KEY_SPACE){ if(p.rc<=0&&p.roll<=0&&p.nr<=0&&!clr)startRoll(); else p.buf=.1f; }
        if(k==KEY_J||k==KEY_K)pressAtk();
    }
    Vector2 md=GetMouseDelta();
    if(md.x||md.y){
        if(st==PICK){ int i=cardAt(); if(i>=0)sel=i; }
        else if(st!=PLAY&&!askS.on)hov();
    }
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)&&!askS.on){
        if(st==PICK){ int i=cardAt(); if(i>=0)choose(i); }
        else if(st==PLAY)pressAtk();
        else menuClick();
    }
}
void frame(float rdt,int fps){
    fade=fmaxf(0,fade-rdt);rpul=fmaxf(0,rpul-rdt);caT=fmaxf(0,caT-rdt);gfl=fmaxf(0,gfl-rdt);vfl=fmaxf(0,vfl-rdt);toastT=fmaxf(0,toastT-rdt);
    if(st==PLAY&&!askS.on){ if(hs_>0&&SET.hs)hs_-=rdt; else{ hs_=0; update(rdt); } }
    musTick();
    chn=false; for(auto& e:E) if(e->chan>0)chn=true;
    blooms.clear();
    BeginDrawing();
    if(st!=MENU){
        BeginTextureMode(rtWorld);
        rlDisableBackfaceCulling();
        ClearBackground(C(0x050507));
        rlPushMatrix(); rlScalef(SS,SS,1);
        if(shake>0){ float m=SET.sh/100.f*(SET.rm?.25f:1); rlTranslatef(cr(-shake,shake)*.5f*m,cr(-shake,shake)*.5f*m,0); }
        drawWorld();
        rlPopMatrix();
        EndTextureMode();
        BeginTextureMode(rtBloom);
        ClearBackground(BLACK);
        BeginBlendMode(BLEND_ADDITIVE);
        for(auto& b:blooms){
            Color c=b.c; c.a=(unsigned char)(b.a*110);
            DrawCircleGradient(b.x/4,b.y/4,b.r*.55f+1,c,al(b.c,0));
        }
        EndBlendMode();
        EndTextureMode();
        drawLightmap();
    }
    BeginTextureMode(rtFrame);
    rlDisableBackfaceCulling();
    ClearBackground(BLACK);
    rlPushMatrix(); rlScalef(SS,SS,1);
    if(st==MENU)drawMenu();
    else{
        drawPost();
        drawHUD(fps);
        if(ban.on){ GA=clampf(fminf(ban.t*2,(ban.m-ban.t)*4+.3f),0,1);
            float sz=introT>0?44:30; sz=fminf(sz,920/(ban.s.size()*.6f));
            txo(ban.s,W/2,introT>0?H/2:170,sz,ban.c); GA=1; }
        if(introT>0){ GA=clampf(fminf((2.4f-introT)*3,introT),0,1); tx(introN,W/2,H/2,fminf(42,920/(introN.size()*.6f)),C(0xff4a3a)); GA=1; }
        if(st==PICK)drawPick();
        if(st==OVER||st==WIN)drawRecap();
        if(st==PAUSE){
            fillRect(0,0,W,H,C(0,.72f)); tx("PAUSED",W/2,170,48);
            tx("Your progress is saved automatically at the start of every wave.",W/2,400,13,C(0x5b7fa6));
            auto it=items(); drawItems(it);
        }
    }
    drawToast();
    rlDrawRenderBatchActive(); rlPopMatrix();
    EndTextureMode();
    ClearBackground(BLACK);
    float sc=fminf(GetScreenWidth()/(float)W,GetScreenHeight()/(float)H);
    BeginShaderMode(shPost);
    float z=0; SetShaderValue(shPost,locCA,&z,SHADER_UNIFORM_FLOAT);
    DrawTexturePro(rtFrame.texture,{0,0,(float)W*SS,-(float)H*SS},{(GetScreenWidth()-W*sc)/2,(GetScreenHeight()-H*sc)/2,W*sc,H*sc},{0,0},0,WHITE);
    EndShaderMode();
    EndDrawing();
}
int main(){
    SetTraceLogLevel(LOG_WARNING);
    SetConfigFlags(FLAG_WINDOW_RESIZABLE|FLAG_VSYNC_HINT|FLAG_MSAA_4X_HINT);
    InitWindow(1280,720,"KNIGHTFALL");
    SetExitKey(KEY_NULL);
    SetTargetFPS(144);
    SetRandomSeed((unsigned)time(nullptr));
    Au::init();
    bool ok=Save::load();
    if(!ok)Toast("Save file could not be read - starting fresh.");
    syncSave();
    initGfx();
    Acc::load();
    reset(); st=MENU;
    if(!Acc::lastUser.empty()&&Acc::db.count(Acc::lower(Acc::lastUser))){ Acc::open(Acc::lastUser); entered(); }
    else authGo("auth");
    while(!WindowShouldClose()&&!quitApp){
        input();
        frame(fminf(.05f,GetFrameTime()),GetFPS());
        if(Save::dirtyAt>=0&&GetTime()>Save::dirtyAt)Save::flush();
    }
    if((st==PLAY||st==PICK||st==PAUSE)&&!prac&&!dbg)ckpt();
    if(!Acc::user.empty())Save::flush();
    if(Au::ready)CloseAudioDevice();
    CloseWindow();
    return 0;
}
