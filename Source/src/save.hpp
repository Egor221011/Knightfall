// Save data: a flat key=value text file in the user's app-data folder
#pragma once
#include <map>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <ctime>
#include <cstdlib>
namespace Save {
static std::map<string,string> data;
static double dirtyAt=-1;
static string file="save.txt";
static string path(){
#ifdef _WIN32
    const char* b=getenv("APPDATA"); string d=string(b?b:".")+"/Knightfall";
#else
    const char* b=getenv("HOME"); string d=string(b?b:".")+"/.knightfall";
#endif
    std::error_code ec; std::filesystem::create_directories(d,ec); return d+"/"+file;
}
static string dump(){ string o="knightfall-save=1\n"; for(auto& [k,v]:data) if(k!="knightfall-save") o+=k+"="+v+"\n"; return o; }
static bool parse(const string& s){
    std::map<string,string> m; std::istringstream in(s); string l;
    while(std::getline(in,l)){ if(!l.empty()&&l.back()=='\r')l.pop_back(); auto q=l.find('='); if(q!=string::npos)m[l.substr(0,q)]=l.substr(q+1); }
    if(!m.count("knightfall-save"))return false;
    m.erase("knightfall-save"); data=m; return true;
}
static bool load(){ std::ifstream f(path()); if(!f)return true; std::stringstream ss; ss<<f.rdbuf(); return parse(ss.str()); }
static bool flush(){
    dirtyAt=-1; string p=path(),t=p+".tmp";
    { std::ofstream f(t); if(!f)return false; f<<dump(); if(!f)return false; }
    std::error_code ec; std::filesystem::rename(t,p,ec); return !ec;
}
static void touch(){ if(dirtyAt<0)dirtyAt=GetTime()+0.5; }
static string str(const string& k,const string& d=""){ auto i=data.find(k); return i==data.end()?d:i->second; }
static double num(const string& k,double d=0){ auto i=data.find(k); if(i==data.end())return d; char* e; double v=strtod(i->second.c_str(),&e); return (e==i->second.c_str()||!std::isfinite(v))?d:v; }
static void set(const string& k,const string& v){ data[k]=v; touch(); }
static void set(const string& k,double v){ std::ostringstream o; o.precision(15); o<<v; data[k]=o.str(); touch(); }
static void add(const string& k,double v){ set(k,num(k)+v); }
static void erasePrefix(const string& p){ for(auto i=data.begin();i!=data.end();) if(i->first.rfind(p,0)==0) i=data.erase(i); else ++i; touch(); }
}
