// KNIGHTFALL - rendering
#pragma once
struct Bl{ float x,y,r; Color c; float a; };
vector<Bl> blooms;
RenderTexture2D rtWorld,rtFrame,rtBloom,rtLight;
constexpr int SS=2; // supersampling: everything is rendered at 1920x1080
Texture2D texPoint,texFloors[10]; bool floorReady[10]={};
Texture2D floorFor(int b){
    if(floorReady[b])return texFloors[b];
    static const unsigned base[10]={0x2b2e3a,0x2a3f52,0x26331f,0x4a3d24,0x3d201d,0x2c3d22,0x1d3a48,0x3d3530,0x281d3d,0x1d3027};
    Color bc=C(base[b]); Rng r=mul(b*7919+3);
    auto sh=[&](float k){ return Color{(unsigned char)clampf(bc.r*k,0,255),(unsigned char)clampf(bc.g*k,0,255),(unsigned char)clampf(bc.b*k,0,255),255}; };
    int w=W*SS,h=H*SS,T_=48*SS;
    Image im=GenImageColor(w,h,sh(.45f));
    for(int y=0;y<h;y+=T_)for(int x=0;x<w;x+=T_){
        float k=.78f+r()*.38f;
        ImageDrawRectangle(&im,x+3,y+3,T_-6,T_-6,sh(k));
        ImageDrawRectangle(&im,x+3,y+3,T_-6,3,sh(k*1.35f)); ImageDrawRectangle(&im,x+3,y+3,3,T_-6,sh(k*1.22f));
        ImageDrawRectangle(&im,x+3,y+T_-6,T_-6,3,sh(k*.62f)); ImageDrawRectangle(&im,x+T_-6,y+3,3,T_-6,sh(k*.7f));
        for(int i=0;i<38;i++){ int s=2+(int)(r()*4); ImageDrawRectangle(&im,x+6+r()*(T_-16),y+6+r()*(T_-16),s,s,sh(k*(.72f+r()*.6f))); }
    }
    for(int i=0;i<70;i++){ float x=r()*w,y=r()*h;
        for(int j=0;j<6;j++){ float nx=x+r()*60-30,ny=y+r()*60-30;
            ImageDrawLine(&im,x,y,nx,ny,sh(.35f)); ImageDrawLine(&im,x+1,y,nx+1,ny,sh(.35f)); x=nx;y=ny; } }
    Color ac=BIO[b].w;
    for(int i=0;i<90;i++){ Color c=ac; c.a=40+r()*70; int s=2+(int)(r()*6); ImageDrawRectangle(&im,r()*w,r()*h,s,s,ColorAlphaBlend(sh(.9f),c,WHITE)); }
    texFloors[b]=LoadTextureFromImage(im); UnloadImage(im);
    GenTextureMipmaps(&texFloors[b]); SetTextureFilter(texFloors[b],TEXTURE_FILTER_TRILINEAR);
    floorReady[b]=true; return texFloors[b];
}
void drawFloor(int b){ Texture2D t=floorFor(b); DrawTexturePro(t,{0,0,(float)t.width,(float)t.height},{0,0,W,H},{0,0},0,WHITE); }
struct Torch{ float x,y; };
vector<Torch> torches(){
    vector<Torch> o; float w=BR-BL,h=BB-BT;
    for(float f:{.14f,.38f,.62f,.86f}){ o.push_back({BL+w*f,BT-6}); o.push_back({BL+w*f,BB+6}); }
    for(float f:{.33f,.67f}){ o.push_back({BL-6,BT+h*f}); o.push_back({BR+6,BT+h*f}); }
    return o;
}
void drawTorches(){
    Color c=BIO[bi].w; int i=0;
    for(auto t:torches()){
        float fk=sinf(rt*9+i*2.1f)*.5f+sinf(rt*15.3f+i)*.5f;
        fillRect(t.x-3,t.y,6,9,C(0x4a3424));
        fillCircle(t.x,t.y-2,7+fk*1.2f,al(c,.35f));
        poly({{t.x-5,t.y},{t.x+5,t.y},{t.x+fk*2.5f,t.y-16-fk*3}},c);
        fillCircle(t.x,t.y-2,4.5f,c);
        fillCircle(t.x,t.y-1,2.5f,C(0xfff3c0));
        for(int k=0;k<3;k++){ float ph=fmodf(rt*.9f+k*.33f+i*.17f,1); fillRect(t.x+sinf(ph*7+i)*5,t.y-10-ph*34,2,2,al(c,1-ph)); }
        i++;
    }
}
void drawWeather(){
    if(!SET.gx||SET.rm)return;
    float t=rt; Color c=BIO[bi].w;
    for(int i=0;i<80;i++){
        float a=fmodf(i*0.6180339f,1),b=fmodf(i*0.7548777f,1),s=.5f+fmodf(i*.5698403f,1);
        float x=a*W,y=b*H;
        switch(bi){
        case 1: x+=sinf(t*s+i)*25; y=fmodf(y+t*42*s,H); fillCircle(x,y,1.2f+s,C(0xeef8ff,.65f)); break;
        case 3: x=fmodf(x+t*190*s,W); y+=sinf(t*2+i)*9; line(x,y,x+14*s,y+1,1.5f,C(0xf0d28c,.4f)); break;
        case 4: x+=sinf(t*2*s+i)*16; y=H-fmodf(H-y+t*65*s,H); fillCircle(x,y,1.2f+s,C(i%3?0xff7828:0xffd060,.75f)); break;
        case 5: x=fmodf(x+t*55*s,W); y=fmodf(y+t*28*s+sinf(t*2+i)*12+H,H); rlPushMatrix(); rlTranslatef(x,y,0); rlRotatef(t*90*s+i*40,0,0,1); ellipseFill(0,0,5,2.4f,C(i%2?0x9aff6a:0xd8c050,.6f)); rlPopMatrix(); break;
        case 6: x+=sinf(t*1.5f+i)*10; y=H-fmodf(H-y+t*38*s,H); circleStroke(x,y,2+s*2.5f,1,C(0x96e6ff,.55f)); break;
        case 8: fillCircle(x+sinf(t*.3f+i)*18,y+cosf(t*.25f+i)*18,1+s,C(0xd0a8ff,.35f+.35f*sinf(t*2*s+i))); break;
        case 2: case 9: x+=sinf(t*.6f*s+i)*40; y+=cosf(t*.5f*s+i*2)*30; fillCircle(x,y,5*s,al(c,.08f)); fillCircle(x,y,1.6f,al(c,.5f+.4f*sinf(t*3*s+i))); break;
        default: x+=sinf(t*.4f*s+i)*30; y=fmodf(y+t*9*s,H); fillCircle(x,y,.8f+s,C(0xffe0b0,.28f));
        }
    }
}
void drawDecals(float dt){
    for(int i=(int)DC.size()-1;i>=0;i--){
        auto& d=DC[i]; if(st==PLAY)d.t-=dt; if(d.t<=0){ DC.erase(DC.begin()+i); continue; }
        float a=fminf(1,d.t/5);
        rlPushMatrix(); rlTranslatef(d.x,d.y,0); rlRotatef(d.a*RAD2DEG,0,0,1); rlScalef(d.s,d.s,1);
        ellipseFill(0,2,19,12,C(0x200608,.38f*a));
        line(-12,6,8,-4,2.6f,C(0xb9b4a2,.6f*a)); line(-7,-7,12,7,2.6f,C(0xa8a392,.55f*a));
        fillCircle(3,6,5,C(0xc9c4b2,.65f*a)); fillCircle(1,5,1.4f,C(0x111111,.7f*a)); fillCircle(5,5,1.4f,C(0x111111,.7f*a));
        rlPopMatrix();
    }
}
void drawLightmap(){
    if(!SET.gx)return;
    BeginTextureMode(rtLight);
    Color w=BIO[bi].w;
    float amb=(bi==8||wmod=="ECLIPSE")?.42f:.58f;
    auto ch=[&](int v){ return (unsigned char)(255*(amb+.12f*v/255)); };
    ClearBackground({ch(w.r),ch(w.g),ch(w.b),255});
    BeginBlendMode(BLEND_ADDITIVE);
    auto L=[](float x,float y,float r,Color c,float a){
        DrawTexturePro(texPoint,{0,0,256,256},{x/2-r/2,y/2-r/2,r,r},{0,0},0,al(c,a)); };
    L(p.x,p.y,300,C(0xffe2bc),.85f);
    int i=0;
    for(auto t:torches()){ L(t.x,t.y,215+sinf(rt*9+i*2.1f)*16,w,.75f); i++; }
    int n=0;
    for(auto& b:blooms){ if(++n>90)break; L(b.x,b.y,45+b.r*6,b.c,b.a*.55f); }
    for(auto& h:HZ) if(h->s=='c')L(h->x,h->y,h->r*2.6f,C(0xff5030),.6f);
    for(auto& e:E) if(e->boss)L(e->x,e->y,270,C(0xffd0b0),.7f);
    if(PT.on)L(PT.x,PT.y,280,BIO[PT.b].w,.9f);
    EndBlendMode();
    EndTextureMode();
}
Texture2D texVig,texGlow,texLight,texDark,texGrain,texFloor;
Shader shPost;
int locCA;
void bl(float x,float y,float r,Color c,float a){ if(SET.gx&&SET.bm)blooms.push_back({x,y,r,c,a}); }

