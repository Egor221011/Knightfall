// KNIGHTFALL - local accounts. Passwords are stored as salted SHA-256 hashes; each account has its own save file.
#pragma once
#include <random>
namespace Acc {
static string sha256(const string& in){
    static const uint32_t K[64]={0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
    auto R=[](uint32_t x,int n){ return (x>>n)|(x<<(32-n)); };
    uint32_t h[8]={0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
    string m=in; uint64_t bits=(uint64_t)in.size()*8; m+=(char)0x80;
    while(m.size()%64!=56)m+=(char)0;
    for(int i=7;i>=0;i--)m+=(char)(bits>>(i*8));
    for(size_t o=0;o<m.size();o+=64){
        uint32_t w[64];
        for(int i=0;i<16;i++)w[i]=((uint8_t)m[o+i*4]<<24)|((uint8_t)m[o+i*4+1]<<16)|((uint8_t)m[o+i*4+2]<<8)|(uint8_t)m[o+i*4+3];
        for(int i=16;i<64;i++)w[i]=w[i-16]+(R(w[i-15],7)^R(w[i-15],18)^(w[i-15]>>3))+w[i-7]+(R(w[i-2],17)^R(w[i-2],19)^(w[i-2]>>10));
        uint32_t a=h[0],b=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],k=h[7];
        for(int i=0;i<64;i++){
            uint32_t t1=k+(R(e,6)^R(e,11)^R(e,25))+((e&f)^(~e&g))+K[i]+w[i],t2=(R(a,2)^R(a,13)^R(a,22))+((a&b)^(a&c)^(b&c));
            k=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;
        }
        h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;h[5]+=f;h[6]+=g;h[7]+=k;
    }
    char out[65]; for(int i=0;i<8;i++)snprintf(out+i*8,9,"%08x",h[i]); return out;
}
string user; // display name of the logged-in player, empty = nobody
std::map<string,string> db; // lowercase name -> salt:hash
string lastUser;
string lower(string s){ for(auto& c:s)c=tolower(c); return s; }
string dir(){ string p=Save::path(); return p.substr(0,p.find_last_of('/')); }
void load(){
    db.clear(); lastUser.clear();
    std::ifstream f(dir()+"/accounts.txt"); string l;
    while(std::getline(f,l)){
        if(!l.empty()&&l.back()=='\r')l.pop_back();
        auto q=l.find('='); if(q==string::npos)continue;
        if(l.substr(0,q)=="@last")lastUser=l.substr(q+1); else db[l.substr(0,q)]=l.substr(q+1);
    }
}
bool store(){
    string p=dir()+"/accounts.txt";
    { std::ofstream f(p+".tmp"); if(!f)return false;
      f<<"@last="<<lastUser<<"\n"; for(auto& [k,v]:db)f<<k<<"="<<v<<"\n"; if(!f)return false; }
    std::error_code ec; std::filesystem::rename(p+".tmp",p,ec); return !ec;
}
string hashPw(const string& salt,const string& pw){ string h=salt+pw; for(int i=0;i<20000;i++)h=sha256(h+salt); return h; }
bool open(const string& name){
    Save::file="user_"+lower(name)+".txt"; Save::data.clear();
    bool ok=Save::load();
    if(!ok){ // keep the unreadable file instead of overwriting it
        std::error_code ec; std::filesystem::copy_file(Save::path(),Save::path()+".damaged",std::filesystem::copy_options::overwrite_existing,ec);
    }
    user=name; lastUser=name; store(); return ok;
}
// Returns an error message, or "" on success
string reg(const string& name,const string& pw,const string& pw2){
    if(name.size()<3)return "Username needs at least 3 characters";
    if(pw.size()<4)return "Password needs at least 4 characters";
    if(pw!=pw2)return "The two passwords don't match";
    string k=lower(name);
    if(db.count(k))return "That username is already taken";
    bool first=db.empty();
    std::random_device rd; string salt=to_string(rd())+to_string(rd())+to_string(time(nullptr));
    salt=sha256(salt).substr(0,24);
    db[k]=salt+":"+hashPw(salt,pw);
    if(!store()){ db.erase(k); return "Could not save the account to disk"; }
    if(first){ // the first account inherits progress made before accounts existed
        std::error_code ec; std::filesystem::copy_file(dir()+"/save.txt",dir()+"/user_"+k+".txt",ec);
    }
    open(name); return "";
}
string login(const string& name,const string& pw){
    auto i=db.find(lower(name));
    if(i==db.end())return "No account with that username";
    auto c=i->second.find(':');
    if(c==string::npos||hashPw(i->second.substr(0,c),pw)!=i->second.substr(c+1))return "Wrong password";
    open(name); return "";
}
void logout(){ Save::flush(); user.clear(); lastUser.clear(); store(); Save::data.clear(); }
}
