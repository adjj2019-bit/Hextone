#include "../engine/hx_effects.h"
#include <cstdio>
#include <cstdlib>
#include <map>
using namespace jsr;
// tmain name in.f32 out.f32 channelsIn channelsOut [param=value ...]
int main(int c,char**v){std::string nm=v[1];std::vector<float>x;{FILE*f=fopen(v[2],"rb");float q;while(fread(&q,4,1,f)==1)x.push_back(q);fclose(f);}int ci=atoi(v[4]),co=atoi(v[5]);std::map<std::string,double>P;for(int i=6;i<c;i++){std::string s=v[i];size_t e=s.find('=');P[s.substr(0,e)]=atof(s.c_str()+e+1);}
 G().sr=48000;const ProcDef*d=nullptr;for(auto&q:procDefs())if(nm==q.name)d=&q;if(!d){printf("no %s\n",nm.c_str());return 1;}
 G().ct=0;int posts=0;{V me=d->make(V());auto*pb=(ProcBase*)me.p;pb->post=[&](const V&){posts++;};
 V par=mkArr();for(auto&n:d->par){V a=mkT<float>(1.0);T<float>(a)->d[0]=(float)(P.count(n.name)?P[n.name]:n.def);A(par)->a.push_back(a);}
 int N=(int)x.size()/2;std::vector<float>o((size_t)N*2);V il=mkT<float>(128.0),ir=mkT<float>(128.0),ol=mkT<float>(128.0),orr=mkT<float>(128.0);V in=arrOf({ci==2?arrOf({il,ir}):arrOf({il})}),ou=arrOf({co==2?arrOf({ol,orr}):arrOf({ol})});
 double worst=0;auto t0=std::chrono::steady_clock::now();for(int k=0;k+128<=N;k+=128){for(int i=0;i<128;i++){T<float>(il)->d[i]=x[(size_t)(k+i)*2];T<float>(ir)->d[i]=x[(size_t)(k+i)*2+1];}
  auto a=std::chrono::steady_clock::now();d->run(me.p,in,ou,par);worst=std::max(worst,std::chrono::duration<double>(std::chrono::steady_clock::now()-a).count());G().ct+=128/48000.0;
  for(int i=0;i<128;i++){o[(size_t)(k+i)*2]=T<float>(ol)->d[i];o[(size_t)(k+i)*2+1]=co==2?T<float>(orr)->d[i]:T<float>(ol)->d[i];}}
 double el=std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count();printf("%.2f %.3f %d\n",el/(N/48000.0)*100,worst*1000,posts);FILE*f=fopen(v[3],"wb");fwrite(o.data(),4,o.size(),f);fclose(f);}return 0;}