Texture2D radial(int w,int h,float r0,float r1,Color c0,Color c1){
    Image im=GenImageColor(w,h,BLANK); Color* px=(Color*)im.data;
    for(int y=0;y<h;y++)for(int x=0;x<w;x++){
        float t=clampf((hypotf(x-w/2.f,y-h/2.f)-r0)/(r1-r0),0,1);
        px[y*w+x]={(unsigned char)(c0.r+(c1.r-c0.r)*t),(unsigned char)(c0.g+(c1.g-c0.g)*t),(unsigned char)(c0.b+(c1.b-c0.b)*t),(unsigned char)(c0.a+(c1.a-c0.a)*t)};
    }
    Texture2D t=LoadTextureFromImage(im); UnloadImage(im); SetTextureFilter(t,TEXTURE_FILTER_BILINEAR); return t;
}
void initGfx(){
    int cps[95]; for(int i=0;i<95;i++)cps[i]=32+i;
    gFont=LoadFontFromMemory(".ttf",FONT_DATA,sizeof(FONT_DATA),64,cps,95);
    GenTextureMipmaps(&gFont.texture); SetTextureFilter(gFont.texture,TEXTURE_FILTER_TRILINEAR);
    rtWorld=LoadRenderTexture(W*SS,H*SS); rtFrame=LoadRenderTexture(W*SS,H*SS);
    rtLight=LoadRenderTexture(W/2,H/2); SetTextureFilter(rtLight.texture,TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(rtWorld.texture,TEXTURE_FILTER_BILINEAR);
    texPoint=radial(256,256,0,128,C(0xffffff,1),C(0xffffff,0)); rtBloom=LoadRenderTexture(W/4,H/4);
    SetTextureFilter(rtBloom.texture,TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(rtFrame.texture,TEXTURE_FILTER_BILINEAR);
    Image im=GenImageColor(W,H,C(0x0a0b0f));
    for(int y=0;y<H;y+=48)for(int x=0;x<W;x+=48) ImageDrawRectangle(&im,x+1,y+1,46,46,C(cr(0,1)<.5?0x0e1016:0x11131a));
    for(int i=0;i<40;i++){ float x=cr(0,W),y=cr(0,H);
        for(int j=0;j<4;j++){ float nx=x+cr(-9,9),ny=y+cr(-9,9); ImageDrawLine(&im,x,y,nx,ny,C(0x050508)); x=nx;y=ny; } }
    for(int i=0;i<80;i++)ImageDrawRectangle(&im,cr(0,W),cr(0,H),2,1,C(0x1a1d28));
    texFloor=LoadTextureFromImage(im); UnloadImage(im);
    texVig=radial(W,H,H*.35f,W*.62f,C(0,0),C(0,.85f));
    texGlow=radial(140,140,4,70,C(0x5b7fa6,.25f),C(0x5b7fa6,0));
    texLight=radial(340,340,10,170,C(0xffaa5a,.10f),C(0xffaa5a,0));
    texDark=radial(W*2,H*2,110,340,C(0x00000c,0),C(0x00000c,.92f));
    Image g=GenImageWhiteNoise(W+64,H+64,.5f);
    Color* px=(Color*)g.data; for(int i=0;i<(W+64)*(H+64);i++){ unsigned char v=GetRandomValue(0,255); px[i]={v,v,v,255}; }
    texGrain=LoadTextureFromImage(g); UnloadImage(g);
    const char* fs=
        "#version 330\n"
        "in vec2 fragTexCoord; in vec4 fragColor; out vec4 finalColor;\n"
        "uniform sampler2D texture0; uniform float ca;\n"
        "void main(){ vec2 o=vec2(ca/960.0,0.0);\n"
        " vec3 c=texture(texture0,fragTexCoord).rgb;\n"
        " if(ca>0.0){ vec3 s=vec3(texture(texture0,fragTexCoord+o).r,texture(texture0,fragTexCoord-o).gb); c=mix(c,s,0.8); }\n"
        " finalColor=vec4(c,1.0); }\n";
    shPost=LoadShaderFromMemory(nullptr,fs); locCA=GetShaderLocation(shPost,"ca");
}
void blitRT(RenderTexture2D& rt_){ DrawTexturePro(rt_.texture,{0,0,(float)W*SS,-(float)H*SS},{0,0,W,H},{0,0},0,WHITE); }

void drawSk(Enemy& e){
    const string& t=e.ty; bool f=e.fl>0; float s=e.r/9;
    Color col=f?WHITE:C(t=="archer"?0xd6e0a8:t=="hexer"?0xb9a0e8:t=="bomber"?0xe0b070:0xe8e4d4);
    rlPushMatrix(); rlTranslatef(roundf(e.x),roundf(e.y),0); float sc=t=="runner"?.8f:s; rlScalef(sc,sc,1);
    if(t=="runner"){ float aa=atan2f(p.y-e.y,p.x-e.x); Color g=col;g.a=64; fillRect(-cosf(aa)*10-4,-sinf(aa)*10-3,8,12,g); }
    ellipseFill(0,10,11,4,C(0,.45f));
    if(st!=MENU)rlTranslatef(0,-fabsf(sinf(rt*9+e.id*1.7f))*1.8f,0);
    fillRect(-4,2,8,7,col);
    if(!f){ fillRect(-3,4,6,1,C(0x0a0b0f)); fillRect(-3,6,6,1,C(0x0a0b0f)); }
    fillRect(-5,8,2,3,col);fillRect(3,8,2,3,col);fillRect(-7,2,2,5,col);fillRect(5,2,2,5,col);
    poly({{-6,-1},{-5,-9},{5,-9},{6,-1},{3,3},{-3,3}},col);
    if(t=="brute"){ poly({{-9,0},{-4,-5},{-3,3}},col); poly({{9,0},{4,-5},{3,3}},col); }
    fillRect(-4,-6,3,3,C(0x10131a));fillRect(1,-6,3,3,C(0x10131a));
    Color eye=f?WHITE:C(0xe02030); fillRect(-3,-5,2,2,eye);fillRect(2,-5,2,2,eye);
    if(E.size()<70&&!f&&st!=MENU)bl(e.x,e.y-4,7,C(0xff2030),.5f);
    if(t=="archer")arcStroke(8,2,7,-1.2f,1.2f,2,C(0x8a5a2a));
    if(t=="hexer"){ fillRect(-5,-11,10,3,C(0x7a4ac0)); fillRect(-2,-15,4,4,C(0x7a4ac0)); }
    if(t=="bomber"){ fillCircle(8,0,4,C(0x333333)); fillRect(8,-5,1,2,C(0xff8a2a)); }
    if(t=="shielder")arcStroke(0,0,13,e.sf-.9f,e.sf+.9f,3,C(0x88aabb));
    else if(t=="chorus")circleStroke(0,-2,10,1,C(0x6fe06f));
    else if(t=="mirror"){ circleStroke(0,0,11,1,C(0x7fe0ff)); fillRect(-6,-8,12,18,C(0x7fe0ff,.25f)); }
    else if(t=="grabber"&&e.gw>0)fillRect(-14,-4,28,6,C(0xff2828,.4f+.4f*sinf(rt*30)));
    else if(t=="splitter"||t=="splitlet")fillRect(-6,-8,12,18,C(0x78c850,.35f));
    rlPopMatrix();
}
void drawBoss(Enemy& e){
    float ga0=GA; if(e.inv)GA*=.35f;
    bool f=e.fl>0; const string& n=e.n;
    static std::map<string,std::pair<unsigned,unsigned>> PAL={{"WITCH",{0x5a2a8a,0xc9a0ff}},{"KING",{0xa8902a,0xe8e4d4}},{"DRAGON",{0xa02020,0xff7a2a}},{"NECRO",{0x142414,0x5fff8a}},{"SWARM",{0x8a1a1a,0xff6a4a}},{"GOLEM",{0x7fa8c8,0xe8f4ff}},{"MUMMY",{0xbfa56a,0xe8dcb0}},{"SMITH",{0x5a5a66,0xff8a2a}},{"MINO",{0x6a3a22,0xe8e4d4}},{"LEVI",{0x1a5a7a,0x7fe0ff}},{"ALERD",{0x8a94a6,0xe8e4d4}},{"HAND",{0xe8d8c8,0xff6a6a}}};
    Color p0=C(PAL[n].first),p1=C(PAL[n].second);
    rlPushMatrix(); rlTranslatef(roundf(e.x),roundf(e.y),0); float pu=1+sinf(rt*4)*.03f; rlScalef(pu,pu,1);
    ellipseFill(0,39,50,11,C(0,.5f));
    fillRect(-30,-8,60,46,f?WHITE:p0); fillCircle(0,-22,22,f?WHITE:p1);
    Color ey=n=="KING"?C(0xc01c28):C(0x111111);
    fillRect(-12,-28,8,7,ey);fillRect(4,-28,8,7,ey);fillRect(-10,-26,4,4,p1);fillRect(6,-26,4,4,p1);
    if(n=="WITCH"){
        ellipseFill(0,-22,11,16,C(0xf2efe6)); fillRect(-8,-26,6,2,C(0x111111)); fillRect(2,-26,6,2,C(0x111111));
        for(int i=-2;i<=2;i++)poly({{i*12-6.f,36},{i*12+sinf(rt*4+i)*7,64},{i*12+6.f,36}},f?WHITE:C(0x3d1d66));
        poly({{-26,-38},{26,-38},{0,-84}},C(0x3a1a60));
    }
    if(n=="KING"){
        for(int i=-2;i<=2;i++)fillRect(i*11-4,34,8,16+sinf(rt*3+i*1.3f)*5,f?WHITE:C(0x3a2a2a));
        for(int i=-2;i<=2;i++)fillRect(i*10-3,-52,6,i%2?12:20,C(0xffc84a));
        fillRect(-24,-44,48,6,C(0xffc84a));
    }
    if(n=="NECRO"){
        fillCircle(0,-22,17,C(0x021208));
        for(int i=0;i<5;i++){ float x=-30+fmodf(i*14+rt*30,60); fillRect(x,37,fminf(8,30-x),2,p1); }
        circleStroke(0,0,48+sinf(rt*5)*4,3,p1);
        poly({{-28,-30},{28,-30},{0,-62}},C(0x050a05));
    }
    Color c=f?WHITE:p1;
    if(n=="GOLEM"){ fillRect(-42,-12,16,22,c); fillRect(26,-12,16,22,c); }
    else if(n=="MUMMY"){ for(int i=-2;i<=2;i++)fillRect(-30,i*8,60,3,c); }
    else if(n=="SMITH"){ fillRect(34,-30,10,50,C(0x777777)); fillRect(26,-34,26,14,C(0x777777)); }
    else if(n=="MINO"){ fillRect(-26,-46,8,18,c);fillRect(18,-46,8,18,c);fillRect(-30,-46,6,6,c);fillRect(24,-46,6,6,c); }
    else if(n=="LEVI"){ for(int i=1;i<5;i++)fillRect(-20+i*14,30+i*8,22-i*2,12,p0); }
    else if(n=="ALERD"){ fillRect(-4,-56,8,16,C(0xc01c28)); }
    else if(n=="HAND"){ for(int i=-2;i<=2;i++)fillRect(i*13-4,-60+abs(i)*8,8,30,c); }
    rlPopMatrix();
    if(st!=MENU)bl(e.x,e.y-22,16,p1,.6f);
    GA=ga0;
    if(e.blade>0)for(int k=0;k<2;k++){ float a=e.ba+k*PI; fillCircle(e.x+cosf(a)*100,e.y+sinf(a)*100,e.blade>4.9f?10:16,e.blade>4.9f?C(0xffffff,.35f):WHITE); }
    if(e.chan>0){
        circleStroke(e.x,e.y,150,2,C(0x5fff8a)); arcStroke(e.x,e.y,100,rt,rt+4,2,C(0x5fff8a));
        circleStroke(e.x,e.y,60+(1-e.chan/6)*320,4,C(0xc27bff));
        fillRect(e.x-50,e.y+48,100,8,C(0x222222)); fillRect(e.x-50,e.y+48,100*fminf(1,e.cd/(e.max*.03f)),8,C(0x9fff9f));
    }
}
void drawKnight(){
    float bob=p.roll>0?0:sinf(rt*6);
    rlPushMatrix(); rlTranslatef(roundf(p.x),roundf(p.y+bob),0);
    ellipseFill(0,11,13,4.5f,C(0,.5f));
    p.lx+=(p.x-p.lx)*.2f; p.ly+=(p.y-p.ly)*.2f;
    float cx=clampf((p.lx-p.x)*1.4f,-14,14),cy=clampf((p.ly-p.y)*1.4f,-8,8);
    poly({{-5,-1},{5,-1},{cx+sinf(rt*8)*2,13+cy}},C(0x6a1a22));
    if(p.roll>0){ float a=atan2f(p.ry,p.rx)*RAD2DEG; rlRotatef(a,0,0,1); rlScalef(1.3f,.75f,1); rlRotatef(-a,0,0,1); }
    bool f=p.fl>0||(p.hurt>0&&((int)(rt*20))%2);
    fillRect(-6,-2,12,12,f?WHITE:C(0x5b7fa6)); fillCircle(0,-6,6,f?WHITE:C(0x9aa7b8));
    fillRect(-4,-7,8,2,C(0x10141c)); fillRect(-3,-7,6,1,C(0xff9646,.5f));
    float sd=cosf(p.face)>=0?1:-1;
    fillRect(-sd*9-3,-2,6,10,f?WHITE:C(0x3a557a));
    poly({{sd*7-1,2},{sd*7+3,2},{sd*7+2,-11},{sd*7+1,-14},{sd*7,-11}},chn||rel("glint")?WHITE:C(0xe8e4d4));
    fillRect(sd*7+(sd>0?2:-1),-10,1,11,C(chn?0xbfe8ff:0xffb060));
    fillRect(sd*6,-2,1,12,C(0xff9646,.35f));
    rlPopMatrix();
}
void shapeProj(const string& k){
    if(k=="arrow"||k=="spear"){ poly({{12,0},{-8,-6},{-8,6}},C(k=="arrow"?0xd6e0a8:0x9fff9f)); polyStroke({{12,0},{-8,-6},{-8,6}},2,WHITE); }
    else if(k=="orb"){ poly({{9,0},{0,-9},{-9,0},{0,9}},C(0xc27bff)); polyStroke({{9,0},{0,-9},{-9,0},{0,9}},2,WHITE); }
    else if(k=="fire"){ fillCircle(0,0,6,C(0xffb040)); circleStroke(0,0,6,2,WHITE); circleStroke(0,0,11,2,WHITE); }
    else arcStroke(0,0,14,-1,1,4,C(0xffd9a0));
}
Color PC(const string& k){ return C(k=="arrow"?0xd6e0a8:k=="spear"?0x9fff9f:k=="orb"?0xc27bff:k=="fire"?0xffb040:0xffd9a0); }
void drawWorld(){
    drawFloor(bi);
    float l=BL-16,r=BR+16,t_=BT-16,b_=BB+16;
    Color dk=C(0x050507);
    fillRect(0,0,W,t_,dk);fillRect(0,b_,W,H-b_,dk);fillRect(0,t_,l,b_-t_,dk);fillRect(r,t_,W-r,b_-t_,dk);
    bool mv=fabsf(ar.ts-ar.s)>.002f;
    DrawRectangleLinesEx({l,t_,r-l,b_-t_},14,al(BIO[bi].w,.2f+.12f*sinf(rt*3)+(mv?.3f:0)));
    strokeRect(l,t_,r-l,b_-t_,mv?6:4,C(mv?0xff6a2a:0x1d2130));
    drawDecals(GetFrameTime());
    drawTorches();
    for(auto& t:TR){
        float a=t.arm>0?.3f+.5f*fabsf(sinf(rt*10)):1; GA=a;
        if(t.k=="spk"){
            bool w=t.arm<=0&&t.ph>=1.2f&&t.ph<2,er=t.arm<=0&&t.ph>=2;
            fillRect(t.x-24,t.y-24,48,48,er?C(0xe8e4d4):w?C(0xff2828,.3f+.4f*fabsf(sinf(t.ph*20))):C(0x1c1f2a));
            strokeRect(t.x-24,t.y-24,48,48,2,er?WHITE:C(0xb3202a));
            if(er)for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2)poly({{t.x+i*12-5,t.y+j*12+8},{t.x+i*12,t.y+j*12-12},{t.x+i*12+5,t.y+j*12+8}},WHITE);
        } else if(t.k=="fr"){
            fillCircle(t.x,t.y,t.r,C(0x5aaaff,.22f)); circleStroke(t.x,t.y,t.r,2,C(0x7fd0ff));
            rlPushMatrix(); rlTranslatef(t.x,t.y,0); rlRotatef(rt*.6f*RAD2DEG,0,0,1);
            strokeRect(-12,-12,24,24,2,C(0xbfe8ff)); rlRotatef(45,0,0,1); strokeRect(-12,-12,24,24,2,C(0xbfe8ff)); rlPopMatrix();
            GA=.3f*a; circleStroke(t.x,t.y,t.r*1.05f,2,C(0xbfe8ff));
        } else if(t.k=="ice"||t.k=="mire"){
            fillCircle(t.x,t.y,t.r,t.k=="ice"?C(0xb4e6ff,.25f):C(0x46a03c,.3f));
            circleStroke(t.x,t.y,t.r,2,C(t.k=="ice"?0xcfeaff:0x7fe06a));
        } else if(t.k=="st")fillRect(t.x-90,t.y-45,180,90,C(0xc8a050,.3f));
        else{
            line(W/2,H/2,W/2+cosf(t.a)*440,H/2+sinf(t.a)*440,t.arm>0?2:6,t.arm>0?C(0xffffff,.3f):C(0xe8e4d4));
            fillCircle(W/2,H/2,8,C(0xff8a2a)); bl(W/2,H/2,18,C(0xff8a2a),.6f);
            if(t.arm<=0)fillCircle(W/2+cosf(t.a)*440,H/2+sinf(t.a)*440,14,C(0xb3202a));
        }
    }
    GA=1;
    for(auto& hp_:HZ){ Hz& h=*hp_;
        if(h.s=='r'){ if(h.rad>0)circleStroke(h.x,h.y,h.rad,8,C(0xff6a2a)); continue; }
        bool warn=h.w>0; float k=warn?1-h.w/h.w0:1;
        GA=warn?.18f+.3f*k:h.life>0?.35f+.15f*sinf(rt*12):.8f;
        Color fc=C(warn?0xff2020:0xff8a2a),sc=C(warn?0xff5050:0xffd9a0); float lw=warn?2:3;
        if(h.s=='c'){
            fillCircle(h.x,h.y,h.r,fc); circleStroke(h.x,h.y,h.r,lw,sc);
            if(h.bomb&&warn){ float bx=h.sx+(h.x-h.sx)*k,by=h.sy+(h.y-h.sy)*k-sinf(k*PI)*80; GA=1; fillCircle(bx,by,6,C(0x222222)); circleStroke(bx,by,6,2,C(0xff8a2a)); }
        } else if(h.s=='l')line(h.x,h.y,h.x2,h.y2,h.wd*2,fc);
        else{
            sector(h.x,h.y,h.len,h.a-h.half,h.a+h.half,fc);
            arcStroke(h.x,h.y,h.len,h.a-h.half,h.a+h.half,lw,sc);
            line(h.x,h.y,h.x+cosf(h.a-h.half)*h.len,h.y+sinf(h.a-h.half)*h.len,lw,sc);
            line(h.x,h.y,h.x+cosf(h.a+h.half)*h.len,h.y+sinf(h.a+h.half)*h.len,lw,sc);
        }
        GA=1;
    }
    for(auto& s:PD){ float k=fmaxf(0,s.w)/s.m; GA=.4f+.5f*(1-k); circleStroke(s.x,s.y,6+12*k,2,C(0xb3202a)); }
    GA=1;
    for(auto& o:OB){
        float f=o.t<2?fmaxf(0,o.t/2):1;
        fillCircle(o.x,o.y,8*f,C(0xa050ff,.25f*f)); fillRect(o.x-2*f,o.y-3*f,4*f,6*f,OC(o.v));
        bl(o.x,o.y,10*f,C(0xa050ff),.7f); arcStroke(o.x,o.y,7*f,rt*2,rt*2+4,1,C(0xdcb4ff,.6f));
    }
    for(auto& t:TK){
        rlPushMatrix(); rlTranslatef(t.x,t.y,0); rlRotatef(rt*2*RAD2DEG,0,0,1);
        strokeRect(-12,-12,24,24,3,C(0xffc84a)); rlRotatef(45,0,0,1); strokeRect(-12,-12,24,24,3,C(0xffc84a)); rlPopMatrix();
        fillCircle(t.x,t.y,4,C(0xffc84a));
    }
    DrawTexture(texGlow,p.x-70,p.y-70,WHITE);
    if(has("frost"))circleStroke(p.x,p.y,50+40*p.ab["frost"],2,C(0x7fd0ff,.3f));
    if(has("thorns"))for(int i=0;i<12;i++)arcStroke(p.x,p.y,16,i*TAU/12,i*TAU/12+.2f,2,C(0xb3202a));
    for(auto& e:E) if(rt-e->bat<.35f){ line(e->x,e->y,e->bx,e->by,3,C(0x6fe06f)); bl(e->bx,e->by,10,C(0x6fe06f),.6f); }
    for(auto& e:E) if(!e->boss)drawSk(*e);
    for(auto& e:E) if(e->boss)drawBoss(*e);
    for(auto& t:p.tr){
        int b=std::min(2,(int)((.25f-t.t)*12)); float X=roundf(t.x),Y=roundf(t.y);
        unsigned cs[3]={0x8fb0d0,0x6f90b5,0x4a5a70}; float as[3]={.3f,.18f,.08f};
        fillRect(X-6,Y-2,12,12,C(cs[b],as[b])); fillCircle(X,Y-6,6,C(cs[b],as[b]));
    }
    if(PT.on){
        Color c=BIO[PT.b].w; float t=rt*3;
        for(int i=0;i<3;i++){ float a0=t*(i%2?-1:1); GA=.8f-i*.2f; arcStroke(PT.x,PT.y,34-i*8,a0,a0+4.5f,5,c); }
        GA=.25f; fillCircle(PT.x,PT.y,30,c); GA=1;
        if(PT.b==1)for(int i=0;i<14;i++){ float a=i*.9f+t*.4f,rr=50+fmodf(i*13+rt*20,40); fillRect(PT.x+cosf(a)*rr,PT.y+sinf(a)*rr,2,2,C(0xffffff,.9f)); }
        bl(PT.x,PT.y,44,c,.7f); txo("ENTER",PT.x,PT.y-48,12,WHITE);
    }
    for(auto& c:CP){ Color cc=C(c.k=='c'?0xffd84a:0x7fe0ff); fillCircle(c.x,c.y,6+sinf(rt*8)*1.5f,cc); bl(c.x,c.y,12,cc,.7f); }
    for(auto& h:HD){
        GA=h.t<2?.5f:1; fillRect(h.x-6,h.y-6,12,12,WHITE); fillRect(h.x-5,h.y-1,10,3,C(0xd02030)); fillRect(h.x-1,h.y-5,3,10,C(0xd02030)); GA=1;
        bl(h.x,h.y,12,C(0xff6060),.5f);
    }
    drawKnight();
    // cues
    if(rel("glint"))bl(p.x+cosf(p.face)*14,p.y-6,16,WHITE,.5f);
    { float a=p.face; poly({{p.x+cosf(a)*18,p.y+10+sinf(a)*8},{p.x+cosf(a+2.5f)*10,p.y+10+sinf(a+2.5f)*5},{p.x+cosf(a-2.5f)*10,p.y+10+sinf(a-2.5f)*5}},C(0xffc878,.55f)); }
    if(p.idle>=3)circleStroke(p.x,p.y,14,2,C(0xbfe8ff,.3f+.2f*sinf(rt*12)));
    for(auto& q:PR) if(q->enemy&&q->d<=0&&(q->x-p.x)*(q->x-p.x)+(q->y-p.y)*(q->y-p.y)<4900){ txo("PARRY",p.x,p.y-28,11,C(0xfff6a0)); break; }
    if(chn)bl(p.x,p.y,30,WHITE,.8f);
    if((p.roll>0&&p.roll<=p.rd*.6f)||p.post>0){
        float a=.5f+.5f*sinf(rt*40); arcStroke(p.x,p.y+9,16,.2f,2.9f,2,C(0xffd9a0,a)); fillRect(p.x+7,p.y-13,3,3,C(0xffffff,a));
    }
    if(p.wind.t>0&&p.wind.w>0)line(p.x,p.y,p.x+cosf(p.wind.a)*60,p.y+sinf(p.wind.a)*60,3,C(0xe8f8d0,.6f));
    if(p.sw>0){
        float k=p.sw/.16f,R=p.range*(p.sh>1?1.15f:1),a0=p.sspin?0:p.sa-p.sh,a1=p.sspin?TAU:p.sa+p.sh;
        GA=fminf(1,k);
        arcStroke(p.x,p.y,R,a0,a1,8,p.col); arcStroke(p.x,p.y,R,a0,a1,3,C(0xffd9a0));
        if(p.sh>1){ arcStroke(p.x,p.y,R,a0,a1,2,WHITE); GA=k*.5f; arcStroke(p.x,p.y,R,a0,a1,14,C(0xc82828,.6f)); }
        GA=1;
        for(int i=0;i<=6;i++){ float a=a0+(a1-a0)*i/6; bl(p.x+cosf(a)*R,p.y+sinf(a)*R,9,C(0xff9a40),.5f); }
    }
    int pi_=0;
    for(auto& a:ALL) if(has(a.id)&&pi_<8){ float an=rt*1.5f+pi_*.785f; fillRect(roundf(p.x+cosf(an)*24)-2,roundf(p.y+sinf(an)*24)-2,4,4,C(RC[a.rar])); pi_++; }
    for(auto& qp:PR){ Proj& q=*qp;
        float c=cosf(q.a),n=sinf(q.a);
        if(q.d>0)line(q.x,q.y,q.x+c*600,q.y+n*600,2,C(0xff3c3c,.25f+.4f*fminf(1,1-q.d)));
        else{ GA=.25f; line(q.x,q.y,q.x-c*26,q.y-n*26,5,PC(q.k)); GA=.5f; line(q.x,q.y,q.x-c*14,q.y-n*14,3,PC(q.k)); GA=1; bl(q.x,q.y,13,PC(q.k),.7f); }
        rlPushMatrix(); rlTranslatef(q.x,q.y,0); rlRotatef(q.a*RAD2DEG,0,0,1);
        if(SET.hcb)fillCircle(0,0,13,C(0,.75f));
        if(SET.bs)shapeProj(q.k);
        else if(q.k=="arrow"||q.k=="spear"){ Color cc=C(q.k=="arrow"?0xd6e0a8:0x9fff9f); fillRect(-10,-1.5f,20,3,cc); fillRect(8,-4,4,8,cc); }
        else if(q.k=="orb"){ fillCircle(0,0,11,C(0xb464ff,.3f)); fillCircle(0,0,6,C(0xc27bff)); }
        else if(q.k=="fire"){ fillCircle(0,0,11,C(0xff781e,.4f)); fillCircle(0,0,6,C(0xffb040)); }
        else arcStroke(0,0,14,-1,1,4,C(0xffd9a0));
        rlPopMatrix();
    }
    for(auto& q:FX){ Color c=q.c; c.a=(unsigned char)(255*clampf(q.t*3,0,1)); DrawRectangle(roundf(q.x),roundf(q.y),q.s,q.s,c); }
    for(auto& n:NM){ GA=clampf(n.t/n.m*2,0,1); txo(n.s,n.x,n.y,n.sz*(1+fmaxf(0,n.t/n.m-.8f)*1.5f),n.c); }
    GA=1;
    drawWeather();
    float cd=1-p.rc/p.rcd;
    if(cd>0)arcStroke(p.x,p.y+4,18,.31f,.31f+2.5f*cd,3,C(cd>=1?0x5b7fa6:0x444444));
}
void drawPost(){
    BeginShaderMode(shPost);
    float ca=caT>0?2.f*SET.fl/100*caT/.12f:0; SetShaderValue(shPost,locCA,&ca,SHADER_UNIFORM_FLOAT);
    blitRT(rtWorld);
    EndShaderMode();
    if(SET.gx){
        BeginBlendMode(BLEND_MULTIPLIED);
        DrawTexturePro(rtLight.texture,{0,0,W/2.f,-H/2.f},{0,0,W,H},{0,0},0,WHITE);
        EndBlendMode();
        if(SET.bm){
            BeginBlendMode(BLEND_ADDITIVE);
            DrawTexturePro(rtBloom.texture,{0,0,W/4.f,-H/4.f},{0,0,W,H},{0,0},0,WHITE);
            EndBlendMode();
        }
        BeginBlendMode(BLEND_ADDITIVE); DrawTexture(texLight,p.x-170,p.y-170,WHITE); EndBlendMode();
        static vector<Vector3> DM;
        if(DM.empty())for(int i=0;i<40;i++)DM.push_back({cr(0,W),cr(0,H),cr(0,TAU)});
        float tm=GetTime();
        for(auto& m:DM){ m.x=fmodf(m.x+.15f+sinf(tm+m.z)*.1f+W,W); m.y=fmodf(m.y-.1f+cosf(tm*.7f+m.z)*.1f+H,H); DrawRectangle(m.x,m.y,2,2,BIO[bi].p); }
    }
    DrawTexture(texVig,0,0,WHITE);
    if(bi==8||wmod=="ECLIPSE")DrawTexture(texDark,p.x-W,p.y-H,WHITE);
    if(chn)fillRect(0,0,W,H,C(0x000c04,.3f));
    if(SET.gx&&SET.gr){ int k=((int)(GetTime()*20))%3; DrawTexture(texGrain,-k*21,-k*13,C(0xffffff,.035f)); }
    if(dark>0)fillRect(0,0,W,H,C(0x00000a,dark));
    if(p.wslow>0)fillRect(0,0,W,H,C(0x783cc8,.15f));
    float F=SET.fl/100.f;
    if(hurtFl>0)fillRect(0,0,W,H,C(0xb3202a,hurtFl*.9f*F));
    if(gfl>0)fillRect(0,0,W,H,C(0x3cc850,gfl*.5f*F));
    if(vfl>0)fillRect(0,0,W,H,C(0xa050ff,vfl*.5f*F));
    if(fade>0)fillRect(0,0,W,H,C(0,fade));
    if(rpul>0)fillRect(0,0,W,H,C(0xb3202a,rpul*.4f*F));
}
string clockStr(){ int m=rt/60,s=(int)rt%60; return to_string(m)+":"+(s<10?"0":"")+to_string(s); }
string fix1(float v){ char b[16]; snprintf(b,16,"%.1f",v); return b; }
void drawHUD(int fps){
    int c=cost(); float fr=fminf(1,(float)orbs/c);
    rlPushMatrix(); rlTranslatef(0,16,0);
    fillRect(0,0,W,16,C(0x120a1c));
    if(fr>0)DrawRectangleGradientH(0,0,W*fr,16,C(0x6a2ac0),C(0xc27bff));
    fillRect(0,1,W*fr,2,C(0xffffff,.35f));
    float sx=fmodf(rt*220,W+100)-100; fillRect(fmaxf(0,sx),0,fmaxf(0,fminf(sx+80,W*fr)-fmaxf(0,sx)),16,C(0xffffff,.28f));
    strokeRect(.5f,.5f,W-1,15,1,C(0xc27bff));
    string so="SHADOW ORBS "+to_string(orbs)+" / "+to_string(c);
    tx(so,W/2+1,13,11,BLACK); tx(so,W/2,12,11,WHITE);
    tx("WAVE "+to_string(wave),20,38,16,C(0xe8e4d4),-1);
    if(!wmod.empty())tx("["+wmod+"]",20,52,11,C(0xffc84a),-1);
    tx("KILLS "+to_string(kills),125,38,13,C(0xe8e4d4),-1);
    tx("TIME "+clockStr(),225,38,13,C(0xe8e4d4),-1);
    tx("SOULS "+to_string((int)souls)+"/100",325,38,12,souls<1?C(0xff6666):C(0xe8e4d4),-1);
    tx("SOUL LV "+to_string(S.lv)+(S.lv?"  +"+to_string(iround(p.sb*100))+"% dmg":""),S.lv?565:525,38,12,C(0xc27bff));
    string cur="COINS "+to_string((int)Save::num("cur."+MD()+".coins"))+"  GEMS "+to_string((int)Save::num("cur."+MD()+".diamonds"))+(dbg?" TEST":"");
    tx(cur,W-20,38,12,C(0xffd84a),1);
    tx("BEST "+to_string(best),W-20,54,12,C(0xffc84a),1);
    const CT_& t=tier();
    tx(string(t.n)+"  x"+(t.m==(int)t.m?to_string((int)t.m):fix1(t.m))+"   "+to_string(cb),W-20,76,18,C(t.min>=20?0xffc84a:0xe8e4d4),1);
    fillRect(W-140,84,120,6,C(0x222222)); fillRect(W-140,84,120*greed/100,6,C(0xffa030));
    tx("GREED x"+fix1(1+2*greed/100),W-20,100,10,C(0xffa030),1);
    tx("SCORE "+to_string(score)+(ascMult()>1?"  ASC x"+fix1(ascMult()):""),W-20,146,13,C(0xffd84a),1);
    Enemy* bs=nullptr; for(auto& e:E) if(e->boss){ bs=e.get(); break; }
    if(wtL<5&&wtL>0&&introT<=0&&!clr&&wave%5!=0&&!bs){
        float a=.6f+.4f*sinf(GetTime()*10); fillRect(W-140,108,120*wtL/5,6,C(0xb3202a,a)); tx("THE DARK",W-20,126,10,C(0xff6666,a),1);
    }
    tx("SEED "+seedStr+(HC?"  HARDCORE":""),W-20,H-28,11,C(0x666677),1);
    if(SET.fps)tx(to_string(fps)+" FPS",W-20,H-42,11,C(0x666677),1);
    if(bs){
        fillRect(180,48,600,14,C(0x222222));
        bs->gh=bs->gh<0?bs->hp:fmaxf(bs->hp,bs->gh-bs->max*.002f);
        float hw=600*fmaxf(0,bs->hp)/bs->max;
        fillRect(180,48,600*fmaxf(0,bs->gh)/bs->max,14,WHITE); fillRect(180,48,hw,14,C(0xb3202a)); fillRect(177+hw,48,3,14,C(0xff6a4a));
        Color bn=C(0xe8e4d4);
        fillRect(172,44,8,8,bn);fillRect(780,44,8,8,bn);fillRect(172,58,8,8,bn);fillRect(780,58,8,8,bn);
        strokeRect(180.5f,48.5f,599,13,1,bn);
        tx(NAME[bs->n],W/2,76,14,C(0xff9a7a));
    }
    rlPopMatrix();
    if(p.gh<p.hp)p.gh=p.hp;
    p.gh=fmaxf(p.hp,p.gh-p.max*.04f);
    float f=(float)p.hp/p.max;
    fillRect(0,0,W,14,C(0x1a0a0c)); fillRect(0,0,W*p.gh/p.max,14,WHITE);
    float a=f<.2f?.7f+.3f*sinf(GetTime()*8.3f):1;
    fillRect(0,0,W*f,14,C(f>.6f?0x3cb44b:f>.3f?0xe6c13a:0xd02030,a));
    string hs=to_string(p.hp)+" / "+to_string(p.max);
    tx(hs,W/2+1,12,12,BLACK); tx(hs,W/2,11,12,WHITE);
    if(HC)tx("ONE HIT KILLS",W-10,11,11,C(0xff4040),1);
    if(dbg){ fillRect(4,60,150,18,C(0xc01010)); tx("DEBUG MODE",79,73,12,WHITE); }
    if(prac){ fillRect(4,60,150,18,C(0x206020)); tx(string("PRACTICE")+(pracInv?"":" (LIVE)"),79,73,12,WHITE); }
    int k=0;
    for(auto& ab:ALL) if(has(ab.id)){
        if(k<8){ fillRect(16+k*22,H-58,18,18,C(RC[ab.rar])); tx(ab.name.substr(0,1),25+k*22,H-44,12,C(0x0a0b0f));
            if(p.ab[ab.id]>1)tx(to_string(p.ab[ab.id]),32+k*22,H-60,9,WHITE); }
        k++;
    }
    if(k>8)tx("+"+to_string(k-8),16+8*22,H-44,12,C(0xe8e4d4),-1);
    for(size_t i=0;i<p.rel.size();i++){
        float x=24+i*22.f; poly({{x,H-86.f},{x+9,H-77.f},{x,H-68.f},{x-9,H-77.f}},C(0xffc84a));
        for(auto& q:RELICS) if(q.id==p.rel[i])tx(q.name.substr(0,1),x,H-73,9,C(0x0a0b0f));
    }
}
void wrap(const string& s,float x,float y,size_t n,float sz=13){
    std::istringstream in(s); string w,l; float yy=y;
    while(in>>w){ if(!l.empty()&&l.size()+w.size()>n){ tx(l,x,yy,sz,C(0xaaaabb)); yy+=18;l=""; } l+=w+" "; }
    tx(l,x,yy,sz,C(0xaaaabb));
}
float cardX(int i){ int n=offers.size(),gp=n>3?14:40; return (W-(n*220+(n-1)*gp))/2.f+i*(220+gp); }
void drawPick(){
    fillRect(0,0,W,H,C(0,.75f));
    tx("CHOOSE AN ABILITY",W/2,90,32);
    string rr=(p.rr?to_string(p.rr)+" armory ":"")+string(cb>=20&&!rrC?"combo A+":"")+(!p.rr&&(cb<20||rrC)?"none":"");
    tx("click, 1-3, or arrows + ENTER     R: reroll ("+rr+")",W/2,118,13,C(0x5b7fa6));
    for(int i=0;i<(int)offers.size();i++){
        auto& a=offers[i]; float x=cardX(i),y=150; bool on=i==sel; Color rc=C(RC[a.rar]);
        fillRect(x,y,220,250,C(on?0x1c2230:0x12151d));
        strokeRect(x,y,220,250,a.rar?5:3,on?C(0xff8a2a):rc);
        fillCircle(x+110,y+70,34,rc);
        tx(a.name.substr(0,1),x+110,y+84,42,C(0x0a0b0f));
        string nm=a.name; int lv=p.ab[a.id]; const char* R1[]={"","I","II","III"}; const char* R2[]={"","II","III","III"};
        if(a.rar<3&&lv>0&&lv<4)nm+=string("  ")+R1[lv]+">"+R2[lv];
        float nsz=nm.size()>19?12:nm.size()>15?14:16;
        tx(nm,x+110,y+140,nsz,C(on?0xff8a2a:0xe8e4d4));
        tx(RN[a.rar],x+110,y+24,13,rc);
        wrap(a.desc,x+110,y+172,25,12);
        if(TIERD.count(a.id))tx(TIERD[a.id],x+110,y+236,TIERD[a.id].size()>26?9:10,C(0x77aa88));
        tx(to_string(i+1),x+14,y+24,14,C(0x5b7fa6),-1);
    }
}
