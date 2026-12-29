// Made by native/tools/jsc.mjs from the page's own effects. Do not edit: change the page and run the tool again.
#pragma once
#include "jsrt.h"
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunused-value"
#endif
namespace jsr {
inline double sgnj(double x){return x>0?1:x<0?-1:x;}
struct ProcBase:Obj{std::function<V(const V&)>onmsg;std::function<void(const V&)>post;};
struct Ob108:Obj{double dJ=NaN;double ageJ=NaN;double lifeJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"d"))return V(dJ);if(!std::strcmp(k,"age"))return V(ageJ);if(!std::strcmp(k,"life"))return V(lifeJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("d",V(dJ));f("age",V(ageJ));f("life",V(lifeJ));}};
struct Ob117:Obj{double dJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"d"))return V(dJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("d",V(dJ));}};
struct Ob121:Obj{V bJ;double iJ=NaN;double nJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"b"))return V(bJ);if(!std::strcmp(k,"i"))return V(iJ);if(!std::strcmp(k,"n"))return V(nJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("b",V(bJ));f("i",V(iJ));f("n",V(nJ));}};
struct Ob126:Obj{V bufJ;double wJ=NaN;double lpJ=NaN;double phJ=NaN;double fbJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"buf"))return V(bufJ);if(!std::strcmp(k,"w"))return V(wJ);if(!std::strcmp(k,"lp"))return V(lpJ);if(!std::strcmp(k,"ph"))return V(phJ);if(!std::strcmp(k,"fb"))return V(fbJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("buf",V(bufJ));f("w",V(wJ));f("lp",V(lpJ));f("ph",V(phJ));f("fb",V(fbJ));}};
struct Ob129:Obj{V bJ;double iJ=NaN;double nJ=NaN;double fJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"b"))return V(bJ);if(!std::strcmp(k,"i"))return V(iJ);if(!std::strcmp(k,"n"))return V(nJ);if(!std::strcmp(k,"f"))return V(fJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("b",V(bJ));f("i",V(iJ));f("n",V(nJ));f("f",V(fJ));}};
struct Ob139:Obj{double cJ=NaN;double bpmJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"c"))return V(cJ);if(!std::strcmp(k,"bpm"))return V(bpmJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("c",V(cJ));f("bpm",V(bpmJ));}};
struct Ob148:Obj{double dJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"d"))return V(dJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("d",V(dJ));}};
struct Ob163:Obj{double c1J=NaN;double c2J=NaN;double gJ=NaN;double y1J=NaN;double y2J=NaN;V get(const char*k)override{if(!std::strcmp(k,"c1"))return V(c1J);if(!std::strcmp(k,"c2"))return V(c2J);if(!std::strcmp(k,"g"))return V(gJ);if(!std::strcmp(k,"y1"))return V(y1J);if(!std::strcmp(k,"y2"))return V(y2J);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("c1",V(c1J));f("c2",V(c2J));f("g",V(gJ));f("y1",V(y1J));f("y2",V(y2J));}};
struct Ob165:Obj{double sJ=NaN;double aJ=NaN;double initJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"s"))return V(sJ);if(!std::strcmp(k,"a"))return V(aJ);if(!std::strcmp(k,"init"))return V(initJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("s",V(sJ));f("a",V(aJ));f("init",V(initJ));}};
struct Ob167:Obj{double lenJ=NaN;double ageJ=NaN;double stJ=NaN;double actJ=NaN;double panJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"len"))return V(lenJ);if(!std::strcmp(k,"age"))return V(ageJ);if(!std::strcmp(k,"st"))return V(stJ);if(!std::strcmp(k,"act"))return V(actJ);if(!std::strcmp(k,"pan"))return V(panJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("len",V(lenJ));f("age",V(ageJ));f("st",V(stJ));f("act",V(actJ));f("pan",V(panJ));}};
struct Ob169:Obj{double x1J=NaN;double y1J=NaN;V get(const char*k)override{if(!std::strcmp(k,"x1"))return V(x1J);if(!std::strcmp(k,"y1"))return V(y1J);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("x1",V(x1J));f("y1",V(y1J));}};
struct Ob180:Obj{double pJ=NaN;double rJ=NaN;double lenJ=NaN;double ageJ=NaN;double panJ=NaN;V qJ;V get(const char*k)override{if(!std::strcmp(k,"p"))return V(pJ);if(!std::strcmp(k,"r"))return V(rJ);if(!std::strcmp(k,"len"))return V(lenJ);if(!std::strcmp(k,"age"))return V(ageJ);if(!std::strcmp(k,"pan"))return V(panJ);if(!std::strcmp(k,"q"))return V(qJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("p",V(pJ));f("r",V(rJ));f("len",V(lenJ));f("age",V(ageJ));f("pan",V(panJ));f("q",V(qJ));}};
struct Ob193:Obj{V stJ;V vsJ;double iJ=NaN;double tJ=NaN;double pkJ=NaN;double viJ=NaN;double dirJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"st"))return V(stJ);if(!std::strcmp(k,"vs"))return V(vsJ);if(!std::strcmp(k,"i"))return V(iJ);if(!std::strcmp(k,"t"))return V(tJ);if(!std::strcmp(k,"pk"))return V(pkJ);if(!std::strcmp(k,"vi"))return V(viJ);if(!std::strcmp(k,"dir"))return V(dirJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("st",V(stJ));f("vs",V(vsJ));f("i",V(iJ));f("t",V(tJ));f("pk",V(pkJ));f("vi",V(viJ));f("dir",V(dirJ));}};
struct Ob196:Obj{V bJ;double wJ=NaN;double nJ=NaN;double lpJ=NaN;double gJ=NaN;double panJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"b"))return V(bJ);if(!std::strcmp(k,"w"))return V(wJ);if(!std::strcmp(k,"n"))return V(nJ);if(!std::strcmp(k,"lp"))return V(lpJ);if(!std::strcmp(k,"g"))return V(gJ);if(!std::strcmp(k,"pan"))return V(panJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("b",V(bJ));f("w",V(wJ));f("n",V(nJ));f("lp",V(lpJ));f("g",V(gJ));f("pan",V(panJ));}};
struct Ob198:Obj{double uJ=NaN;double bJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"u"))return V(uJ);if(!std::strcmp(k,"b"))return V(bJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("u",V(uJ));f("b",V(bJ));}};
struct Ob199:Obj{double eJ=NaN;double lJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"e"))return V(eJ);if(!std::strcmp(k,"l"))return V(lJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("e",V(eJ));f("l",V(lJ));}};
struct Ob200:Obj{double aJ=NaN;double bJ=NaN;double fJ=NaN;double nJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"a"))return V(aJ);if(!std::strcmp(k,"b"))return V(bJ);if(!std::strcmp(k,"f"))return V(fJ);if(!std::strcmp(k,"n"))return V(nJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("a",V(aJ));f("b",V(bJ));f("f",V(fJ));f("n",V(nJ));}};
struct Ob201:Obj{double eJ=NaN;double lJ=NaN;V fJ;V get(const char*k)override{if(!std::strcmp(k,"e"))return V(eJ);if(!std::strcmp(k,"l"))return V(lJ);if(!std::strcmp(k,"f"))return V(fJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("e",V(eJ));f("l",V(lJ));f("f",V(fJ));}};
struct Ob208:Obj{double axJ=NaN;double shJ=NaN;double curJ=NaN;double qtJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"ax"))return V(axJ);if(!std::strcmp(k,"sh"))return V(shJ);if(!std::strcmp(k,"cur"))return V(curJ);if(!std::strcmp(k,"qt"))return V(qtJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("ax",V(axJ));f("sh",V(shJ));f("cur",V(curJ));f("qt",V(qtJ));}};
struct Ob210:Obj{double posJ=NaN;double sJ=NaN;double gJ=NaN;double onJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"pos"))return V(posJ);if(!std::strcmp(k,"s"))return V(sJ);if(!std::strcmp(k,"g"))return V(gJ);if(!std::strcmp(k,"on"))return V(onJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("pos",V(posJ));f("s",V(sJ));f("g",V(gJ));f("on",V(onJ));}};
struct Ob213:Obj{V lpJ;V hpJ;V satJ;V wowJ;V fltJ;V choJ;V spJ;V rvJ;V rszJ;V rtJ;V rdJ;V revJ;V shmJ;V get(const char*k)override{if(!std::strcmp(k,"lp"))return V(lpJ);if(!std::strcmp(k,"hp"))return V(hpJ);if(!std::strcmp(k,"sat"))return V(satJ);if(!std::strcmp(k,"wow"))return V(wowJ);if(!std::strcmp(k,"flt"))return V(fltJ);if(!std::strcmp(k,"cho"))return V(choJ);if(!std::strcmp(k,"sp"))return V(spJ);if(!std::strcmp(k,"rv"))return V(rvJ);if(!std::strcmp(k,"rsz"))return V(rszJ);if(!std::strcmp(k,"rt"))return V(rtJ);if(!std::strcmp(k,"rd"))return V(rdJ);if(!std::strcmp(k,"rev"))return V(revJ);if(!std::strcmp(k,"shm"))return V(shmJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("lp",V(lpJ));f("hp",V(hpJ));f("sat",V(satJ));f("wow",V(wowJ));f("flt",V(fltJ));f("cho",V(choJ));f("sp",V(spJ));f("rv",V(rvJ));f("rsz",V(rszJ));f("rt",V(rtJ));f("rd",V(rdJ));f("rev",V(revJ));f("shm",V(shmJ));}};
struct Ob227:Obj{V lpJ;V hpJ;V satJ;V wowJ;V fltJ;V choJ;V spJ;V rvJ;V rszJ;V rtJ;V rdJ;V revJ;V shmJ;V get(const char*k)override{if(!std::strcmp(k,"lp"))return V(lpJ);if(!std::strcmp(k,"hp"))return V(hpJ);if(!std::strcmp(k,"sat"))return V(satJ);if(!std::strcmp(k,"wow"))return V(wowJ);if(!std::strcmp(k,"flt"))return V(fltJ);if(!std::strcmp(k,"cho"))return V(choJ);if(!std::strcmp(k,"sp"))return V(spJ);if(!std::strcmp(k,"rv"))return V(rvJ);if(!std::strcmp(k,"rsz"))return V(rszJ);if(!std::strcmp(k,"rt"))return V(rtJ);if(!std::strcmp(k,"rd"))return V(rdJ);if(!std::strcmp(k,"rev"))return V(revJ);if(!std::strcmp(k,"shm"))return V(shmJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("lp",V(lpJ));f("hp",V(hpJ));f("sat",V(satJ));f("wow",V(wowJ));f("flt",V(fltJ));f("cho",V(choJ));f("sp",V(spJ));f("rv",V(rvJ));f("rsz",V(rszJ));f("rt",V(rtJ));f("rd",V(rdJ));f("rev",V(revJ));f("shm",V(shmJ));}};
struct Ob228:Obj{V shJ;double gJ=NaN;double tJ=NaN;double liveJ=NaN;double sideJ=NaN;double lpJ=NaN;double dcJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"sh"))return V(shJ);if(!std::strcmp(k,"g"))return V(gJ);if(!std::strcmp(k,"t"))return V(tJ);if(!std::strcmp(k,"live"))return V(liveJ);if(!std::strcmp(k,"side"))return V(sideJ);if(!std::strcmp(k,"lp"))return V(lpJ);if(!std::strcmp(k,"dc"))return V(dcJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("sh",V(shJ));f("g",V(gJ));f("t",V(tJ));f("live",V(liveJ));f("side",V(sideJ));f("lp",V(lpJ));f("dc",V(dcJ));}};
struct Ob237:Obj{V get(const char*k)override{return V();}void each(const std::function<void(const char*,const V&)>&f)override{}};
struct Ob241:Obj{V cJ;double rJ=NaN;double tJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"c"))return V(cJ);if(!std::strcmp(k,"r"))return V(rJ);if(!std::strcmp(k,"t"))return V(tJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("c",V(cJ));f("r",V(rJ));f("t",V(tJ));}};
struct Ob243:Obj{V cJ;double rJ=NaN;double tJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"c"))return V(cJ);if(!std::strcmp(k,"r"))return V(rJ);if(!std::strcmp(k,"t"))return V(tJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("c",V(cJ));f("r",V(rJ));f("t",V(tJ));}};
struct Ob244:Obj{double oJ=NaN;double sJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"o"))return V(oJ);if(!std::strcmp(k,"s"))return V(sJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("o",V(oJ));f("s",V(sJ));}};
struct Ob245:Obj{double pJ=NaN;double qJ=NaN;double rJ=NaN;double tJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"p"))return V(pJ);if(!std::strcmp(k,"q"))return V(qJ);if(!std::strcmp(k,"r"))return V(rJ);if(!std::strcmp(k,"t"))return V(tJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("p",V(pJ));f("q",V(qJ));f("r",V(rJ));f("t",V(tJ));}};
struct Ob248:Obj{V get(const char*k)override{return V();}void each(const std::function<void(const char*,const V&)>&f)override{}};
struct Ob251:Obj{V LJ;V RJ;double endJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"L"))return V(LJ);if(!std::strcmp(k,"R"))return V(RJ);if(!std::strcmp(k,"end"))return V(endJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("L",V(LJ));f("R",V(RJ));f("end",V(endJ));}};
struct Ob254:Obj{double startJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"start"))return V(startJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("start",V(startJ));}};
struct Ob257:Obj{V loJ;double l2J=NaN;double leJ=NaN;double thJ=NaN;V satJ;V RJ;V bpJ;V get(const char*k)override{if(!std::strcmp(k,"lo"))return V(loJ);if(!std::strcmp(k,"l2"))return V(l2J);if(!std::strcmp(k,"le"))return V(leJ);if(!std::strcmp(k,"th"))return V(thJ);if(!std::strcmp(k,"sat"))return V(satJ);if(!std::strcmp(k,"R"))return V(RJ);if(!std::strcmp(k,"bp"))return V(bpJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("lo",V(loJ));f("l2",V(l2J));f("le",V(leJ));f("th",V(thJ));f("sat",V(satJ));f("R",V(RJ));f("bp",V(bpJ));}};
struct Ob260:Obj{V tJ;V eJ;V shJ;V haJ;V ha2J;V khJ;V ksJ;V get(const char*k)override{if(!std::strcmp(k,"t"))return V(tJ);if(!std::strcmp(k,"e"))return V(eJ);if(!std::strcmp(k,"sh"))return V(shJ);if(!std::strcmp(k,"ha"))return V(haJ);if(!std::strcmp(k,"ha2"))return V(ha2J);if(!std::strcmp(k,"kh"))return V(khJ);if(!std::strcmp(k,"ks"))return V(ksJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("t",V(tJ));f("e",V(eJ));f("sh",V(shJ));f("ha",V(haJ));f("ha2",V(ha2J));f("kh",V(khJ));f("ks",V(ksJ));}};
struct Ob263:Obj{V bJ;double iJ=NaN;double nJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"b"))return V(bJ);if(!std::strcmp(k,"i"))return V(iJ);if(!std::strcmp(k,"n"))return V(nJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("b",V(bJ));f("i",V(iJ));f("n",V(nJ));}};
struct Ob264:Obj{double msJ=NaN;double grJ=NaN;double pkJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"ms"))return V(msJ);if(!std::strcmp(k,"gr"))return V(grJ);if(!std::strcmp(k,"pk"))return V(pkJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("ms",V(msJ));f("gr",V(grJ));f("pk",V(pkJ));}};
struct Ob266:Obj{double pJ=NaN;double aJ=NaN;double nJ=NaN;double rJ=NaN;double panJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"p"))return V(pJ);if(!std::strcmp(k,"a"))return V(aJ);if(!std::strcmp(k,"n"))return V(nJ);if(!std::strcmp(k,"r"))return V(rJ);if(!std::strcmp(k,"pan"))return V(panJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("p",V(pJ));f("a",V(aJ));f("n",V(nJ));f("r",V(rJ));f("pan",V(panJ));}};
struct Ob279:Obj{double onJ=NaN;double sJ=NaN;double lenJ=NaN;double aJ=NaN;double durJ=NaN;double semiJ=NaN;double gJ=NaN;double panJ=NaN;double phJ=NaN;double h1J=NaN;double h2J=NaN;double g1J=NaN;double g2J=NaN;V o1J;V o2J;V get(const char*k)override{if(!std::strcmp(k,"on"))return V(onJ);if(!std::strcmp(k,"s"))return V(sJ);if(!std::strcmp(k,"len"))return V(lenJ);if(!std::strcmp(k,"a"))return V(aJ);if(!std::strcmp(k,"dur"))return V(durJ);if(!std::strcmp(k,"semi"))return V(semiJ);if(!std::strcmp(k,"g"))return V(gJ);if(!std::strcmp(k,"pan"))return V(panJ);if(!std::strcmp(k,"ph"))return V(phJ);if(!std::strcmp(k,"h1"))return V(h1J);if(!std::strcmp(k,"h2"))return V(h2J);if(!std::strcmp(k,"g1"))return V(g1J);if(!std::strcmp(k,"g2"))return V(g2J);if(!std::strcmp(k,"o1"))return V(o1J);if(!std::strcmp(k,"o2"))return V(o2J);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("on",V(onJ));f("s",V(sJ));f("len",V(lenJ));f("a",V(aJ));f("dur",V(durJ));f("semi",V(semiJ));f("g",V(gJ));f("pan",V(panJ));f("ph",V(phJ));f("h1",V(h1J));f("h2",V(h2J));f("g1",V(g1J));f("g2",V(g2J));f("o1",V(o1J));f("o2",V(o2J));}};
struct Ob282:Obj{double sJ=NaN;double lenJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"s"))return V(sJ);if(!std::strcmp(k,"len"))return V(lenJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("s",V(sJ));f("len",V(lenJ));}};
struct Ob285:Obj{double sJ=NaN;double lenJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"s"))return V(sJ);if(!std::strcmp(k,"len"))return V(lenJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("s",V(sJ));f("len",V(lenJ));}};
struct Ob286:Obj{double fJ=NaN;double tJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"f"))return V(fJ);if(!std::strcmp(k,"t"))return V(tJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("f",V(fJ));f("t",V(tJ));}};
struct Ob289:Obj{double onJ=NaN;double sJ=NaN;double ivJ=NaN;double nxJ=NaN;double aJ=NaN;double gJ=NaN;double kJ=NaN;double lenJ=NaN;V grJ;V pJ;V get(const char*k)override{if(!std::strcmp(k,"on"))return V(onJ);if(!std::strcmp(k,"s"))return V(sJ);if(!std::strcmp(k,"iv"))return V(ivJ);if(!std::strcmp(k,"nx"))return V(nxJ);if(!std::strcmp(k,"a"))return V(aJ);if(!std::strcmp(k,"g"))return V(gJ);if(!std::strcmp(k,"k"))return V(kJ);if(!std::strcmp(k,"len"))return V(lenJ);if(!std::strcmp(k,"gr"))return V(grJ);if(!std::strcmp(k,"p"))return V(pJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("on",V(onJ));f("s",V(sJ));f("iv",V(ivJ));f("nx",V(nxJ));f("a",V(aJ));f("g",V(gJ));f("k",V(kJ));f("len",V(lenJ));f("gr",V(grJ));f("p",V(pJ));}};
struct Ob291:Obj{double onJ=NaN;V aJ;V DJ;V t1J;V TJ;V dJ;V panJ;V lpJ;V get(const char*k)override{if(!std::strcmp(k,"on"))return V(onJ);if(!std::strcmp(k,"a"))return V(aJ);if(!std::strcmp(k,"D"))return V(DJ);if(!std::strcmp(k,"t1"))return V(t1J);if(!std::strcmp(k,"T"))return V(TJ);if(!std::strcmp(k,"d"))return V(dJ);if(!std::strcmp(k,"pan"))return V(panJ);if(!std::strcmp(k,"lp"))return V(lpJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("on",V(onJ));f("a",V(aJ));f("D",V(DJ));f("t1",V(t1J));f("T",V(TJ));f("d",V(dJ));f("pan",V(panJ));f("lp",V(lpJ));}};
struct Ob296:Obj{double sJ=NaN;double bJ=NaN;double dJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"s"))return V(sJ);if(!std::strcmp(k,"b"))return V(bJ);if(!std::strcmp(k,"d"))return V(dJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("s",V(sJ));f("b",V(bJ));f("d",V(dJ));}};
struct Ob298:Obj{V uJ;V vJ;V wJ;V xJ;V yJ;V dJ;V get(const char*k)override{if(!std::strcmp(k,"u"))return V(uJ);if(!std::strcmp(k,"v"))return V(vJ);if(!std::strcmp(k,"w"))return V(wJ);if(!std::strcmp(k,"x"))return V(xJ);if(!std::strcmp(k,"y"))return V(yJ);if(!std::strcmp(k,"d"))return V(dJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("u",V(uJ));f("v",V(vJ));f("w",V(wJ));f("x",V(xJ));f("y",V(yJ));f("d",V(dJ));}};
struct Ob300:Obj{V recJ;V get(const char*k)override{if(!std::strcmp(k,"rec"))return V(recJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("rec",V(recJ));}};
struct Ob301:Obj{double exJ=NaN;double bufJ=NaN;V get(const char*k)override{if(!std::strcmp(k,"ex"))return V(exJ);if(!std::strcmp(k,"buf"))return V(bufJ);return V();}void each(const std::function<void(const char*,const V&)>&f)override{f("ex",V(exJ));f("buf",V(bufJ));}};
struct HxGate:ProcBase{double envJ=0;double gJ=0;double holdJ=0;bool openJ=false;double cntJ=0;};
struct HxWarp:ProcBase{double NJ=0;double MJ=0;V bJ;double wJ=0;double curJ=0;double envJ=0;double slowJ=0;double rpJ=0;double rJ=0;double kJ=0;V hdJ;double startedJ=0;double phJ=0;V zJ;V cJ;double crJ=0;double smJ=0;};
struct ZHalf:Obj{V AJ;V BJ;V axJ;V ayJ;V bxJ;V byJ;};
struct HxTube:ProcBase{double xpJ=0;double FpJ=0;double cbJ=0;double envJ=0;double gsJ=0;double firstJ=0;V upJ;V dnJ;};
struct TriBQ:Obj{double b0J=0;double b1J=0;double b2J=0;double a1J=0;double a2J=0;double x1J=0;double x2J=0;double y1J=0;double y2J=0;};
struct TriShift:Obj{V hJ;double phJ=0;double stJ=0;};
struct HxDeity:ProcBase{double srJ=0;double modeJ=0;double nJ=0;double rsJ=0;double NJ=0;double MJ=0;V bJ;V blJ;double wJ=0;V aa1J;V aa2J;V ohJ;double efJ=0;double esJ=0;double epJ=0;double lastJ=0;V onsJ;double PJ=0;double lockJ=0;double lockTJ=0;double dcurJ=0;V fbHJ;V fbLJ;V fbSJ;V apJ;double lfoJ=0;double fbvJ=0;V DJ;double DmJ=0;double dwJ=0;V xoJ;V bdJ;double bdMJ=0;V pstJ;V phiJ;double VJ=0;V svJ;double gphJ=0;V rvJ;V gapJ;V gLJ;V gSJ;V gHJ;};
struct HxClean:ProcBase{double NJ=0;double HJ=0;double KJ=0;V winJ;V inbJ;double iwJ=0;V olaJ;double opJ=0;double hcJ=0;V dlJ;double dwJ=0;V reJ;V imJ;V csJ;V snJ;V PnJ;V PsJ;V minsJ;V curJ;double fcJ=0;V GpJ;V gpJ;V GJ;double seededJ=0;double framesJ=0;double hx1J=0;double hy1J=0;double hx2J=0;double hy2J=0;V hbJ;};
struct XRing:Obj{double abJ=0;double NJ=0;double MJ=0;V bJ;double wJ=0;};
struct XVoice:Obj{V hJ;double phJ=0;double stJ=0;};
struct XFDN:Obj{double srJ=0;V BJ;V bufJ;V wJ;V lpJ;V lenJ;V gJ;V phJ;V oJ;V DAJ;V DGJ;V dbJ;V dlJ;V dwJ;double hcJ=0;double hzJ=0;double dcJ=0;double mdJ=0;double LJ=0;double RJ=0;};
struct XSVF:Obj{double aJ=0;double bJ=0;double a1J=0;double a2J=0;double a3J=0;double lpJ=0;double bpJ=0;};
struct HxChamber:ProcBase{V pvJ;double srJ=0;V fJ;V EJ;V HJ;V PMJ;V PHJ;V x1J;V x2J;V hlJ;V v12J;V v7J;double elpJ=0;V keyJ;double wnJ=0;};
struct HxViolin:ProcBase{double srJ=0;V RJ;double efJ=0;double esJ=0;double epJ=0;double cgJ=0;double swJ=0;double ageJ=0;double lastJ=0;double nJ=0;double phJ=0;double rsJ=0;double nxJ=0;double jitJ=0;};
struct XPV:Obj{double NJ=0;double HJ=0;double hJ=0;V winJ;V inbJ;double ipJ=0;double cntJ=0;V outJ;double opJ=0;V reJ;V imJ;V lphJ;V amJ;V afJ;V smJ;V sfJ;V spJ;V rvJ;V csJ;V snJ;};
struct XDiv:Obj{V f1J;V f2J;double hcJ=0;double hzJ=0;double envJ=0;double eaJ=0;double erJ=0;double hiJ=0;double s1J=0;double s2J=0;double y1J=0;double y2J=0;double slJ=0;double o1J=0;double o2J=0;};
struct XOS:Obj{V uJ;V dJ;};
struct HxAurora:ProcBase{double srJ=0;double sndJ=0;double nJ=0;double rsJ=0;V RJ;V RLJ;V RFJ;V RDJ;V RPJ;V vJ;V fdnJ;V fkeyJ;V aa1J;V aa2J;V lp1J;V svfJ;V ohJ;double efJ=0;double esJ=0;double epJ=0;double envJ=0;double lastJ=0;double onsetJ=0;V onsJ;double PJ=0;double f0J=0;double rf0J=0;double ageJ=0;double tkJ=0;double gageJ=0;double swJ=0;V grJ;V lfoJ;V zJ;V resJ;V frzJ;double frzOnJ=0;double frzLvlJ=0;double quietJ=0;double playedJ=0;V rhJ;V slJ;double burstJ=0;double feJ=0;double fbmJ=0;double phJ=0;double ph2J=0;double phcJ=0;V apJ;double oLJ=0;double oRJ=0;double insJ=0;V x2J;V d2J;V pvJ;V dvJ;V osJ;double uhJ=0;double ucJ=0;V RL2J;V aa3J;V aa4J;V thJ;V tlJ;double pendJ=0;double xgJ=0;V q1J;V q2J;V q3J;V q4J;V q5J;V q6J;double glJ=0;double gRJ=0;};
struct YG:Obj{double LJ=0;double pJ=0;};
struct HxTime:ProcBase{double srJ=0;V RJ;V SJ;V shJ;V rvJ;double dJ=0;double l1J=0;double h1J=0;double l2J=0;double wpJ=0;double fpJ=0;double cpJ=0;double rwJ=0;double rsJ=0;double qJ=0;double lyJ=0;V EJ;double lpcJ=0;double hpcJ=0;double idleJ=0;double fadeJ=0;double jJ=0;double jxJ=0;V JJ;double jrJ=0;};
struct HxRocket:ProcBase{double srJ=0;V RJ;V DLJ;V DRJ;V VJ;double curJ=0;double efJ=0;double esJ=0;double epJ=0;double lastJ=0;double nJ=0;double idleJ=0;double fadeJ=0;double flJ=0;double frJ=0;double dtJ=0;};
struct HxLiquid:ProcBase{double srJ=0;V CJ;V lpJ;V mJ;V mtJ;V tmJ;V spJ;V A1J;V A2J;double rsJ=0;double efJ=0;double esJ=0;double epJ=0;double lastJ=0;double nJ=0;double idleJ=0;double fadeJ=0;double spdJ=0;};
struct HxGolden:ProcBase{double srJ=0;V RJ;V QJ;V shJ;V tdJ;V tgJ;V gnJ;V gtJ;V lpJ;V lcJ;V glJ;V grJ;double lsJ=0;double lzJ=0;double lbJ=0;double idleJ=0;double fadeJ=0;double fbvJ=0;double lastJ=0;double pgJ=0;double nmJ=0;};
struct HxMason:ProcBase{double srJ=0;V UJ;V OJ;V FJ;V DJ;V SJ;V soJ;V sfJ;V sdJ;V ssJ;V rvJ;V bdJ;V dmJ;V cJ;V sJ;V caJ;V saJ;V glJ;V grJ;V lyJ;V vgJ;double efJ=0;double esJ=0;double swJ=0;double seJ=0;double ltJ=0;double idleJ=0;double fadeJ=0;double slpJ=0;double cntJ=0;};
struct HxListen:ProcBase{double srJ=0;double onJ=0;double dNJ=0;V dbJ;double dwJ=0;double dlJ=0;double phJ=0;double hopDJ=0;V tmpJ;V dJ;double NJ=0;V fbJ;double fwJ=0;double hopFJ=0;V reJ;V imJ;V winJ;V rvJ;V csJ;V snJ;V pcJ;double efJ=0;double esJ=0;double epJ=0;double lastOnJ=0;double nJ=0;};
struct HxRec:ProcBase{double onJ=0;V LJ;V RJ;double cntJ=0;double firstJ=0;};
struct ZEar:Obj{double srJ=0;V ohJ;double efJ=0;double esJ=0;double epJ=0;double envJ=0;double nJ=0;double lastJ=0;double onsetJ=0;double f0J=0;double okJ=0;V x2J;V d2J;double kJ=0;};
struct ZSat:Obj{double xJ=0;double FJ=0;};
struct HxComp:ProcBase{double detJ=0;double gfJ=0;double gsJ=0;double hzJ=0;double cJ=0;};
struct HxCone:ProcBase{V chJ;};
struct HxFinish:ProcBase{V cJ;V shJ;V whJ;V apJ;double grJ=0;double dtJ=0;double msJ=0;double pkJ=0;double cnJ=0;};
struct HxGrain:ProcBase{V RJ;V gJ;double accJ=0;double rsJ=0;V aaJ;};
struct HxHarm:ProcBase{V RJ;V earJ;V vJ;V sJ;V lpJ;V hpJ;};
struct HxSac:ProcBase{V RJ;V EJ;V FJ;V fkJ;V VJ;double viJ=0;V segJ;double markJ=0;double flJ=0;double rsJ=0;V upJ;V lpJ;V sLJ;V sRJ;V dvJ;double tAJ=0;double wasJ=0;double dryJ=0;V keepJ;double cnJ=0;V hpJ;};
struct HxField:ProcBase{V RJ;V EJ;V FJ;V fkJ;double rsJ=0;V tlJ;double hiJ=0;double spJ=0;double sgJ=0;V rzJ;double rfJ=0;V tLJ;V tRJ;V sTJ;V sUJ;double lfJ=0;V BJ;double biJ=0;V twJ;double tiJ=0;double tbJ=0;V dlJ;double csJ=0;double caJ=0;double cnJ=0;double spkJ=0;double bncJ=0;double ageJ=0;double rhJ=0;};
struct HxLim:ProcBase{double gJ=0;double sJ=0;};
struct HxShape:ProcBase{V cJ;V stJ;};
struct HxClock:ProcBase{V tplJ;V gapJ;V repsJ;V recJ;double kJ=0;double t0J=0;V avgJ;double exJ=0;double frJ=0;V blJ;double lastJ=0;double nJ=0;};
static bool HxGate_process(HxGate*self,V insJ,V outsJ,V pJ);
static V new_HxGate();
static void HxWarp_coef(HxWarp*self,double rJ);
static double HxWarp_aa(HxWarp*self,double xJ);
static double HxWarp_rd(HxWarp*self,double dJ);
static double HxWarp_align(HxWarp*self,double baseJ,double otherJ,double rJ,double SJ,double WJ);
static bool HxWarp_process(HxWarp*self,V insJ,V outsJ,V PJ);
static V new_HxWarp();
static double ZHalf_a(ZHalf*self,double vJ);
static double ZHalf_b(ZHalf*self,double vJ);
static V new_ZHalf();
static bool HxTube_process(HxTube*self,V insJ,V outsJ,V PJ);
static V new_HxTube();
static void TriBQ_set(TriBQ*self,double typeJ,double fJ,double qJ,double gdbJ,double srJ);
static double TriBQ_run(TriBQ*self,double xJ);
static V new_TriBQ();
static V new_TriShift();
static double HxDeity_rnd(HxDeity*self);
static double HxDeity_rd(HxDeity*self,V bufJ,double MJ,double posJ);
static double HxDeity_ap1(HxDeity*self,V AJ,double xJ,double gJ);
static double HxDeity_tesla(HxDeity*self,double sJ,double amtJ,double timeJ,double mixJ,bool hellJ);
static double HxDeity_newton(HxDeity*self,double sJ,double amtJ,double timeJ,double mixJ,bool hellJ);
static double HxDeity_vshift(HxDeity*self,V SJ,double semiJ,double riJ);
static double HxDeity_god(HxDeity*self,double sJ,double amtJ,double timeJ,double mixJ,bool hellJ);
static bool HxDeity_process(HxDeity*self,V insJ,V outsJ,V PJ);
static V new_HxDeity();
static void HxClean_fft(HxClean*self,V reJ,V imJ,bool invJ);
static void HxClean_frame(HxClean*self,double amtJ);
static bool HxClean_process(HxClean*self,V insJ,V outsJ,V PJ);
static V new_HxClean();
static void XRing_push(XRing*self,double xJ);
static double XRing_rd(XRing*self,V dJ);
static double XRing_at(XRing*self,V pJ);
static void XRing_clear(XRing*self);
static V new_XRing(double nJ);
static double XVoice_run(XVoice*self,V RJ,double semiJ,double srJ);
static V new_XVoice();
static void XFDN_set(XFDN*self,V sizeJ,V t60J,V dampJ,double modJ);
static void XFDN_clear(XFDN*self);
static void XFDN_run(XFDN*self,double xJ);
static V new_XFDN(double srJ);
static void XSVF_set(XSVF*self,double fJ,double qJ,double srJ);
static double XSVF_run(XSVF*self,double xJ);
static V new_XSVF();
static bool HxChamber_process(HxChamber*self,V insJ,V outsJ,V PJ);
static V new_HxChamber();
static double HxViolin_rnd(HxViolin*self);
static bool HxViolin_process(HxViolin*self,V insJ,V outsJ,V PJ);
static V new_HxViolin();
static void XPV_clear(XPV*self);
static void XPV_fft(XPV*self,V reJ,V imJ,bool invJ);
static void XPV_frame(XPV*self,double r1J,double g1J,double r2J,double g2J);
static double XPV_run(XPV*self,double xJ,double r1J,double g1J,double r2J,double g2J);
static V new_XPV(double NJ);
static void XDiv_run(XDiv*self,double xJ);
static V new_XDiv(double srJ);
static double XOS_run(XOS*self,double xJ,double kJ);
static V new_XOS(double srJ);
static double HxAurora_rnd(HxAurora*self);
static double HxAurora_hann(HxAurora*self,double tJ);
static void HxAurora_capFrz(HxAurora*self);
static void HxAurora_fset(HxAurora*self,double sizeJ,double t60J,double dampJ,double modJ);
static void HxAurora_reset(HxAurora*self);
static void HxAurora_track(HxAurora*self);
static void HxAurora_detect(HxAurora*self,double sJ);
static void HxAurora_grains(HxAurora*self,V srcJ,V frzJ);
static double HxAurora_rev(HxAurora*self,double LsJ,double rateJ);
static void HxAurora_step(HxAurora*self,double sndJ,double sJ,double cJ,double mJ,bool holdJ);
static bool HxAurora_process(HxAurora*self,V insJ,V outsJ,V PJ);
static double HxAurora_sat(HxAurora*self,double xJ);
static V new_HxAurora();
static double YG_run(YG*self,V RJ,double rJ);
static V new_YG(double lenJ);
static double HxTime_rnd(HxTime*self);
static V HxTime_era(HxTime*self,double yJ);
static void HxTime_jstart(HxTime*self,V gJ);
static bool HxTime_process(HxTime*self,V insJ,V outsJ,V PJ);
static V new_HxTime();
static bool HxRocket_process(HxRocket*self,V insJ,V outsJ,V PJ);
static V new_HxRocket();
static double HxLiquid_rnd(HxLiquid*self);
static bool HxLiquid_process(HxLiquid*self,V insJ,V outsJ,V PJ);
static V new_HxLiquid();
static void HxGolden_plan(HxGolden*self,double spJ,double szJ,double blJ);
static bool HxGolden_process(HxGolden*self,V insJ,V outsJ,V PJ);
static V new_HxGolden();
static bool HxMason_process(HxMason*self,V insJ,V outsJ,V PJ);
static V new_HxMason();
static void HxListen_fft(HxListen*self);
static V HxListen_yin(HxListen*self);
static void HxListen_chroma(HxListen*self,double tJ);
static bool HxListen_process(HxListen*self,V insJ,V outsJ);
static V new_HxListen();
static void HxRec_flush(HxRec*self,bool endJ);
static bool HxRec_process(HxRec*self,V insJ,V outsJ);
static V new_HxRec();
static void ZEar_run(ZEar*self,double sJ,V RJ);
static void ZEar_track(ZEar*self,V RJ);
static V new_ZEar(double srJ);
static double ZSat_run(ZSat*self,double vJ);
static V new_ZSat();
static bool HxComp_process(HxComp*self,V insJ,V outsJ,V PJ);
static V new_HxComp();
static bool HxCone_process(HxCone*self,V insJ,V outsJ,V PJ);
static V new_HxCone();
static double HxFinish_ap1(HxFinish*self,V AJ,double xJ,double gJ);
static bool HxFinish_process(HxFinish*self,V insJ,V outsJ,V PJ);
static V new_HxFinish();
static double HxGrain_rnd(HxGrain*self);
static bool HxGrain_process(HxGrain*self,V insJ,V outsJ,V PJ);
static V new_HxGrain();
static bool HxHarm_process(HxHarm*self,V insJ,V outsJ,V PJ);
static V new_HxHarm();
static double HxSac_rnd(HxSac*self);
static void HxSac_burnOne(HxSac*self,double sJ,double lenJ,double gJ,double durJ,double semiJ);
static bool HxSac_process(HxSac*self,V insJ,V outsJ,V PJ);
static V new_HxSac();
static double HxField_rnd(HxField*self);
static bool HxField_process(HxField*self,V insJ,V outsJ,V PJ);
static V new_HxField();
static bool HxLim_process(HxLim*self,V insJ,V outsJ,V PJ);
static V new_HxLim();
static V HxShape_mk(HxShape*self);
static bool HxShape_process(HxShape*self,V insJ,V outsJ);
static V new_HxShape(V oJ);
static void HxClock_z(HxClock*self);
static bool HxClock_process(HxClock*self,V insJ,V outsJ);
static V new_HxClock();
static double f_ysoft(double vJ);
static double f_lc(double zJ);
static const double g_LN2=std::log(2.0);
static thread_local V g_AXG=arrOf({V(0.58),V(4.24),V(0.78),V(1.55),V(0.96),V(0.33),V(0.6),V(1.7),V(1.3),V(1.07),V(1.35),V(1.62),V(2.3),V(0.36),V(1.24),V(1.13),V(1.16),V(0.67),V(0.35),V((double)(1)),V(0.92),V(0.58),V(0.62),V(0.36),V((double)(1))});
static thread_local V g_AXI=arrOf({V((double)(0)),V((double)(1)),V((double)(0)),V((double)(0)),V((double)(0)),V((double)(0)),V((double)(0)),V((double)(1)),V((double)(1)),V((double)(1)),V((double)(1)),V((double)(1)),V((double)(1)),V((double)(0)),V((double)(0)),V((double)(0)),V((double)(1)),V((double)(0)),V((double)(1)),V((double)(0)),V((double)(0)),V((double)(0)),V((double)(0)),V((double)(0)),V((double)(1))});
static thread_local V g_SA=arrOf({V(0.05421753),V(0.38308733),V(0.74872094)});
static thread_local V g_SB=arrOf({V(0.19679797),V(0.57313641),V(0.91429371)});
static thread_local V g_SC=arrOf({V(0.07211253),V(0.68901195)});
static thread_local V g_SD=arrOf({V(0.29034984)});
static double f_ysoft(double vJ){return ((vJ>0.9)?(0.9+(0.1*std::tanh(((vJ-0.9)*10.0)))):((vJ<(-0.9))?((-0.9)+(0.1*std::tanh(((vJ+0.9)*10.0)))):vJ));return NaN;}
static double f_lc(double zJ){double aJ=((zJ<0.0)?(-zJ):zJ);
return ((aJ+std::log1p(std::exp(((double)((-2))*aJ))))-g_LN2);return NaN;}
static V new_HxGate(){auto*self=new HxGate();V me_(K::Obj,self);{(self->envJ=0.0);
(self->gJ=1.0);
(self->holdJ=0.0);
(self->openJ=true);
(self->cntJ=0.0);
}return me_;}
static bool HxGate_process(HxGate*self,V insJ,V outsJ,V pJ){V iJ=at(insJ,0);V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V yJ=at(oJ,0);
if(((!tru(iJ))||(!tru(at(iJ,0))))){tfill<float>(yJ,0.0);

return true;}
V xJ=at(iJ,0);double srJ=G().sr;double thrJ=tat<float>(at(pJ,0),0);double onJ=tat<float>(at(pJ,1),0);double aEJ=std::exp(((double)((-1))/(srJ*0.0015)));double rEJ=std::exp(((double)((-1))/(srJ*0.04)));double atJ=(1.0-std::exp(((double)((-1))/(srJ*0.001))));double rlJ=(1.0-std::exp(((double)((-1))/(srJ*0.12))));double hsJ=(srJ*0.06);double tOJ=powj(10.0,(thrJ/20.0));double tCJ=(tOJ*0.5);
{int nJ=0;for(;(nJ<T<float>(xJ)->n);(void)((nJ++))){double aJ=((tat<float>(xJ,nJ)<0.0)?(-tat<float>(xJ,nJ)):tat<float>(xJ,nJ));

(self->envJ=((aJ>self->envJ)?(aJ+((self->envJ-aJ)*aEJ)):(aJ+((self->envJ-aJ)*rEJ))));

if((self->envJ>tOJ)){(self->openJ=true);

(self->holdJ=hsJ);
}else {if((self->envJ<tCJ)){if((self->holdJ>0.0)){(self->holdJ--);
}else {(self->openJ=false);
}
}
}

int tgJ=(((onJ<0.5)||self->openJ)?1:0);

(self->gJ+=(((double)(tgJ)-self->gJ)*(((double)(tgJ)>self->gJ)?atJ:rlJ)));

tset<float>(yJ,nJ,(tat<float>(xJ,nJ)*self->gJ));
}}
{int cJ=1;for(;(cJ<(int)A(oJ)->a.size());(void)((cJ++))){tcopy<float>(at(oJ,cJ),yJ,0);
}}
(self->cntJ+=(double)(T<float>(xJ)->n));
if((self->cntJ>=1920.0)){(self->cntJ=0.0);

(self->post?self->post(V((20.0*std::log10((self->envJ+1e-9))))):(void)0);
}
return true;return false;}
static V new_HxWarp(){auto*self=new HxWarp();V me_(K::Obj,self);{(self->NJ=(double)((int32_t)((uint32_t)1<<(16&31))));
(self->MJ=(self->NJ-1.0));
(self->bJ=mkT<float>(self->NJ));
(self->wJ=0.0);
(self->curJ=0.0);
(self->envJ=0.0);
(self->slowJ=0.0);
(self->rpJ=0.0);
(self->rJ=1.0);
(self->kJ=0.0);
(self->hdJ=arrOf({[&]{auto*q_=new Ob108();V v_(K::Obj,q_);q_->dJ=64.0;q_->ageJ=0.0;q_->lifeJ=0.0;return v_;}(),[&]{auto*q_=new Ob108();V v_(K::Obj,q_);q_->dJ=64.0;q_->ageJ=0.0;q_->lifeJ=0.0;return v_;}()}));
(self->startedJ=0.0);
(self->phJ=0.0);
(self->zJ=arrOf({V((double)(0)),V((double)(0)),V((double)(0)),V((double)(0)),V((double)(0)),V((double)(0)),V((double)(0)),V((double)(0))}));
(self->cJ=arrOf({V((double)(1)),V((double)(0)),V((double)(0)),V((double)(0)),V((double)(0))}));
(self->crJ=0.0);
(self->smJ=(1.0-std::exp(((double)((-1))/(G().sr*0.012)))));
}return me_;}
static void HxWarp_coef(HxWarp*self,double rJ){double fcJ=minj(0.45,(0.47/maxj(1.0,rJ)));
if((std::fabs((fcJ-self->crJ))<0.002)){return;}
(self->crJ=fcJ);
if((fcJ>=0.449)){(self->cJ=arrOf({V((double)(1)),V((double)(0)),V((double)(0)),V((double)(0)),V((double)(0))}));

return;}
double w0J=((2.0*3.141592653589793)*fcJ);double csJ=std::cos(w0J);double alJ=(std::sin(w0J)/(2.0*0.7071));double a0J=(1.0+alJ);
(self->cJ=arrOf({V((((1.0-csJ)/2.0)/a0J)),V(((1.0-csJ)/a0J)),V((((1.0-csJ)/2.0)/a0J)),V((((double)((-2))*csJ)/a0J)),V(((1.0-alJ)/a0J))}));
}
static double HxWarp_aa(HxWarp*self,double xJ){V cJ=self->cJ;
if((num(at(cJ,1))==0.0)){return xJ;}
V zJ=self->zJ;
double yJ=(((((num(at(cJ,0))*xJ)+(num(at(cJ,1))*num(at(zJ,0))))+(num(at(cJ,2))*num(at(zJ,1))))-(num(at(cJ,3))*num(at(zJ,2))))-(num(at(cJ,4))*num(at(zJ,3))));
(slot(zJ,1)=at(zJ,0));
(slot(zJ,0)=V(xJ));
(slot(zJ,3)=at(zJ,2));
(slot(zJ,2)=V(yJ));
double y2J=(((((num(at(cJ,0))*yJ)+(num(at(cJ,1))*num(at(zJ,4))))+(num(at(cJ,2))*num(at(zJ,5))))-(num(at(cJ,3))*num(at(zJ,6))))-(num(at(cJ,4))*num(at(zJ,7))));
(slot(zJ,5)=at(zJ,4));
(slot(zJ,4)=V(yJ));
(slot(zJ,7)=at(zJ,6));
(slot(zJ,6)=V(y2J));
return y2J;return NaN;}
static double HxWarp_rd(HxWarp*self,double dJ){double posJ=(self->wJ-dJ);double iJ=std::floor(posJ);double fJ=(posJ-iJ);double MJ=self->MJ;V bJ=self->bJ;
double y0J=tat<float>(bJ,(i32((iJ-1.0))&i32(MJ)));double y1J=tat<float>(bJ,(i32(iJ)&i32(MJ)));double y2J=tat<float>(bJ,(i32((iJ+1.0))&i32(MJ)));double y3J=tat<float>(bJ,(i32((iJ+2.0))&i32(MJ)));double c1J=(0.5*(y2J-y0J));double c2J=(((y0J-(2.5*y1J))+(2.0*y2J))-(0.5*y3J));double c3J=((0.5*(y3J-y0J))+(1.5*(y1J-y2J)));
return ((((((c3J*fJ)+c2J)*fJ)+c1J)*fJ)+y1J);return NaN;}
static double HxWarp_align(HxWarp*self,double baseJ,double otherJ,double rJ,double SJ,double WJ){V bJ=self->bJ;double MJ=self->MJ;double wJ=self->wJ;
double bestJ=0.0;double bvJ=(double)((-2));
auto corrJ=[&](double dlJ,double stJ)->double{double sJ=0.0;double eaJ=0.0;double ebJ=0.0;
{double kJ=0.0;for(;(kJ<WJ);(void)((kJ+=stJ))){double oJ=roundj((kJ*rJ));double aJ=tat<float>(bJ,(i32(((wJ-dlJ)+oJ))&i32(MJ)));double cJ=tat<float>(bJ,(i32(((wJ-otherJ)+oJ))&i32(MJ)));

(sJ+=(aJ*cJ));

(eaJ+=(aJ*aJ));

(ebJ+=(cJ*cJ));
}}
return (sJ/std::sqrt(((eaJ*ebJ)+1e-12)));return NaN;};
{int ddJ=0;for(;((double)(ddJ)<=SJ);(void)((ddJ+=3))){double vJ=corrJ((baseJ+(double)(ddJ)),3.0);

if((vJ>bvJ)){(bvJ=vJ);

(bestJ=(double)(ddJ));
}
}}
double loJ=maxj(0.0,(bestJ-3.0));double hiJ=minj(SJ,(bestJ+3.0));
{double ddJ=loJ;for(;(ddJ<=hiJ);(void)((ddJ++))){double vJ=corrJ((baseJ+ddJ),1.0);

if((vJ>bvJ)){(bvJ=vJ);

(bestJ=ddJ);
}
}}
return (baseJ+bestJ);return NaN;}
static bool HxWarp_process(HxWarp*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V yJ=at(oJ,0);V iJ=at(insJ,0);V xJ=[&]()->V{V l_=iJ;return tru(l_)?at(iJ,0):l_;}();
if((!tru(xJ))){tfill<float>(yJ,0.0);

return true;}
double MJ=self->MJ;V bJ=self->bJ;double mixJ=tat<float>(at(PJ,0),0);double rampJ=tat<float>(at(PJ,1),0);double fullJ=(tru(at(PJ,2))?tat<float>(at(PJ,2),0):0.0);double srJ=G().sr;V HJ=self->hdJ;
double relJ=((rampJ>0.0)?(1.0-(1.0/(srJ*(0.04+(rampJ*1.6))))):0.0);
{int nJ=0;for(;(nJ<T<float>(xJ)->n);(void)((nJ++))){double sJ=tat<float>(xJ,nJ);

double aJ=((sJ<0.0)?(-sJ):sJ);

(self->envJ=((aJ>self->envJ)?aJ:(self->envJ*0.9993)));

(self->slowJ+=((self->envJ-self->slowJ)*0.0004));

double tgtJ=((T<float>(at(PJ,3))->n>1)?tat<float>(at(PJ,3),nJ):tat<float>(at(PJ,3),0));

double effJ=tgtJ;

if((rampJ>0.0)){if(((self->envJ>((self->slowJ*2.2)+0.004))&&(self->rpJ<0.3))){(self->rpJ=1.0);
}

(self->rpJ*=relJ);

(effJ=(tgtJ*self->rpJ));
}

(self->curJ+=((effJ-self->curJ)*self->smJ));

if(((i32((self->kJ++))&15)==0)){(self->rJ=powj(2.0,(self->curJ/12.0)));

HxWarp_coef(self,self->rJ);
}

[&]{const V&a_=bJ;const int i_=i32(self->wJ);auto r_=HxWarp_aa(self,sJ);tset<float>(a_,i_,r_);return r_;}();

(self->wJ=(double)((i32((self->wJ+1.0))&i32(MJ))));

double rJ=self->rJ;double LJ=roundj((srJ*((rJ>2.1)?0.024:((rJ>1.0)?0.032:((rJ>0.45)?0.046:0.06)))));double WJ=roundj((srJ*0.007));double SJ=roundj((srJ*0.0125));double dminJ=maxj(48.0,(std::ceil((WJ*rJ))+8.0));

double wetJ=0.0;

double ph0J=self->phJ;

(self->phJ+=(1.0/LJ));

if((self->phJ>=1.0)){(self->phJ-=1.0);
}

{int hJ=0;for(;(hJ<2);(void)((hJ++))){V gJ=at(HJ,hJ);double tJ=(tru(hJ)?fmodj((self->phJ+0.5),1.0):self->phJ);double tpJ=(tru(hJ)?fmodj((ph0J+0.5),1.0):ph0J);

if(((((tJ<tpJ)||(!tru(self->startedJ)))||(O<Ob108>(gJ)->dJ<(dminJ*0.5)))||(O<Ob108>(gJ)->dJ>(self->NJ-4.0)))){double baseJ=(dminJ+((rJ>1.0)?(((rJ-1.0)*LJ)*(1.0-tJ)):0.0));

(O<Ob108>(gJ)->dJ=(tru(self->startedJ)?HxWarp_align(self,baseJ,O<Ob108>(at(HJ,(1-hJ)))->dJ,rJ,SJ,WJ):baseJ));

if((hJ==1)){(self->startedJ=1.0);
}
}

double wvJ=std::sin((3.141592653589793*tJ));

[&]{auto o_=wetJ;auto n_=(o_+((HxWarp_rd(self,O<Ob108>(gJ)->dJ)*wvJ)*wvJ));wetJ=n_;return n_;}();

(O<Ob108>(gJ)->dJ+=(1.0-rJ));
}}

double amtJ=(((fullJ>0.5)?1.0:minj(1.0,(std::fabs(self->curJ)*2.0)))*mixJ);

tset<float>(yJ,nJ,((sJ*(1.0-amtJ))+(wetJ*amtJ)));
}}
{int cJ=1;for(;(cJ<(int)A(oJ)->a.size());(void)((cJ++))){tcopy<float>(at(oJ,cJ),yJ,0);
}}
return true;return false;}
static V new_ZHalf(){auto*self=new ZHalf();V me_(K::Obj,self);{(self->AJ=arrOf({V(0.07711507983241622),V(0.4820706250610472),V(0.7968204713315797),V(0.9412514277740471)}));
(self->BJ=arrOf({V(0.2659685265210946),V(0.6651041532634957),V(0.8841015085506159),V(0.9820054141886075)}));
(self->axJ=mkT<double>(4.0));
(self->ayJ=mkT<double>(4.0));
(self->bxJ=mkT<double>(4.0));
(self->byJ=mkT<double>(4.0));
}return me_;}
static double ZHalf_a(ZHalf*self,double vJ){V cJ=self->AJ;V XJ=self->axJ;V YJ=self->ayJ;
{int iJ=0;for(;(iJ<4);(void)((iJ++))){double yJ=(tat<double>(XJ,iJ)+(num(at(cJ,iJ))*(vJ-tat<double>(YJ,iJ))));

tset<double>(XJ,iJ,vJ);

tset<double>(YJ,iJ,yJ);

(vJ=yJ);
}}
return vJ;return NaN;}
static double ZHalf_b(ZHalf*self,double vJ){V cJ=self->BJ;V XJ=self->bxJ;V YJ=self->byJ;
{int iJ=0;for(;(iJ<4);(void)((iJ++))){double yJ=(tat<double>(XJ,iJ)+(num(at(cJ,iJ))*(vJ-tat<double>(YJ,iJ))));

tset<double>(XJ,iJ,vJ);

tset<double>(YJ,iJ,yJ);

(vJ=yJ);
}}
return vJ;return NaN;}
static V new_HxTube(){auto*self=new HxTube();V me_(K::Obj,self);{(self->xpJ=0.0);
(self->FpJ=0.0);
(self->cbJ=0.0);
(self->envJ=0.0);
(self->gsJ=1.0);
(self->firstJ=1.0);
(self->upJ=new_ZHalf());
(self->dnJ=new_ZHalf());
}return me_;}
static bool HxTube_process(HxTube*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V yJ=at(oJ,0);V iJ=at(insJ,0);V xJ=[&]()->V{V l_=iJ;return tru(l_)?at(iJ,0):l_;}();
if((!tru(xJ))){tfill<float>(yJ,0.0);

return true;}
bool hdJ=(tat<float>(at(PJ,0),0)>0.5);double feelJ=tat<float>(at(PJ,1),0);double kJ=maxj(0.05,tat<float>(at(PJ,2),0));double modeJ=tat<float>(at(PJ,3),0);double sagJ=(tat<float>(at(PJ,4),0)*(0.35+(1.3*feelJ)));double biJ=tat<float>(at(PJ,5),0);double blkJ=tat<float>(at(PJ,6),0);double srJ=(G().sr*(double)((hdJ?2:1)));
double leakJ=std::exp(((double)((-1))/(srJ*0.035)));double chgJ=((1.0-std::exp(((double)((-1))/(srJ*0.003))))*blkJ);double eAJ=(1.0-std::exp(((double)((-1))/(srJ*0.006))));double eRJ=(1.0-std::exp(((double)((-1))/(srJ*0.09))));double gRJ=(1.0-std::exp(((double)((-1))/(srJ*(0.07+(0.14*feelJ))))));double gAJ=(1.0-std::exp(((double)((-1))/(srJ*0.012))));
double tbJ=std::tanh((kJ*biJ));V SJ=V(K::Obj,self);
double aqJ=tat<float>(at(PJ,7),0);double arJ=(1.0-aqJ);
auto f0J=[&](double vJ)->double{return ((vJ>=0.0)?std::tanh((kJ*vJ)):((((-aqJ)*(1.0-std::exp(((1.5*kJ)*vJ))))/1.5)+(arJ*std::tanh((kJ*vJ)))));};
auto F0J=[&](double vJ)->double{return ((vJ>=0.0)?(f_lc((kJ*vJ))/kJ):[&]{auto l_=(aqJ*(((-vJ)/1.5)+((std::exp(((1.5*kJ)*vJ))-1.0)/(2.25*kJ))));auto s_=((arJ*f_lc((kJ*vJ)))/kJ);return (l_+s_);}());};
auto f1J=[&](double vJ)->double{return (std::tanh((kJ*(vJ+biJ)))-tbJ);};
auto F1J=[&](double vJ)->double{return [&]{auto l_=(f_lc((kJ*(vJ+biJ)))/kJ);auto s_=(tbJ*vJ);return (l_-s_);}();};
auto oneJ=[&](double vJ)->double{double outJ=NaN;
if((modeJ<0.5)){(vJ-=O<HxTube>(SJ)->cbJ);

double FJ=F0J(vJ);double dJ=(vJ-O<HxTube>(SJ)->xpJ);

(outJ=(tru(O<HxTube>(SJ)->firstJ)?f0J(vJ):(((dJ>0.00001)||(dJ<(-0.00001)))?((FJ-O<HxTube>(SJ)->FpJ)/dJ):f0J((0.5*(vJ+O<HxTube>(SJ)->xpJ))))));

if((vJ>0.0)){(O<HxTube>(SJ)->cbJ+=(vJ*chgJ));
}

(O<HxTube>(SJ)->cbJ*=leakJ);

(O<HxTube>(SJ)->FpJ=F0J(vJ));

(O<HxTube>(SJ)->xpJ=vJ);

(O<HxTube>(SJ)->firstJ=0.0);

return outJ;}
double gJ=O<HxTube>(SJ)->gsJ;
(vJ=(vJ/gJ));
double FJ=F1J(vJ);double dJ=(vJ-O<HxTube>(SJ)->xpJ);
(outJ=((tru(O<HxTube>(SJ)->firstJ)?f1J(vJ):(((dJ>0.00001)||(dJ<(-0.00001)))?((FJ-O<HxTube>(SJ)->FpJ)/dJ):f1J((0.5*(vJ+O<HxTube>(SJ)->xpJ)))))*gJ));
double aJ=((outJ<0.0)?(-outJ):outJ);
(O<HxTube>(SJ)->envJ+=((aJ-O<HxTube>(SJ)->envJ)*((aJ>O<HxTube>(SJ)->envJ)?eAJ:eRJ)));
double tgJ=(1.0/(1.0+((sagJ*0.9)*O<HxTube>(SJ)->envJ)));
(O<HxTube>(SJ)->gsJ+=((tgJ-O<HxTube>(SJ)->gsJ)*((tgJ<O<HxTube>(SJ)->gsJ)?gAJ:gRJ)));
(O<HxTube>(SJ)->FpJ=FJ);
(O<HxTube>(SJ)->xpJ=vJ);
(O<HxTube>(SJ)->firstJ=0.0);
return outJ;return NaN;};
if(hdJ){V UJ=self->upJ;V DJ=self->dnJ;

{int nJ=0;for(;(nJ<T<float>(xJ)->n);(void)((nJ++))){double vJ=tat<float>(xJ,nJ);double eJ=oneJ(ZHalf_a(O<ZHalf>(UJ),vJ));double qJ=oneJ(ZHalf_b(O<ZHalf>(UJ),vJ));

[&]{const V&a_=yJ;const int i_=nJ;auto r_=(0.5*[&]{auto l_=ZHalf_b(O<ZHalf>(DJ),eJ);auto s_=ZHalf_a(O<ZHalf>(DJ),qJ);return (l_+s_);}());tset<float>(a_,i_,r_);return r_;}();
}}
}else {{int nJ=0;for(;(nJ<T<float>(xJ)->n);(void)((nJ++))){[&]{const V&a_=yJ;const int i_=nJ;auto r_=oneJ(tat<float>(xJ,nJ));tset<float>(a_,i_,r_);return r_;}();
}}
}
{int cJ=1;for(;(cJ<(int)A(oJ)->a.size());(void)((cJ++))){tcopy<float>(at(oJ,cJ),yJ,0);
}}
return true;return false;}
static V new_TriBQ(){auto*self=new TriBQ();V me_(K::Obj,self);{(self->b0J=1.0);
(self->b1J=0.0);
(self->b2J=0.0);
(self->a1J=0.0);
(self->a2J=0.0);
(self->x1J=0.0);
(self->x2J=0.0);
(self->y1J=0.0);
(self->y2J=0.0);
}return me_;}
static void TriBQ_set(TriBQ*self,double typeJ,double fJ,double qJ,double gdbJ,double srJ){double wJ=(((2.0*3.141592653589793)*minj(fJ,(srJ*0.45)))/srJ);double cJ=std::cos(wJ);double sJ=std::sin(wJ);double alJ=(sJ/(2.0*qJ));double AJ=powj(10.0,([&]()->double{auto l_=gdbJ;return tru(l_)?l_:0.0;}()/40.0));
double b0J=NaN;double b1J=NaN;double b2J=NaN;double a0J=NaN;double a1J=NaN;double a2J=NaN;
if((typeJ==0.0)){(b0J=((1.0-cJ)/2.0));

(b1J=(1.0-cJ));

(b2J=((1.0-cJ)/2.0));

(a0J=(1.0+alJ));

(a1J=((double)((-2))*cJ));

(a2J=(1.0-alJ));
}else {if((typeJ==1.0)){(b0J=((1.0+cJ)/2.0));

(b1J=(-(1.0+cJ)));

(b2J=((1.0+cJ)/2.0));

(a0J=(1.0+alJ));

(a1J=((double)((-2))*cJ));

(a2J=(1.0-alJ));
}else {(b0J=(1.0+(alJ*AJ)));

(b1J=((double)((-2))*cJ));

(b2J=(1.0-(alJ*AJ)));

(a0J=(1.0+(alJ/AJ)));

(a1J=((double)((-2))*cJ));

(a2J=(1.0-(alJ/AJ)));
}
}
(self->b0J=(b0J/a0J));
(self->b1J=(b1J/a0J));
(self->b2J=(b2J/a0J));
(self->a1J=(a1J/a0J));
(self->a2J=(a2J/a0J));
}
static double TriBQ_run(TriBQ*self,double xJ){double yJ=(((((self->b0J*xJ)+(self->b1J*self->x1J))+(self->b2J*self->x2J))-(self->a1J*self->y1J))-(self->a2J*self->y2J));
(self->x2J=self->x1J);
(self->x1J=xJ);
(self->y2J=self->y1J);
(self->y1J=yJ);
return yJ;return NaN;}
static V new_TriShift(){auto*self=new TriShift();V me_(K::Obj,self);{(self->hJ=arrOf({[&]{auto*q_=new Ob117();V v_(K::Obj,q_);q_->dJ=64.0;return v_;}(),[&]{auto*q_=new Ob117();V v_(K::Obj,q_);q_->dJ=64.0;return v_;}()}));
(self->phJ=0.0);
(self->stJ=0.0);
}return me_;}
static V new_HxDeity(){auto*self=new HxDeity();V me_(K::Obj,self);{double srJ=G().sr;
(self->srJ=srJ);
(self->modeJ=(double)((-1)));
(self->nJ=0.0);
(self->rsJ=987654321.0);
(self->NJ=(double)((int32_t)((uint32_t)1<<(18&31))));
(self->MJ=(self->NJ-1.0));
(self->bJ=mkT<float>(self->NJ));
(self->blJ=mkT<float>(self->NJ));
(self->wJ=0.0);
(self->aa1J=new_TriBQ());
(self->aa2J=new_TriBQ());
TriBQ_set(O<TriBQ>(self->aa1J),0.0,(srJ/8.0),0.707,0.0,srJ);
TriBQ_set(O<TriBQ>(self->aa2J),0.0,(srJ/8.0),0.707,0.0,srJ);
(self->ohJ=new_TriBQ());
TriBQ_set(O<TriBQ>(self->ohJ),1.0,1800.0,0.7,0.0,srJ);
(self->efJ=0.0);
(self->esJ=0.0);
(self->epJ=0.0);
(self->lastJ=(double)((-1000000000)));
(self->onsJ=mkArr());
(self->PJ=0.5);
(self->lockJ=0.0);
(self->lockTJ=0.0);
(self->dcurJ=(srJ*0.375));
(self->fbHJ=new_TriBQ());
(self->fbLJ=new_TriBQ());
(self->fbSJ=new_TriBQ());
(self->apJ=arrOf({[&]{auto*q_=new Ob121();V v_(K::Obj,q_);q_->bJ=mkT<float>(2048.0);q_->iJ=0.0;q_->nJ=roundj((srJ*0.0071));return v_;}(),[&]{auto*q_=new Ob121();V v_(K::Obj,q_);q_->bJ=mkT<float>(4096.0);q_->iJ=0.0;q_->nJ=roundj((srJ*0.0233));return v_;}()}));
(self->lfoJ=0.0);
(self->fbvJ=0.0);
(self->DJ=mkT<float>((double)((int32_t)((uint32_t)1<<(18&31)))));
(self->DmJ=(double)((T<float>(self->DJ)->n-1)));
(self->dwJ=0.0);
(self->xoJ=arrOf({new_TriBQ(),new_TriBQ(),new_TriBQ(),new_TriBQ()}));
eachA(arrOf({V((double)(180)),V((double)(450)),V((double)(1100)),V((double)(2700))}),[&](const auto&p0_,const auto&p1_){double fJ=num(V(p0_));double iJ=num(V(p1_));{TriBQ_set(O<TriBQ>(at(self->xoJ,i32(iJ))),0.0,fJ,0.707,0.0,srJ);}});
(self->bdJ=mkArr());
{int kJ=0;for(;(kJ<5);(void)((kJ++))){A(self->bdJ)->a.push_back([&]{auto*q_=new Ob126();V v_(K::Obj,q_);q_->bufJ=mkT<float>((double)((int32_t)((uint32_t)1<<(17&31))));q_->wJ=0.0;q_->lpJ=0.0;q_->phJ=((double)(kJ)*1.3);q_->fbJ=0.0;return v_;}());
}}
(self->bdMJ=(double)(((int32_t)((uint32_t)1<<(17&31))-1)));
(self->pstJ=new_TriBQ());
TriBQ_set(O<TriBQ>(self->pstJ),0.0,7500.0,0.6,0.0,srJ);
(self->phiJ=new_TriBQ());
TriBQ_set(O<TriBQ>(self->phiJ),1.0,60.0,0.7,0.0,srJ);
(self->VJ=4.0);
(self->svJ=mkArr());
{int vJ=0;for(;((double)(vJ)<self->VJ);(void)((vJ++))){A(self->svJ)->a.push_back(new_TriShift());
}}
(self->gphJ=0.0);
(self->rvJ=arrOf({[&]{auto*q_=new Ob129();V v_(K::Obj,q_);q_->bJ=mkT<float>(8192.0);q_->iJ=0.0;q_->nJ=roundj((srJ*0.0297));q_->fJ=0.0;return v_;}(),[&]{auto*q_=new Ob129();V v_(K::Obj,q_);q_->bJ=mkT<float>(8192.0);q_->iJ=0.0;q_->nJ=roundj((srJ*0.0371));q_->fJ=0.0;return v_;}(),[&]{auto*q_=new Ob129();V v_(K::Obj,q_);q_->bJ=mkT<float>(8192.0);q_->iJ=0.0;q_->nJ=roundj((srJ*0.0411));q_->fJ=0.0;return v_;}(),[&]{auto*q_=new Ob129();V v_(K::Obj,q_);q_->bJ=mkT<float>(8192.0);q_->iJ=0.0;q_->nJ=roundj((srJ*0.0437));q_->fJ=0.0;return v_;}()}));
(self->gapJ=arrOf({[&]{auto*q_=new Ob121();V v_(K::Obj,q_);q_->bJ=mkT<float>(2048.0);q_->iJ=0.0;q_->nJ=roundj((srJ*0.005));return v_;}(),[&]{auto*q_=new Ob121();V v_(K::Obj,q_);q_->bJ=mkT<float>(2048.0);q_->iJ=0.0;q_->nJ=roundj((srJ*0.0017));return v_;}()}));
(self->gLJ=new_TriBQ());
(self->gSJ=new_TriBQ());
(self->gHJ=new_TriBQ());
(self->onmsg=[=](const V&)mutable->V{return V();},V());
}return me_;}
static double HxDeity_rnd(HxDeity*self){double xJ=self->rsJ;
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(13&31)));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^i32((double)((uint32_t)i32(xJ)>>(17&31))));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(5&31)));xJ=(double)(n_);return n_;}();
(self->rsJ=(double)((uint32_t)i32(xJ)>>(0&31)));
return (self->rsJ/4294967296.0);return NaN;}
static double HxDeity_rd(HxDeity*self,V bufJ,double MJ,double posJ){double iJ=std::floor(posJ);double fJ=(posJ-iJ);double y0J=tat<float>(bufJ,(i32((iJ-1.0))&i32(MJ)));double y1J=tat<float>(bufJ,(i32(iJ)&i32(MJ)));double y2J=tat<float>(bufJ,(i32((iJ+1.0))&i32(MJ)));double y3J=tat<float>(bufJ,(i32((iJ+2.0))&i32(MJ)));
return (y1J+((0.5*fJ)*((y2J-y0J)+(fJ*(((((2.0*y0J)-(5.0*y1J))+(4.0*y2J))-y3J)+(fJ*(((3.0*(y1J-y2J))+y3J)-y0J)))))));return NaN;}
static double HxDeity_ap1(HxDeity*self,V AJ,double xJ,double gJ){double oJ=tat<float>(O<Ob121>(AJ)->bJ,i32(O<Ob121>(AJ)->iJ));
double yJ=(((-gJ)*xJ)+oJ);
tset<float>(O<Ob121>(AJ)->bJ,i32(O<Ob121>(AJ)->iJ),(xJ+(gJ*yJ)));
(O<Ob121>(AJ)->iJ=fmodj((O<Ob121>(AJ)->iJ+1.0),O<Ob121>(AJ)->nJ));
return yJ;return NaN;}
static double HxDeity_tesla(HxDeity*self,double sJ,double amtJ,double timeJ,double mixJ,bool hellJ){double srJ=self->srJ;double tJ=(self->nJ/srJ);
double hpJ=TriBQ_run(O<TriBQ>(self->ohJ),sJ);double aJ=((hpJ<0.0)?(-hpJ):hpJ);
(self->efJ+=((aJ-self->efJ)*((aJ>self->efJ)?0.5:0.004)));
(self->esJ+=((self->efJ-self->esJ)*0.00035));
double riseJ=(self->efJ-self->epJ);
(self->epJ=self->efJ);
if(((((self->efJ>(self->esJ*1.35))&&(self->efJ>0.002))&&(riseJ>0.0))&&((tJ-self->lastJ)>0.09))){if((self->lastJ>0.0)){double ioiJ=(tJ-self->lastJ);

if((ioiJ<2.2)){A(self->onsJ)->a.push_back(V(ioiJ));

if(((int)A(self->onsJ)->a.size()>8)){shift(self->onsJ);
}
}
}

(self->lastJ=tJ);

if(((int)A(self->onsJ)->a.size()>=3)){V cJ=sortA(mapA(self->onsJ,[&](const auto&p0_,const auto&p1_)->double{double vJ=num(V(p0_));{double pJ=vJ;
while((pJ<0.33)){(pJ*=2.0);
}
while((pJ>=0.8)){(pJ/=2.0);
}
return pJ;return NaN;}}),[&](const auto&p0_,const auto&p1_)->double{double xJ=num(V(p0_));double yJ=num(V(p1_));{return (xJ-yJ);}});double PJ=num(at(cJ,((int)A(cJ)->a.size()>>(1&31))));

int okJ=0;

{V z_(cJ);for(int y_=0;y_<len(z_);y_++){double vJ=num(at(z_,y_));{if((std::fabs((vJ-PJ))<(PJ*0.07))){(okJ++);
}
}}}

double LJ=((double)(okJ)/(double)((int)A(cJ)->a.size()));

(self->PJ+=((PJ-self->PJ)*0.5));

(self->lockJ+=((LJ-self->lockJ)*0.35));
}
}
if(((tJ-self->lastJ)>(2.5*self->PJ))){(self->lockJ*=std::exp(((double)((-1))/(srJ*2.5))));
}
V subsJ=(hellJ?arrOf({V(0.25),V(0.5),V(0.75),V((double)(1))}):arrOf({V(0.5),V(0.75),V((double)(1)),V(1.5)}));double subJ=num(at(subsJ,i32(minj(3.0,std::floor((timeJ*4.0))))));double tgtJ=(minj(3.8,(self->PJ*subJ))*srJ);
(self->dcurJ+=((tgtJ-self->dcurJ)*0.0001));
(self->lfoJ+=(((2.0*3.141592653589793)*0.23)/srJ));
double mdJ=(hellJ?0.0:((std::sin(self->lfoJ)*srJ)*0.0016));
double echoJ=HxDeity_rd(self,self->DJ,self->DmJ,((self->dwJ-self->dcurJ)-mdJ));
double lkJ=self->lockJ;double fbJ=minj((hellJ?0.82:0.94),((0.22+((0.25+(0.5*amtJ))*lkJ))+(0.15*amtJ)));
double fJ=echoJ;
if(((i32(self->nJ)&127)==0)){if(hellJ){TriBQ_set(O<TriBQ>(self->fbHJ),1.0,90.0,0.7,0.0,srJ);

TriBQ_set(O<TriBQ>(self->fbLJ),0.0,6000.0,0.7,0.0,srJ);

TriBQ_set(O<TriBQ>(self->fbSJ),2.0,90.0,0.8,(6.0*lkJ),srJ);
}else {TriBQ_set(O<TriBQ>(self->fbHJ),1.0,180.0,0.7,0.0,srJ);

TriBQ_set(O<TriBQ>(self->fbLJ),0.0,(4200.0-(1700.0*lkJ)),0.6,0.0,srJ);
}
}
(fJ=TriBQ_run(O<TriBQ>(self->fbLJ),TriBQ_run(O<TriBQ>(self->fbHJ),fJ)));
if(hellJ){(fJ=TriBQ_run(O<TriBQ>(self->fbSJ),fJ));

double gJ=(1.6+(2.4*lkJ));

(fJ=((std::tanh((fJ*gJ))/gJ)*1.05));
}else {(fJ=HxDeity_ap1(self,at(self->apJ,0),fJ,0.5));

(fJ=HxDeity_ap1(self,at(self->apJ,1),fJ,0.45));
}
tset<float>(self->DJ,i32(self->dwJ),(sJ+(fJ*fbJ)));
(self->dwJ=(double)((i32((self->dwJ+1.0))&i32(self->DmJ))));
double wetJ=((echoJ*(hellJ?1.1:0.95))*powj(((1.0-fbJ)/0.78),0.75));
double outJ=(sJ+((wetJ*mixJ)*(0.8+(0.5*lkJ))));
if(hellJ){double gJ=1.3;

(outJ=(std::tanh((outJ*gJ))/std::tanh(gJ)));
}
if(((i32(self->nJ)&2047)==0)){(self->post?self->post([&]{auto*q_=new Ob139();V v_(K::Obj,q_);q_->cJ=lkJ;q_->bpmJ=roundj((60.0/self->PJ));return v_;}()):(void)0);
}
return outJ;return NaN;}
static double HxDeity_newton(HxDeity*self,double sJ,double amtJ,double timeJ,double mixJ,bool hellJ){double srJ=self->srJ;V xoJ=self->xoJ;V bdJ=self->bdJ;double MJ=self->bdMJ;
double b1J=TriBQ_run(O<TriBQ>(at(xoJ,0)),sJ);double r1J=(sJ-b1J);double b2J=TriBQ_run(O<TriBQ>(at(xoJ,1)),r1J);double r2J=(r1J-b2J);double b3J=TriBQ_run(O<TriBQ>(at(xoJ,2)),r2J);double r3J=(r2J-b3J);double b4J=TriBQ_run(O<TriBQ>(at(xoJ,3)),r3J);double b5J=(r3J-b4J);V BJ=arrOf({V(b1J),V(b2J),V(b3J),V(b4J),V(b5J)});
double outJ=NaN;
if((!hellJ)){double stepJ=((0.03+(timeJ*0.15))*srJ);double fbJ=(0.2+(amtJ*0.62));

double wetJ=0.0;

{int kJ=0;for(;(kJ<5);(void)((kJ++))){V DJ=at(bdJ,kJ);

(O<Ob126>(DJ)->phJ+=(((2.0*3.141592653589793)*(0.11+(0.07*(double)(kJ))))/srJ));

double dlJ=(((0.02*srJ)+(stepJ*(double)(kJ)))+((std::sin(O<Ob126>(DJ)->phJ)*srJ)*0.0012));

double eJ=HxDeity_rd(self,O<Ob126>(DJ)->bufJ,MJ,(O<Ob126>(DJ)->wJ-dlJ));

(O<Ob126>(DJ)->lpJ+=((eJ-O<Ob126>(DJ)->lpJ)*((kJ<2)?0.5:0.35)));

tset<float>(O<Ob126>(DJ)->bufJ,i32(O<Ob126>(DJ)->wJ),(num(at(BJ,kJ))+(O<Ob126>(DJ)->lpJ*fbJ)));

(O<Ob126>(DJ)->wJ=(double)((i32((O<Ob126>(DJ)->wJ+1.0))&i32(MJ))));

(wetJ+=(eJ*((kJ==0)?0.8:1.0)));
}}

(outJ=(sJ+((((wetJ*mixJ)*0.95)*powj(((1.0-fbJ)/0.8),0.6))*0.8)));
}else {double gJ=(1.0+(amtJ*28.0));V dgJ=arrOf({V(0.45),V(0.9),V((double)(1)),V(0.85),V(0.6)});V lvJ=arrOf({V(1.25),V((double)(1)),V((double)(1)),V(0.85),V(0.55)});double stJ=((timeJ*0.006)*srJ);

double wetJ=0.0;

{int kJ=0;for(;(kJ<5);(void)((kJ++))){V DJ=at(bdJ,kJ);double gkJ=(gJ*num(at(dgJ,kJ)));double yJ=(std::tanh((num(at(BJ,kJ))*gkJ))/std::tanh(minj(gkJ,3.0)));

double oJ=yJ;

if((stJ>1.0)){tset<float>(O<Ob126>(DJ)->bufJ,i32(O<Ob126>(DJ)->wJ),yJ);

(oJ=HxDeity_rd(self,O<Ob126>(DJ)->bufJ,MJ,((O<Ob126>(DJ)->wJ-1.0)-((stJ*(double)(kJ))/4.0))));

(O<Ob126>(DJ)->wJ=(double)((i32((O<Ob126>(DJ)->wJ+1.0))&i32(MJ))));
}

(wetJ+=(oJ*num(at(lvJ,kJ))));
}}

(wetJ=(TriBQ_run(O<TriBQ>(self->pstJ),TriBQ_run(O<TriBQ>(self->phiJ),wetJ))*0.24));

(outJ=((sJ*(1.0-mixJ))+(wetJ*mixJ)));
}
return outJ;return NaN;}
static double HxDeity_vshift(HxDeity*self,V SJ,double semiJ,double riJ){double srJ=self->srJ;double rJ=powj(2.0,(semiJ/12.0));double LJ=roundj((srJ*((rJ>2.0)?0.028:((rJ>1.0)?0.036:((rJ>0.5)?0.05:0.065)))));double WJ=roundj((srJ*0.006));double dminJ=maxj(48.0,(std::ceil((WJ*rJ))+8.0));double SxJ=roundj((srJ*0.012));
double ph0J=O<TriShift>(SJ)->phJ;
(O<TriShift>(SJ)->phJ+=(1.0/LJ));
if((O<TriShift>(SJ)->phJ>=1.0)){(O<TriShift>(SJ)->phJ-=1.0);
}
double outJ=0.0;
V bufJ=((rJ>2.0)?self->blJ:self->bJ);double MJ=self->MJ;double wJ=self->wJ;
{int hhJ=0;for(;(hhJ<2);(void)((hhJ++))){V gJ=at(O<TriShift>(SJ)->hJ,hhJ);double tJ=(tru(hhJ)?fmodj((O<TriShift>(SJ)->phJ+0.5),1.0):O<TriShift>(SJ)->phJ);double tpJ=(tru(hhJ)?fmodj((ph0J+0.5),1.0):ph0J);

if(((((tJ<tpJ)||(!tru(O<TriShift>(SJ)->stJ)))||(O<Ob117>(gJ)->dJ<(dminJ*0.5)))||(O<Ob117>(gJ)->dJ>(self->NJ-8.0)))){double baseJ=(dminJ+((rJ>1.0)?(((rJ-1.0)*LJ)*(1.0-tJ)):0.0));

if(tru(O<TriShift>(SJ)->stJ)){double oJ=O<Ob117>(at(O<TriShift>(SJ)->hJ,(1-hhJ)))->dJ;

int bestJ=0;double bvJ=(double)((-2));

{int ddJ=0;for(;((double)(ddJ)<=SxJ);(void)((ddJ+=4))){double smJ=0.0;double eaJ=0.0;double ebJ=0.0;

{int kJ=0;for(;((double)(kJ)<WJ);(void)((kJ+=4))){double qJ=roundj(((double)(kJ)*rJ));double aaJ=tat<float>(bufJ,(i32((((wJ-baseJ)-(double)(ddJ))+qJ))&i32(MJ)));double ccJ=tat<float>(bufJ,(i32(((wJ-oJ)+qJ))&i32(MJ)));

(smJ+=(aaJ*ccJ));

(eaJ+=(aaJ*aaJ));

(ebJ+=(ccJ*ccJ));
}}

double vJ=(smJ/std::sqrt(((eaJ*ebJ)+1e-12)));

if((vJ>bvJ)){(bvJ=vJ);

(bestJ=ddJ);
}
}}

(O<Ob117>(gJ)->dJ=(baseJ+(double)(bestJ)));
}else {(O<Ob117>(gJ)->dJ=baseJ);
}

if((hhJ==1)){(O<TriShift>(SJ)->stJ=1.0);
}
}

double wvJ=std::sin((3.141592653589793*tJ));

[&]{auto o_=outJ;auto n_=(o_+((HxDeity_rd(self,bufJ,MJ,(wJ-O<Ob117>(gJ)->dJ))*wvJ)*wvJ));outJ=n_;return n_;}();

(O<Ob117>(gJ)->dJ+=(1.0-rJ));
}}
return outJ;return NaN;}
static double HxDeity_god(HxDeity*self,double sJ,double amtJ,double timeJ,double mixJ,bool hellJ){double srJ=self->srJ;double VJ=self->VJ;double cycJ=(3.0+(timeJ*12.0));int dirJ=(hellJ?(-1):1);
(self->gphJ+=((double)(dirJ)/(cycJ*srJ)));
if((self->gphJ>=1.0)){(self->gphJ-=1.0);
}
if((self->gphJ<0.0)){(self->gphJ+=1.0);
}
int cJ=(hellJ?(-9):7);int sgJ=7;
double cloudJ=0.0;
{int vJ=0;for(;((double)(vJ)<VJ);(void)((vJ++))){double uJ=fmodj((self->gphJ+((double)(vJ)/VJ)),1.0);double semiJ=(((12.0*VJ)*uJ)-((12.0*VJ)/2.0));double wgtJ=std::exp((-powj(((semiJ-(double)(cJ))/(double)(sgJ)),2.0)));

if((wgtJ<0.004)){continue;}

[&]{auto o_=cloudJ;auto n_=(o_+(HxDeity_vshift(self,at(self->svJ,vJ),semiJ,(double)(vJ))*wgtJ));cloudJ=n_;return n_;}();
}}
if(((i32(self->nJ)&127)==0)){if(hellJ){TriBQ_set(O<TriBQ>(self->gLJ),0.0,3200.0,0.7,0.0,srJ);

TriBQ_set(O<TriBQ>(self->gSJ),2.0,80.0,0.8,6.0,srJ);

TriBQ_set(O<TriBQ>(self->gHJ),1.0,45.0,0.7,0.0,srJ);
}else {TriBQ_set(O<TriBQ>(self->gLJ),0.0,9000.0,0.6,0.0,srJ);

TriBQ_set(O<TriBQ>(self->gSJ),2.0,5000.0,0.7,2.5,srJ);

TriBQ_set(O<TriBQ>(self->gHJ),1.0,180.0,0.7,0.0,srJ);
}
}
double xJ=TriBQ_run(O<TriBQ>(self->gHJ),TriBQ_run(O<TriBQ>(self->gLJ),cloudJ));
(xJ=TriBQ_run(O<TriBQ>(self->gSJ),xJ));
V RJ=self->rvJ;double fbkJ=(hellJ?(0.55+(0.2*amtJ)):(0.78+(0.17*amtJ)));
double rsJ=0.0;
double inpJ=[&]{V a0_=at(self->gapJ,1);double a1_=HxDeity_ap1(self,at(self->gapJ,0),xJ,0.6);double a2_=0.6;return HxDeity_ap1(self,std::move(a0_),a1_,a2_);}();
{V z_(RJ);for(int y_=0;y_<len(z_);y_++){V CJ=at(z_,y_);{double oJ=tat<float>(O<Ob129>(CJ)->bJ,i32(O<Ob129>(CJ)->iJ));

(O<Ob129>(CJ)->fJ+=((oJ-O<Ob129>(CJ)->fJ)*(hellJ?0.5:0.3)));

tset<float>(O<Ob129>(CJ)->bJ,i32(O<Ob129>(CJ)->iJ),(inpJ+(O<Ob129>(CJ)->fJ*fbkJ)));

(O<Ob129>(CJ)->iJ=fmodj((O<Ob129>(CJ)->iJ+1.0),O<Ob129>(CJ)->nJ));

(rsJ+=oJ);
}}}
double wetJ=(hellJ?((xJ*0.9)+(rsJ*0.12)):((xJ*0.55)+(rsJ*0.22)));
if(hellJ){double gJ=(2.2+(2.0*amtJ));

(wetJ=((std::tanh((wetJ*gJ))/std::tanh(gJ))*0.58));
}
return (sJ+((wetJ*mixJ)*(0.8+(0.5*amtJ))));return NaN;}
static bool HxDeity_process(HxDeity*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V yJ=at(oJ,0);V i0J=at(insJ,0);V xJ=[&]()->V{V l_=i0J;return tru(l_)?at(i0J,0):l_;}();
if((!tru(xJ))){tfill<float>(yJ,0.0);

return true;}
double modeJ=minj(2.0,maxj(0.0,roundj(tat<float>(at(PJ,0),0))));double amtJ=tat<float>(at(PJ,1),0);double timeJ=tat<float>(at(PJ,2),0);double mixJ=tat<float>(at(PJ,3),0);bool hellJ=(tat<float>(at(PJ,4),0)>0.5);double MJ=self->MJ;
if((modeJ!=self->modeJ)){(self->modeJ=modeJ);

tfill<float>(self->DJ,0.0);

{V z_(self->bdJ);for(int y_=0;y_<len(z_);y_++){V dJ=at(z_,y_);{tfill<float>(O<Ob126>(dJ)->bufJ,0.0);

(O<Ob126>(dJ)->lpJ=0.0);
}}}

{V z_(self->rvJ);for(int y_=0;y_<len(z_);y_++){V CJ=at(z_,y_);{tfill<float>(O<Ob129>(CJ)->bJ,0.0);

(O<Ob129>(CJ)->fJ=0.0);
}}}

{V z_(self->svJ);for(int y_=0;y_<len(z_);y_++){V SJ=at(z_,y_);{(O<TriShift>(SJ)->stJ=0.0);

(O<TriShift>(SJ)->phJ=0.0);
}}}
}
V xrJ=[&]()->V{V l_=at(i0J,1);return tru(l_)?l_:xJ;}();V yrJ=(((int)A(oJ)->a.size()>1)?at(oJ,1):V::null());double kdJ=(((modeJ==1.0)&&hellJ)?(1.0-mixJ):1.0);
{int kJ=0;for(;(kJ<T<float>(xJ)->n);(void)((kJ++))){double lJ=tat<float>(xJ,kJ);double rJ=tat<float>(xrJ,kJ);double sJ=((lJ+rJ)*0.5);

tset<float>(self->bJ,i32(self->wJ),sJ);

[&]{const V&a_=self->blJ;const int i_=i32(self->wJ);auto r_=TriBQ_run(O<TriBQ>(self->aa2J),TriBQ_run(O<TriBQ>(self->aa1J),sJ));tset<float>(a_,i_,r_);return r_;}();

(self->wJ=(double)((i32((self->wJ+1.0))&i32(MJ))));

double vJ=((modeJ==0.0)?HxDeity_tesla(self,sJ,amtJ,timeJ,mixJ,hellJ):((modeJ==1.0)?HxDeity_newton(self,sJ,amtJ,timeJ,mixJ,hellJ):HxDeity_god(self,sJ,amtJ,timeJ,mixJ,hellJ)));

if(tru(yrJ)){tset<float>(yJ,kJ,(vJ+((lJ-sJ)*kdJ)));

tset<float>(yrJ,kJ,(vJ+((rJ-sJ)*kdJ)));
}else {tset<float>(yJ,kJ,vJ);
}

(self->nJ++);
}}
{int cJ=(tru(yrJ)?2:1);for(;(cJ<(int)A(oJ)->a.size());(void)((cJ++))){tcopy<float>(at(oJ,cJ),yJ,0);
}}
return true;return false;}
static V new_HxClean(){auto*self=new HxClean();V me_(K::Obj,self);{int NJ=1024;int HJ=256;double KJ=(((double)(NJ)/2.0)+1.0);
(self->NJ=(double)(NJ));
(self->HJ=(double)(HJ));
(self->KJ=KJ);
(self->winJ=mkT<float>((double)(NJ)));
{int iJ=0;for(;(iJ<NJ);(void)((iJ++))){tset<float>(self->winJ,iJ,std::sqrt((0.5-(0.5*std::cos((((2.0*3.141592653589793)*(double)(iJ))/(double)(NJ)))))));
}}
(self->inbJ=mkT<float>((double)(NJ)));
(self->iwJ=0.0);
(self->olaJ=mkT<float>(((double)(NJ)*2.0)));
(self->opJ=0.0);
(self->hcJ=0.0);
(self->dlJ=mkT<float>(((double)(NJ)*2.0)));
(self->dwJ=0.0);
(self->reJ=mkT<double>((double)(NJ)));
(self->imJ=mkT<double>((double)(NJ)));
(self->csJ=mkT<double>(((double)(NJ)/2.0)));
(self->snJ=mkT<double>(((double)(NJ)/2.0)));
{int iJ=0;for(;((double)(iJ)<((double)(NJ)/2.0));(void)((iJ++))){tset<double>(self->csJ,iJ,std::cos((((2.0*3.141592653589793)*(double)(iJ))/(double)(NJ))));

tset<double>(self->snJ,iJ,std::sin((((2.0*3.141592653589793)*(double)(iJ))/(double)(NJ))));
}}
(self->PnJ=tfill<double>(mkT<double>(KJ),1e-7));
(self->PsJ=mkT<double>(KJ));
(self->minsJ=mkArr());
(self->curJ=tfill<double>(mkT<double>(KJ),1000000000.0));
(self->fcJ=0.0);
(self->GpJ=tfill<double>(mkT<double>(KJ),1.0));
(self->gpJ=tfill<double>(mkT<double>(KJ),0.0));
(self->GJ=mkT<double>(KJ));
(self->seededJ=0.0);
(self->framesJ=0.0);
(self->hx1J=0.0);
(self->hy1J=0.0);
(self->hx2J=0.0);
(self->hy2J=0.0);
double wJ=(((2.0*3.141592653589793)*60.0)/G().sr);double cJ=std::cos(wJ);double alJ=(std::sin(wJ)/(2.0*0.707));double a0J=(1.0+alJ);
(self->hbJ=arrOf({V((((1.0+cJ)/2.0)/a0J)),V(((-(1.0+cJ))/a0J)),V((((1.0+cJ)/2.0)/a0J)),V((((double)((-2))*cJ)/a0J)),V(((1.0-alJ)/a0J))}));
(self->onmsg=[=](const V&eJ)mutable->V{V dJ=eJ;
if((tru(dJ)&&tru(dget(dJ,"profile")))){V pJ=dget(dJ,"profile");

{int kJ=0;for(;(((double)(kJ)<KJ)&&(kJ<len(pJ)));(void)((kJ++))){tset<double>(self->PnJ,kJ,maxj(1e-9,num(atAny(pJ,kJ))));

tset<double>(self->PsJ,kJ,tat<double>(self->PnJ,kJ));
}}

(self->minsJ=mkArr());

tfill<double>(self->curJ,1000000000.0);

(self->seededJ=1.0);
}
if((tru(dJ)&&tru(dget(dJ,"reset")))){tfill<double>(self->PnJ,1e-7);

tfill<double>(self->PsJ,0.0);

(self->minsJ=mkArr());

tfill<double>(self->curJ,1000000000.0);

(self->seededJ=0.0);

(self->framesJ=0.0);

tfill<double>(self->gpJ,0.0);

tfill<double>(self->GpJ,1.0);
}
return V();},V());
}return me_;}
static void HxClean_fft(HxClean*self,V reJ,V imJ,bool invJ){double nJ=self->NJ;
{int iJ=1;int jJ=0;for(;((double)(iJ)<nJ);(void)((iJ++))){int btJ=(i32(nJ)>>(1&31));

{for(;tru((jJ&btJ));(void)([&]{auto o_=btJ;auto n_=(o_>>(1&31));btJ=n_;return n_;}())){[&]{auto o_=jJ;auto n_=(o_^btJ);jJ=n_;return n_;}();
}}

[&]{auto o_=jJ;auto n_=(o_^btJ);jJ=n_;return n_;}();

if((iJ<jJ)){double tJ=tat<double>(reJ,iJ);

tset<double>(reJ,iJ,tat<double>(reJ,jJ));

tset<double>(reJ,jJ,tJ);

(tJ=tat<double>(imJ,iJ));

tset<double>(imJ,iJ,tat<double>(imJ,jJ));

tset<double>(imJ,jJ,tJ);
}
}}
{int lenJ=2;for(;((double)(lenJ)<=nJ);(void)([&]{auto o_=lenJ;auto n_=(int32_t)((uint32_t)o_<<(1&31));lenJ=n_;return n_;}())){int hJ=(lenJ>>(1&31));double stJ=(nJ/(double)(lenJ));

{int iJ=0;for(;((double)(iJ)<nJ);(void)((iJ+=lenJ))){{int kJ=0;for(;(kJ<hJ);(void)((kJ++))){double cJ=tat<double>(self->csJ,i32(((double)(kJ)*stJ)));double sJ=(invJ?tat<double>(self->snJ,i32(((double)(kJ)*stJ))):(-tat<double>(self->snJ,i32(((double)(kJ)*stJ)))));int pJ=(iJ+kJ);int qJ=(pJ+hJ);double trJ=((tat<double>(reJ,qJ)*cJ)-(tat<double>(imJ,qJ)*sJ));double tiJ=((tat<double>(reJ,qJ)*sJ)+(tat<double>(imJ,qJ)*cJ));

tset<double>(reJ,qJ,(tat<double>(reJ,pJ)-trJ));

tset<double>(imJ,qJ,(tat<double>(imJ,pJ)-tiJ));

[&]{const V&a_=reJ;const int i_=pJ;auto o_=tat<double>(a_,i_);auto n_=(o_+trJ);tset<double>(a_,i_,n_);return n_;}();

[&]{const V&a_=imJ;const int i_=pJ;auto o_=tat<double>(a_,i_);auto n_=(o_+tiJ);tset<double>(a_,i_,n_);return n_;}();
}}
}}
}}
}
static void HxClean_frame(HxClean*self,double amtJ){double NJ=self->NJ;double KJ=self->KJ;V reJ=self->reJ;V imJ=self->imJ;V PnJ=self->PnJ;V GJ=self->GJ;
{int iJ=0;for(;((double)(iJ)<NJ);(void)((iJ++))){tset<double>(reJ,iJ,(tat<float>(self->inbJ,i32(fmodj((self->iwJ+(double)(iJ)),NJ)))*tat<float>(self->winJ,iJ)));

tset<double>(imJ,iJ,0.0);
}}
HxClean_fft(self,reJ,imJ,false);
(self->framesJ++);
{int kJ=0;for(;((double)(kJ)<KJ);(void)((kJ++))){double pJ=((tat<double>(reJ,kJ)*tat<double>(reJ,kJ))+(tat<double>(imJ,kJ)*tat<double>(imJ,kJ)));

tset<double>(self->PsJ,kJ,((self->framesJ<3.0)?pJ:((0.85*tat<double>(self->PsJ,kJ))+(0.15*pJ))));

if((tat<double>(self->PsJ,kJ)<tat<double>(self->curJ,kJ))){tset<double>(self->curJ,kJ,tat<double>(self->PsJ,kJ));
}
}}
if(((++self->fcJ)>=48.0)){(self->fcJ=0.0);

A(self->minsJ)->a.push_back(tslice<double>(self->curJ));

if(((int)A(self->minsJ)->a.size()>4)){shift(self->minsJ);
}

tfill<double>(self->curJ,1000000000.0);

{int kJ=0;for(;((double)(kJ)<KJ);(void)((kJ++))){double mJ=1000000000.0;

{V z_(self->minsJ);for(int y_=0;y_<len(z_);y_++){V aJ=at(z_,y_);{if((tat<double>(aJ,kJ)<mJ)){(mJ=tat<double>(aJ,kJ));
}
}}}

double estJ=(mJ*1.8);

tset<double>(PnJ,kJ,(tru(self->seededJ)?minj(maxj(estJ,(tat<double>(PnJ,kJ)*0.7)),(tat<double>(PnJ,kJ)*1.6)):estJ));
}}
}
double osJ=(1.0+(1.5*amtJ));double floorJ=powj(10.0,((-(8.0+(22.0*amtJ)))/20.0));
{int kJ=0;for(;((double)(kJ)<KJ);(void)((kJ++))){double pJ=((tat<double>(reJ,kJ)*tat<double>(reJ,kJ))+(tat<double>(imJ,kJ)*tat<double>(imJ,kJ)));double nnJ=(tat<double>(PnJ,kJ)*osJ);double gJ=(pJ/(nnJ+1e-20));double xiJ=((((0.97*tat<double>(self->GpJ,kJ))*tat<double>(self->GpJ,kJ))*tat<double>(self->gpJ,kJ))+(0.03*maxj((gJ-1.0),0.0)));

double ggJ=(xiJ/(1.0+xiJ));

if((ggJ<floorJ)){(ggJ=floorJ);
}

tset<double>(GJ,kJ,ggJ);

tset<double>(self->gpJ,kJ,gJ);
}}
{int kJ=0;for(;((double)(kJ)<KJ);(void)((kJ++))){double aJ=tat<double>(GJ,((kJ>0)?(kJ-1):kJ));double cJ=tat<double>(GJ,(((double)(kJ)<(KJ-1.0))?(kJ+1):kJ));

double sJ=((0.5*tat<double>(GJ,kJ))+(0.25*(aJ+cJ)));

double pvJ=tat<double>(self->GpJ,kJ);

if((sJ<pvJ)){(sJ=((pvJ*0.65)+(sJ*0.35)));
}

tset<double>(self->GpJ,kJ,sJ);
}}
{int kJ=0;for(;((double)(kJ)<KJ);(void)((kJ++))){double gJ=tat<double>(self->GpJ,kJ);

[&]{const V&a_=reJ;const int i_=kJ;auto o_=tat<double>(a_,i_);auto n_=(o_*gJ);tset<double>(a_,i_,n_);return n_;}();

[&]{const V&a_=imJ;const int i_=kJ;auto o_=tat<double>(a_,i_);auto n_=(o_*gJ);tset<double>(a_,i_,n_);return n_;}();

if(((kJ>0)&&((double)(kJ)<(NJ/2.0)))){tset<double>(reJ,i32((NJ-(double)(kJ))),tat<double>(reJ,kJ));

tset<double>(imJ,i32((NJ-(double)(kJ))),(-tat<double>(imJ,kJ)));
}
}}
HxClean_fft(self,reJ,imJ,true);
double scJ=(0.5/NJ);
{int iJ=0;for(;((double)(iJ)<NJ);(void)((iJ++))){[&]{const V&a_=self->olaJ;const int i_=i32(fmodj((self->opJ+(double)(iJ)),(2.0*NJ)));auto o_=tat<float>(a_,i_);auto n_=(o_+((tat<double>(reJ,iJ)*tat<float>(self->winJ,iJ))*scJ));tset<float>(a_,i_,n_);return n_;}();
}}
}
static bool HxClean_process(HxClean*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V yJ=at(oJ,0);V i0J=at(insJ,0);V xJ=[&]()->V{V l_=i0J;return tru(l_)?at(i0J,0):l_;}();
if((!tru(xJ))){tfill<float>(yJ,0.0);

return true;}
bool onJ=(tat<float>(at(PJ,0),0)>0.5);double amtJ=tat<float>(at(PJ,1),0);double NJ=self->NJ;double HJ=self->HJ;V hbJ=self->hbJ;
{int nJ=0;for(;(nJ<T<float>(xJ)->n);(void)((nJ++))){double sJ=tat<float>(xJ,nJ);

double hyJ=(((((num(at(hbJ,0))*sJ)+(num(at(hbJ,1))*self->hx1J))+(num(at(hbJ,2))*self->hx2J))-(num(at(hbJ,3))*self->hy1J))-(num(at(hbJ,4))*self->hy2J));

(self->hx2J=self->hx1J);

(self->hx1J=sJ);

(self->hy2J=self->hy1J);

(self->hy1J=hyJ);

tset<float>(self->inbJ,i32(self->iwJ),(onJ?hyJ:sJ));

(self->iwJ=fmodj((self->iwJ+1.0),NJ));

tset<float>(self->dlJ,i32(self->dwJ),sJ);

(self->dwJ=fmodj((self->dwJ+1.0),(2.0*NJ)));

if(((++self->hcJ)>=HJ)){(self->hcJ=0.0);

HxClean_frame(self,amtJ);
}

double vJ=tat<float>(self->olaJ,i32(self->opJ));

tset<float>(self->olaJ,i32(self->opJ),0.0);

(self->opJ=fmodj((self->opJ+1.0),(2.0*NJ)));

tset<float>(yJ,nJ,(onJ?vJ:tat<float>(self->dlJ,i32(fmodj(((self->dwJ-NJ)+(2.0*NJ)),(2.0*NJ))))));
}}
{int cJ=1;for(;(cJ<(int)A(oJ)->a.size());(void)((cJ++))){tcopy<float>(at(oJ,cJ),yJ,0);
}}
return true;return false;}
static V new_XRing(double nJ){auto*self=new XRing();V me_(K::Obj,self);{(self->abJ=0.0);
(self->NJ=nJ);
(self->MJ=(nJ-1.0));
(self->bJ=mkT<float>(nJ));
(self->wJ=0.0);
}return me_;}
static void XRing_push(XRing*self,double xJ){(self->abJ++);
tset<float>(self->bJ,i32(self->wJ),xJ);
(self->wJ=(double)((i32((self->wJ+1.0))&i32(self->MJ))));
}
static double XRing_rd(XRing*self,V dJ){double posJ=(self->wJ-num(dJ));double iJ=std::floor(posJ);double fJ=(posJ-iJ);double MJ=self->MJ;V bJ=self->bJ;double y0J=tat<float>(bJ,(i32((iJ-1.0))&i32(MJ)));double y1J=tat<float>(bJ,(i32(iJ)&i32(MJ)));double y2J=tat<float>(bJ,(i32((iJ+1.0))&i32(MJ)));double y3J=tat<float>(bJ,(i32((iJ+2.0))&i32(MJ)));
return (y1J+((0.5*fJ)*((y2J-y0J)+(fJ*(((((2.0*y0J)-(5.0*y1J))+(4.0*y2J))-y3J)+(fJ*(((3.0*(y1J-y2J))+y3J)-y0J)))))));return NaN;}
static double XRing_at(XRing*self,V pJ){double iJ=std::floor(num(pJ));double fJ=(num(pJ)-iJ);double MJ=self->MJ;
return ((tat<float>(self->bJ,(i32(iJ)&i32(MJ)))*(1.0-fJ))+(tat<float>(self->bJ,(i32((iJ+1.0))&i32(MJ)))*fJ));return NaN;}
static void XRing_clear(XRing*self){tfill<float>(self->bJ,0.0);
}
static V new_XVoice(){auto*self=new XVoice();V me_(K::Obj,self);{(self->hJ=arrOf({[&]{auto*q_=new Ob148();V v_(K::Obj,q_);q_->dJ=64.0;return v_;}(),[&]{auto*q_=new Ob148();V v_(K::Obj,q_);q_->dJ=64.0;return v_;}()}));
(self->phJ=0.0);
(self->stJ=0.0);
}return me_;}
static double XVoice_run(XVoice*self,V RJ,double semiJ,double srJ){double rJ=powj(2.0,(semiJ/12.0));double LJ=roundj((srJ*((rJ>2.0)?0.028:((rJ>1.0)?0.036:((rJ>0.5)?0.05:0.065)))));double WJ=roundj((srJ*0.006));double dminJ=maxj(48.0,(std::ceil((WJ*rJ))+8.0));double SJ=roundj((srJ*0.012));
double ph0J=self->phJ;
(self->phJ+=(1.0/LJ));
if((self->phJ>=1.0)){(self->phJ-=1.0);
}
double outJ=0.0;
V bJ=O<XRing>(RJ)->bJ;double MJ=O<XRing>(RJ)->MJ;double wJ=O<XRing>(RJ)->wJ;
{int hhJ=0;for(;(hhJ<2);(void)((hhJ++))){V gJ=at(self->hJ,hhJ);double tJ=(tru(hhJ)?fmodj((self->phJ+0.5),1.0):self->phJ);double tpJ=(tru(hhJ)?fmodj((ph0J+0.5),1.0):ph0J);

if(((((tJ<tpJ)||(!tru(self->stJ)))||(O<Ob148>(gJ)->dJ<(dminJ*0.5)))||(O<Ob148>(gJ)->dJ>(O<XRing>(RJ)->NJ-8.0)))){double baseJ=(dminJ+((rJ>1.0)?(((rJ-1.0)*LJ)*(1.0-tJ)):0.0));

if(tru(self->stJ)){double oJ=O<Ob148>(at(self->hJ,(1-hhJ)))->dJ;

int bestJ=0;double bvJ=(double)((-2));

{int ddJ=0;for(;((double)(ddJ)<=SJ);(void)((ddJ+=4))){double smJ=0.0;double eaJ=0.0;double ebJ=0.0;

{int kJ=0;for(;((double)(kJ)<WJ);(void)((kJ+=4))){double qJ=roundj(((double)(kJ)*rJ));double aaJ=tat<float>(bJ,(i32((((wJ-baseJ)-(double)(ddJ))+qJ))&i32(MJ)));double ccJ=tat<float>(bJ,(i32(((wJ-oJ)+qJ))&i32(MJ)));

(smJ+=(aaJ*ccJ));

(eaJ+=(aaJ*aaJ));

(ebJ+=(ccJ*ccJ));
}}

double vJ=(smJ/std::sqrt(((eaJ*ebJ)+1e-12)));

if((vJ>bvJ)){(bvJ=vJ);

(bestJ=ddJ);
}
}}

(O<Ob148>(gJ)->dJ=(baseJ+(double)(bestJ)));
}else {(O<Ob148>(gJ)->dJ=baseJ);
}

if((hhJ==1)){(self->stJ=1.0);
}
}

double wvJ=std::sin((3.141592653589793*tJ));

[&]{auto o_=outJ;auto n_=(o_+((XRing_rd(O<XRing>(RJ),V(O<Ob148>(gJ)->dJ))*wvJ)*wvJ));outJ=n_;return n_;}();

(O<Ob148>(gJ)->dJ+=(1.0-rJ));
}}
return outJ;return NaN;}
static V new_XFDN(double srJ){auto*self=new XFDN();V me_(K::Obj,self);{(self->srJ=srJ);
(self->BJ=arrOf({V((double)(1031)),V((double)(1297)),V((double)(1453)),V((double)(1663)),V((double)(1871)),V((double)(2017)),V((double)(2251)),V((double)(2399))}));
(self->bufJ=mkArr());
(self->wJ=mkT<int32_t>(8.0));
(self->lpJ=mkT<double>(8.0));
(self->lenJ=mkT<double>(8.0));
(self->gJ=mkT<double>(8.0));
(self->phJ=mkT<double>(8.0));
(self->oJ=mkT<double>(8.0));
{int iJ=0;for(;(iJ<8);(void)((iJ++))){A(self->bufJ)->a.push_back(mkT<float>(32768.0));

tset<double>(self->phJ,iJ,((double)(iJ)*0.7));
}}
(self->DAJ=arrOf({V((double)(142)),V((double)(107)),V((double)(379)),V((double)(277))}));
(self->DGJ=arrOf({V(0.75),V(0.75),V(0.625),V(0.625)}));
(self->dbJ=mkArr());
(self->dlJ=mkT<int32_t>(4.0));
(self->dwJ=mkT<int32_t>(4.0));
{int iJ=0;for(;(iJ<4);(void)((iJ++))){A(self->dbJ)->a.push_back(mkT<float>(4096.0));
}}
(self->hcJ=(1.0-std::exp(((((double)((-2))*3.141592653589793)*90.0)/srJ))));
(self->hzJ=0.0);
(self->dcJ=0.5);
(self->mdJ=0.0);
(self->LJ=0.0);
(self->RJ=0.0);
XFDN_set(self,V((double)(1)),V((double)(3)),V((double)(8000)),0.0);
}return me_;}
static void XFDN_set(XFDN*self,V sizeJ,V t60J,V dampJ,double modJ){double srJ=self->srJ;double kJ=((srJ/44100.0)*num(sizeJ));
{int iJ=0;for(;(iJ<8);(void)((iJ++))){tset<double>(self->lenJ,iJ,minj(30000.0,(num(at(self->BJ,iJ))*kJ)));

double secJ=(tat<double>(self->lenJ,iJ)/srJ);

tset<double>(self->gJ,iJ,((num(t60J)>=99.0)?0.9995:powj(10.0,(((double)((-3))*secJ)/maxj(0.05,num(t60J))))));
}}
{int iJ=0;for(;(iJ<4);(void)((iJ++))){tset<int32_t>(self->dlJ,iJ,maxj(8.0,minj(4000.0,roundj((((num(at(self->DAJ,iJ))*srJ)/44100.0)*std::sqrt(num(sizeJ)))))));
}}
(self->dcJ=((num(t60J)>=99.0)?1.0:(1.0-std::exp(((((double)((-2))*3.141592653589793)*num(dampJ))/srJ)))));
(self->mdJ=modJ);
}
static void XFDN_clear(XFDN*self){{V z_(self->bufJ);for(int y_=0;y_<len(z_);y_++){V bJ=at(z_,y_);{tfill<float>(bJ,0.0);
}}}
{V z_(self->dbJ);for(int y_=0;y_<len(z_);y_++){V bJ=at(z_,y_);{tfill<float>(bJ,0.0);
}}}
tfill<double>(self->lpJ,0.0);
(self->hzJ=0.0);
(self->LJ=0.0);
(self->RJ=0.0);
}
static void XFDN_run(XFDN*self,double xJ){V oJ=self->oJ;double srJ=self->srJ;
(self->hzJ+=((xJ-self->hzJ)*self->hcJ));
(xJ-=self->hzJ);
{int iJ=0;for(;(iJ<4);(void)((iJ++))){V bJ=at(self->dbJ,iJ);double wJ=tat<int32_t>(self->dwJ,iJ);double dJ=tat<float>(bJ,(i32((wJ-tat<int32_t>(self->dlJ,iJ)))&4095));double vJ=(xJ+(num(at(self->DGJ,iJ))*dJ));

tset<float>(bJ,i32(wJ),vJ);

(xJ=(dJ-(num(at(self->DGJ,iJ))*vJ)));

tset<int32_t>(self->dwJ,iJ,(double)((i32((wJ+1.0))&4095)));
}}
double sumJ=0.0;
{int iJ=0;for(;(iJ<8);(void)((iJ++))){V bJ=at(self->bufJ,iJ);

double dJ=tat<double>(self->lenJ,iJ);

if(tru(self->mdJ)){[&]{const V&a_=self->phJ;const int i_=iJ;auto o_=tat<double>(a_,i_);auto n_=(o_+(((2.0*3.141592653589793)*(0.13+(0.05*(double)(iJ))))/srJ));tset<double>(a_,i_,n_);return n_;}();

(dJ+=(std::sin(tat<double>(self->phJ,iJ))*self->mdJ));
}

double posJ=(tat<int32_t>(self->wJ,iJ)-dJ);double ipJ=std::floor(posJ);double fJ=(posJ-ipJ);double vJ=((tat<float>(bJ,(i32(ipJ)&32767))*(1.0-fJ))+(tat<float>(bJ,(i32((ipJ+1.0))&32767))*fJ));

[&]{const V&a_=self->lpJ;const int i_=iJ;auto o_=tat<double>(a_,i_);auto n_=(o_+((vJ-tat<double>(self->lpJ,iJ))*self->dcJ));tset<double>(a_,i_,n_);return n_;}();

tset<double>(oJ,iJ,tat<double>(self->lpJ,iJ));

(sumJ+=tat<double>(oJ,iJ));
}}
double hsJ=(sumJ*0.25);
{int iJ=0;for(;(iJ<8);(void)((iJ++))){tset<float>(at(self->bufJ,iJ),i32(tat<int32_t>(self->wJ,iJ)),((tru((iJ&1))?(-xJ):xJ)+((tat<double>(oJ,iJ)-hsJ)*tat<double>(self->gJ,iJ))));

tset<int32_t>(self->wJ,iJ,(double)((i32((tat<int32_t>(self->wJ,iJ)+1.0))&32767)));
}}
(self->LJ=(((((tat<double>(oJ,0)-tat<double>(oJ,2))+tat<double>(oJ,4))-tat<double>(oJ,6))+(0.5*(tat<double>(oJ,1)+tat<double>(oJ,5))))*0.35));
(self->RJ=(((((tat<double>(oJ,1)-tat<double>(oJ,3))+tat<double>(oJ,5))-tat<double>(oJ,7))+(0.5*(tat<double>(oJ,2)+tat<double>(oJ,6))))*0.35));
}
static V new_XSVF(){auto*self=new XSVF();V me_(K::Obj,self);{(self->aJ=0.0);
(self->bJ=0.0);
(self->a1J=0.0);
(self->a2J=0.0);
(self->a3J=0.0);
(self->lpJ=0.0);
(self->bpJ=0.0);
}return me_;}
static void XSVF_set(XSVF*self,double fJ,double qJ,double srJ){double gJ=std::tan(((3.141592653589793*minj(fJ,(srJ*0.45)))/srJ));double kJ=(1.0/qJ);
(self->a1J=(1.0/(1.0+(gJ*(gJ+kJ)))));
(self->a2J=(gJ*self->a1J));
(self->a3J=(gJ*self->a2J));
}
static double XSVF_run(XSVF*self,double xJ){double v3J=(xJ-self->bJ);double v1J=((self->a1J*self->aJ)+(self->a2J*v3J));double v2J=((self->bJ+(self->a2J*self->aJ))+(self->a3J*v3J));
(self->aJ=((2.0*v1J)-self->aJ));
(self->bJ=((2.0*v2J)-self->bJ));
(self->lpJ=v2J);
(self->bpJ=v1J);
return v2J;return NaN;}
static V new_HxChamber(){auto*self=new HxChamber();V me_(K::Obj,self);{(self->pvJ=new_XPV(4096.0));
double srJ=G().sr;
(self->srJ=srJ);
(self->fJ=new_XFDN(srJ));
(self->EJ=new_XRing((double)((int32_t)((uint32_t)1<<(18&31)))));
(self->HJ=new_XRing((double)((int32_t)((uint32_t)1<<(15&31)))));
(self->PMJ=new_XRing((double)((int32_t)((uint32_t)1<<(14&31)))));
(self->PHJ=new_XRing((double)((int32_t)((uint32_t)1<<(14&31)))));
(self->x1J=new_TriBQ());
(self->x2J=new_TriBQ());
TriBQ_set(O<TriBQ>(self->x1J),0.0,300.0,0.707,0.0,srJ);
TriBQ_set(O<TriBQ>(self->x2J),0.0,2500.0,0.707,0.0,srJ);
(self->hlJ=new_TriBQ());
TriBQ_set(O<TriBQ>(self->hlJ),0.0,7000.0,0.707,0.0,srJ);
(self->v12J=new_XVoice());
(self->v7J=new_XVoice());
(self->elpJ=0.0);
(self->keyJ=V(""));
(self->wnJ=1.0);
}return me_;}
static bool HxChamber_process(HxChamber*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V LJ=at(oJ,0);V RJ=[&]()->V{V l_=at(oJ,1);return tru(l_)?l_:at(oJ,0);}();V i0J=at(insJ,0);
if(((!tru(i0J))||(!tru(at(i0J,0))))){tfill<float>(LJ,0.0);

if((!seq(RJ,LJ))){tfill<float>(RJ,0.0);
}

return true;}
V aJ=at(i0J,0);V bJ=[&]()->V{V l_=at(i0J,1);return tru(l_)?l_:at(i0J,0);}();double srJ=self->srJ;double decJ=tat<float>(at(PJ,0),0);double echJ=tat<float>(at(PJ,1),0);double priJ=tat<float>(at(PJ,2),0);double mixJ=tat<float>(at(PJ,3),0);bool bigJ=(tat<float>(at(PJ,4),0)>0.5);
V keyJ=add(V(fixed(decJ,3)),V(bigJ));
if((!seq(keyJ,self->keyJ))){(self->keyJ=keyJ);

XFDN_set(O<XFDN>(self->fJ),V((bigJ?2.1:1.05)),V(((0.8+((decJ*decJ)*11.0))*(bigJ?1.4:1.0))),V((double)((bigJ?6500:9000))),(bigJ?3.0:1.5));

double gmJ=0.0;

{int iJ=0;for(;(iJ<8);(void)((iJ++))){(gmJ+=(tat<double>(O<XFDN>(self->fJ)->gJ,iJ)/8.0));
}}

(self->wnJ=(powj(((1.0-(gmJ*gmJ))/0.12),0.38)*1.12));
}
double TJ=((0.07+(echJ*0.5))*srJ);double efbJ=(0.15+(echJ*0.55));double elJ=(echJ*0.9);
{int kJ=0;for(;(kJ<T<float>(aJ)->n);(void)((kJ++))){double sJ=((tat<float>(aJ,kJ)+tat<float>(bJ,kJ))*0.5);

double eJ=XRing_rd(O<XRing>(self->EJ),V(TJ));

(self->elpJ+=((eJ-self->elpJ)*0.35));

XRing_push(O<XRing>(self->EJ),(sJ+(self->elpJ*efbJ)));

double xJ=(sJ+(eJ*elJ));double loJ=TriBQ_run(O<TriBQ>(self->x1J),xJ);double rJ=(xJ-loJ);double miJ=TriBQ_run(O<TriBQ>(self->x2J),rJ);double hiJ=(rJ-miJ);

XRing_push(O<XRing>(self->PMJ),miJ);

XRing_push(O<XRing>(self->PHJ),hiJ);

double dmJ=XRing_rd(O<XRing>(self->PMJ),V((1.0+((priJ*0.012)*srJ))));double dhJ=XRing_rd(O<XRing>(self->PHJ),V((1.0+((priJ*0.026)*srJ))));

double hdJ=TriBQ_run(O<TriBQ>(self->hlJ),dhJ);

double shJ=0.0;

if((priJ>0.02)){(shJ=XPV_run(O<XPV>(self->pvJ),hdJ,2.0,(priJ*0.32),1.4983,(priJ*0.18)));
}

XFDN_run(O<XFDN>(self->fJ),((((loJ*0.8)+dmJ)+(dhJ*1.1))+shJ));

double e2J=((XRing_rd(O<XRing>(self->EJ),V((TJ*1.5)))*elJ)*0.6);

double wnJ=self->wnJ;

tset<float>(LJ,kJ,(tat<float>(aJ,kJ)+(((O<XFDN>(self->fJ)->LJ*wnJ)+((eJ*elJ)*0.7))*mixJ)));

tset<float>(RJ,kJ,(tat<float>(bJ,kJ)+(((O<XFDN>(self->fJ)->RJ*wnJ)+e2J)*mixJ)));
}}
return true;return false;}
static V new_HxViolin(){auto*self=new HxViolin();V me_(K::Obj,self);{double srJ=G().sr;
(self->srJ=srJ);
(self->RJ=new_XRing((double)((int32_t)((uint32_t)1<<(13&31)))));
(self->efJ=0.0);
(self->esJ=0.0);
(self->epJ=0.0);
(self->cgJ=1.0);
(self->swJ=0.0);
(self->ageJ=1000000000.0);
(self->lastJ=(double)((-1000000000)));
(self->nJ=0.0);
(self->phJ=0.0);
(self->rsJ=13579.0);
(self->nxJ=0.0);
(self->jitJ=0.0);
}return me_;}
static double HxViolin_rnd(HxViolin*self){double xJ=self->rsJ;
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(13&31)));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^i32((double)((uint32_t)i32(xJ)>>(17&31))));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(5&31)));xJ=(double)(n_);return n_;}();
(self->rsJ=(double)((uint32_t)i32(xJ)>>(0&31)));
return (self->rsJ/4294967296.0);return NaN;}
static bool HxViolin_process(HxViolin*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V yJ=at(oJ,0);V i0J=at(insJ,0);
if(((!tru(i0J))||(!tru(at(i0J,0))))){tfill<float>(yJ,0.0);

return true;}
V aJ=at(i0J,0);V bJ=[&]()->V{V l_=at(i0J,1);return tru(l_)?l_:at(i0J,0);}();double srJ=self->srJ;double bowJ=tat<float>(at(PJ,0),0);double vibJ=tat<float>(at(PJ,1),0);double toneJ=tat<float>(at(PJ,2),0);double attJ=(1.0-std::exp(((double)((-1))/((0.03+(bowJ*0.5))*srJ))));
{int kJ=0;for(;(kJ<T<float>(aJ)->n);(void)((kJ++))){double sJ=((tat<float>(aJ,kJ)+tat<float>(bJ,kJ))*0.5);double AJ=((sJ<0.0)?(-sJ):sJ);double tJ=(self->nJ/srJ);

(self->efJ+=((AJ-self->efJ)*((AJ>self->efJ)?0.3:0.0006)));

(self->esJ+=((self->efJ-self->esJ)*0.0002));

double riseJ=(self->efJ-self->epJ);

(self->epJ=self->efJ);

if(((((self->efJ>(self->esJ*1.5))&&(self->efJ>0.006))&&(riseJ>0.0))&&((tJ-self->lastJ)>0.08))){(self->lastJ=tJ);

(self->ageJ=0.0);

(self->swJ*=0.25);
}

(self->ageJ++);

(self->swJ+=((1.0-self->swJ)*attJ));

double tgJ=minj(14.0,(0.22/maxj(self->efJ,0.003)));

(self->cgJ+=((tgJ-self->cgJ)*((tgJ<self->cgJ)?0.01:0.0004)));

XRing_push(O<XRing>(self->RJ),(sJ*self->cgJ));

double ageSJ=(self->ageJ/srJ);double vdJ=(vibJ*minj(1.0,maxj(0.0,((ageSJ-0.22)/0.35))));

[&]{auto o_=self->jitJ;auto n_=(o_+([&]{auto l_=((HxViolin_rnd(self)-0.5)*0.5);auto s_=self->jitJ;return (l_-s_);}()*0.0004));self->jitJ=n_;return n_;}();

(self->phJ+=(((2.0*3.141592653589793)*(5.4+self->jitJ))/srJ));

double vJ=XRing_rd(O<XRing>(self->RJ),V(((0.004*srJ)+(((std::sin(self->phJ)*vdJ)*0.00045)*srJ))));

(vJ=(vJ+(0.35*(std::tanh(((2.6*vJ)+0.25))-0.2449))));

double nzJ=((HxViolin_rnd(self)*2.0)-1.0);double hpJ=(nzJ-self->nxJ);

(self->nxJ=nzJ);

(vJ+=(((hpJ*minj(1.0,(self->efJ*self->cgJ)))*0.01)*(0.4+toneJ)));

tset<float>(yJ,kJ,((vJ*self->swJ)*0.9));

(self->nJ++);
}}
{int cJ=1;for(;(cJ<(int)A(oJ)->a.size());(void)((cJ++))){tcopy<float>(at(oJ,cJ),yJ,0);
}}
return true;return false;}
static V new_XPV(double NJ){auto*self=new XPV();V me_(K::Obj,self);{(self->NJ=NJ);
(self->HJ=(double)((i32(NJ)>>(2&31))));
int hJ=(i32(NJ)>>(1&31));
(self->hJ=(double)(hJ));
(self->winJ=mkT<double>(NJ));
{int iJ=0;for(;((double)(iJ)<NJ);(void)((iJ++))){tset<double>(self->winJ,iJ,(0.5-(0.5*std::cos((((2.0*3.141592653589793)*(double)(iJ))/NJ)))));
}}
(self->inbJ=mkT<float>(NJ));
(self->ipJ=0.0);
(self->cntJ=0.0);
(self->outJ=mkT<double>((2.0*NJ)));
(self->opJ=0.0);
(self->reJ=mkT<double>(NJ));
(self->imJ=mkT<double>(NJ));
(self->lphJ=mkT<double>((double)((hJ+1))));
(self->amJ=mkT<double>((double)((hJ+1))));
(self->afJ=mkT<double>((double)((hJ+1))));
(self->smJ=mkT<double>((double)((hJ+1))));
(self->sfJ=mkT<double>((double)((hJ+1))));
(self->spJ=arrOf({mkT<double>((double)((hJ+1))),mkT<double>((double)((hJ+1)))}));
(self->rvJ=mkT<int32_t>(NJ));
double bitsJ=roundj(std::log2(NJ));
{int iJ=0;for(;((double)(iJ)<NJ);(void)((iJ++))){int rJ=0;int xJ=iJ;

{int bJ=0;for(;((double)(bJ)<bitsJ);(void)((bJ++))){(rJ=((int32_t)((uint32_t)rJ<<(1&31))|(xJ&1)));

[&]{auto o_=xJ;auto n_=(o_>>(1&31));xJ=n_;return n_;}();
}}

tset<int32_t>(self->rvJ,iJ,(double)(rJ));
}}
(self->csJ=mkT<double>((double)(hJ)));
(self->snJ=mkT<double>((double)(hJ)));
{int iJ=0;for(;(iJ<hJ);(void)((iJ++))){tset<double>(self->csJ,iJ,std::cos((((2.0*3.141592653589793)*(double)(iJ))/NJ)));

tset<double>(self->snJ,iJ,std::sin((((2.0*3.141592653589793)*(double)(iJ))/NJ)));
}}
}return me_;}
static void XPV_clear(XPV*self){tfill<float>(self->inbJ,0.0);
tfill<double>(self->outJ,0.0);
tfill<double>(self->lphJ,0.0);
tfill<double>(at(self->spJ,0),0.0);
tfill<double>(at(self->spJ,1),0.0);
(self->cntJ=0.0);
}
static void XPV_fft(XPV*self,V reJ,V imJ,bool invJ){double NJ=self->NJ;V rvJ=self->rvJ;
{int iJ=0;for(;((double)(iJ)<NJ);(void)((iJ++))){double jJ=tat<int32_t>(rvJ,iJ);

if((jJ>(double)(iJ))){double tJ=tat<double>(reJ,iJ);

tset<double>(reJ,iJ,tat<double>(reJ,i32(jJ)));

tset<double>(reJ,i32(jJ),tJ);

(tJ=tat<double>(imJ,iJ));

tset<double>(imJ,iJ,tat<double>(imJ,i32(jJ)));

tset<double>(imJ,i32(jJ),tJ);
}
}}
{int sizeJ=2;for(;((double)(sizeJ)<=NJ);(void)([&]{auto o_=sizeJ;auto n_=(int32_t)((uint32_t)o_<<(1&31));sizeJ=n_;return n_;}())){int halfJ=(sizeJ>>(1&31));double stepJ=(NJ/(double)(sizeJ));

{int iJ=0;for(;((double)(iJ)<NJ);(void)((iJ+=sizeJ))){{int kJ=0;for(;(kJ<halfJ);(void)((kJ++))){double wrJ=tat<double>(self->csJ,i32(((double)(kJ)*stepJ)));double wiJ=(invJ?tat<double>(self->snJ,i32(((double)(kJ)*stepJ))):(-tat<double>(self->snJ,i32(((double)(kJ)*stepJ)))));int aJ=(iJ+kJ);int bJ=(aJ+halfJ);double trJ=((tat<double>(reJ,bJ)*wrJ)-(tat<double>(imJ,bJ)*wiJ));double tiJ=((tat<double>(reJ,bJ)*wiJ)+(tat<double>(imJ,bJ)*wrJ));

tset<double>(reJ,bJ,(tat<double>(reJ,aJ)-trJ));

tset<double>(imJ,bJ,(tat<double>(imJ,aJ)-tiJ));

[&]{const V&a_=reJ;const int i_=aJ;auto o_=tat<double>(a_,i_);auto n_=(o_+trJ);tset<double>(a_,i_,n_);return n_;}();

[&]{const V&a_=imJ;const int i_=aJ;auto o_=tat<double>(a_,i_);auto n_=(o_+tiJ);tset<double>(a_,i_,n_);return n_;}();
}}
}}
}}
}
static void XPV_frame(XPV*self,double r1J,double g1J,double r2J,double g2J){double NJ=self->NJ;double MJ=(NJ-1.0);double hJ=self->hJ;V reJ=self->reJ;V imJ=self->imJ;double TWJ=(2.0*3.141592653589793);int osJ=4;double exJ=(TWJ/(double)(osJ));
{int iJ=0;for(;((double)(iJ)<NJ);(void)((iJ++))){tset<double>(reJ,iJ,(tat<float>(self->inbJ,(i32((self->ipJ+(double)(iJ)))&i32(MJ)))*tat<double>(self->winJ,iJ)));

tset<double>(imJ,iJ,0.0);
}}
XPV_fft(self,reJ,imJ,false);
{int kJ=0;for(;((double)(kJ)<=hJ);(void)((kJ++))){double aJ=tat<double>(reJ,kJ);double bJ=tat<double>(imJ,kJ);double phJ=std::atan2(bJ,aJ);

double tJ=(phJ-tat<double>(self->lphJ,kJ));

tset<double>(self->lphJ,kJ,phJ);

(tJ-=((double)(kJ)*exJ));

double qJ=std::trunc((tJ/3.141592653589793));

if((qJ>=0.0)){(qJ+=(double)((i32(qJ)&1)));
}else {(qJ-=(double)((i32(qJ)&1)));
}

(tJ-=(3.141592653589793*qJ));

tset<double>(self->amJ,kJ,(2.0*std::sqrt(((aJ*aJ)+(bJ*bJ)))));

tset<double>(self->afJ,kJ,((double)(kJ)+(((double)(osJ)*tJ)/TWJ)));
}}
tfill<double>(reJ,0.0);
tfill<double>(imJ,0.0);
{int sJ=0;for(;(sJ<2);(void)((sJ++))){double rJ=(tru(sJ)?r2J:r1J);double gJ=(tru(sJ)?g2J:g1J);V SPJ=at(self->spJ,sJ);

if((!(gJ>0.0))){continue;}

V smJ=self->smJ;V sfJ=self->sfJ;

tfill<double>(smJ,0.0);

tfill<double>(sfJ,0.0);

{int kJ=1;for(;((double)(kJ)<=hJ);(void)((kJ++))){double jJ=roundj(((double)(kJ)*rJ));

if(((jJ>0.0)&&(jJ<=hJ))){double vJ=tat<double>(self->amJ,kJ);

[&]{const V&a_=smJ;const int i_=i32(jJ);auto o_=tat<double>(a_,i_);auto n_=(o_+(vJ*vJ));tset<double>(a_,i_,n_);return n_;}();

tset<double>(sfJ,i32(jJ),(tat<double>(self->afJ,kJ)*rJ));
}
}}

{int kJ=1;for(;((double)(kJ)<=hJ);(void)((kJ++))){double pJ=((tat<double>(SPJ,kJ)+(((tru(tat<double>(sfJ,kJ))?(tat<double>(sfJ,kJ)-(double)(kJ)):0.0)*TWJ)/(double)(osJ)))+((double)(kJ)*exJ));

(pJ-=(TWJ*std::floor((pJ/TWJ))));

tset<double>(SPJ,kJ,pJ);

double mgJ=(std::sqrt(tat<double>(smJ,kJ))*gJ);

if(tru(mgJ)){[&]{const V&a_=reJ;const int i_=kJ;auto o_=tat<double>(a_,i_);auto n_=(o_+(mgJ*std::cos(pJ)));tset<double>(a_,i_,n_);return n_;}();

[&]{const V&a_=imJ;const int i_=kJ;auto o_=tat<double>(a_,i_);auto n_=(o_+(mgJ*std::sin(pJ)));tset<double>(a_,i_,n_);return n_;}();
}
}}
}}
XPV_fft(self,reJ,imJ,true);
V OJ=self->outJ;double L2J=((2.0*NJ)-1.0);double scJ=(2.0/(hJ*(double)(osJ)));
{int iJ=0;for(;((double)(iJ)<NJ);(void)((iJ++))){[&]{const V&a_=OJ;const int i_=(i32((self->opJ+(double)(iJ)))&i32(L2J));auto o_=tat<double>(a_,i_);auto n_=(o_+((tat<double>(self->winJ,iJ)*tat<double>(reJ,iJ))*scJ));tset<double>(a_,i_,n_);return n_;}();
}}
}
static double XPV_run(XPV*self,double xJ,double r1J,double g1J,double r2J,double g2J){tset<float>(self->inbJ,i32(self->ipJ),xJ);
(self->ipJ=(double)((i32((self->ipJ+1.0))&i32((self->NJ-1.0)))));
if([&]{auto l_=(++self->cntJ);auto s_=self->HJ;return (l_>=s_);}()){(self->cntJ=0.0);

XPV_frame(self,r1J,g1J,r2J,g2J);
}
V OJ=self->outJ;double yJ=tat<double>(OJ,i32(self->opJ));
tset<double>(OJ,i32(self->opJ),0.0);
(self->opJ=(double)((i32((self->opJ+1.0))&i32(((2.0*self->NJ)-1.0)))));
return yJ;return NaN;}
static V new_XDiv(double srJ){auto*self=new XDiv();V me_(K::Obj,self);{(self->f1J=new_TriBQ());
(self->f2J=new_TriBQ());
TriBQ_set(O<TriBQ>(self->f1J),0.0,320.0,0.707,0.0,srJ);
TriBQ_set(O<TriBQ>(self->f2J),0.0,320.0,0.707,0.0,srJ);
(self->hcJ=(1.0-std::exp(((((double)((-2))*3.141592653589793)*40.0)/srJ))));
(self->hzJ=0.0);
(self->envJ=0.0);
(self->eaJ=(1.0-std::exp(((double)((-1))/(0.003*srJ)))));
(self->erJ=(1.0-std::exp(((double)((-1))/(0.09*srJ)))));
(self->hiJ=0.0);
(self->s1J=1.0);
(self->s2J=1.0);
(self->y1J=0.0);
(self->y2J=0.0);
(self->slJ=(1.0-std::exp(((((double)((-2))*3.141592653589793)*1800.0)/srJ))));
(self->o1J=0.0);
(self->o2J=0.0);
}return me_;}
static void XDiv_run(XDiv*self,double xJ){(self->hzJ+=((xJ-self->hzJ)*self->hcJ));
double fJ=TriBQ_run(O<TriBQ>(self->f2J),TriBQ_run(O<TriBQ>(self->f1J),(xJ-self->hzJ)));double aJ=((fJ<0.0)?(-fJ):fJ);
(self->envJ+=((aJ-self->envJ)*((aJ>self->envJ)?self->eaJ:self->erJ)));
double thJ=((self->envJ*0.2)+0.0004);
if(((!tru(self->hiJ))&&(fJ>thJ))){(self->hiJ=1.0);

(self->s1J=(-self->s1J));

if((self->s1J>0.0)){(self->s2J=(-self->s2J));
}
}else {if((tru(self->hiJ)&&(fJ<(-thJ)))){(self->hiJ=0.0);
}
}
(self->y1J+=((self->s1J-self->y1J)*self->slJ));
(self->y2J+=((self->s2J-self->y2J)*self->slJ));
(self->o1J=(self->y1J*self->envJ));
(self->o2J=(self->y2J*self->envJ));
}
static V new_XOS(double srJ){auto*self=new XOS();V me_(K::Obj,self);{double s4J=(srJ*4.0);
(self->uJ=arrOf({new_TriBQ(),new_TriBQ()}));
(self->dJ=arrOf({new_TriBQ(),new_TriBQ()}));
{V z_(aconcat(self->uJ,self->dJ));for(int y_=0;y_<len(z_);y_++){V bJ=at(z_,y_);{TriBQ_set(O<TriBQ>(bJ),0.0,minj((srJ*0.21),18000.0),0.6,0.0,s4J);
}}}
}return me_;}
static double XOS_run(XOS*self,double xJ,double kJ){double yJ=0.0;
{int jJ=0;for(;(jJ<4);(void)((jJ++))){double vJ=(tru(jJ)?0.0:(xJ*4.0));

(vJ=TriBQ_run(O<TriBQ>(at(self->uJ,1)),TriBQ_run(O<TriBQ>(at(self->uJ,0)),vJ)));

(vJ=std::tanh((vJ*kJ)));

(vJ=TriBQ_run(O<TriBQ>(at(self->dJ,1)),TriBQ_run(O<TriBQ>(at(self->dJ,0)),vJ)));

if((!tru(jJ))){(yJ=vJ);
}
}}
return yJ;return NaN;}
static V new_HxAurora(){auto*self=new HxAurora();V me_(K::Obj,self);{double srJ=G().sr;
(self->srJ=srJ);
(self->sndJ=(double)((-1)));
(self->nJ=0.0);
(self->rsJ=246813579.0);
(self->RJ=new_XRing((double)((int32_t)((uint32_t)1<<(18&31)))));
(self->RLJ=new_XRing((double)((int32_t)((uint32_t)1<<(16&31)))));
(self->RFJ=new_XRing((double)((int32_t)((uint32_t)1<<(16&31)))));
(self->RDJ=new_XRing((double)((int32_t)((uint32_t)1<<(18&31)))));
(self->RPJ=new_XRing((double)((int32_t)((uint32_t)1<<(16&31)))));
(self->vJ=arrOf({new_XVoice(),new_XVoice(),new_XVoice()}));
(self->fdnJ=new_XFDN(srJ));
(self->fkeyJ=V(""));
(self->aa1J=new_TriBQ());
(self->aa2J=new_TriBQ());
TriBQ_set(O<TriBQ>(self->aa1J),0.0,(srJ*0.2),0.707,0.0,srJ);
TriBQ_set(O<TriBQ>(self->aa2J),0.0,(srJ*0.2),0.707,0.0,srJ);
(self->lp1J=new_TriBQ());
TriBQ_set(O<TriBQ>(self->lp1J),0.0,7000.0,0.707,0.0,srJ);
(self->svfJ=arrOf({new_XSVF(),new_XSVF(),new_XSVF()}));
(self->ohJ=new_TriBQ());
TriBQ_set(O<TriBQ>(self->ohJ),1.0,1800.0,0.7,0.0,srJ);
(self->efJ=0.0);
(self->esJ=0.0);
(self->epJ=0.0);
(self->envJ=0.0);
(self->lastJ=(double)((-1000000000)));
(self->onsetJ=0.0);
(self->onsJ=mkArr());
(self->PJ=0.6);
(self->f0J=196.0);
(self->rf0J=0.0);
(self->ageJ=1000000000.0);
(self->tkJ=0.0);
(self->gageJ=0.0);
(self->swJ=0.0);
(self->grJ=mkArr());
(self->lfoJ=mkT<double>(16.0));
(self->zJ=mkT<double>(16.0));
(self->resJ=mkArr());
{int iJ=0;for(;(iJ<4);(void)((iJ++))){A(self->resJ)->a.push_back([&]{auto*q_=new Ob163();V v_(K::Obj,q_);q_->c1J=0.0;q_->c2J=0.0;q_->gJ=0.0;q_->y1J=0.0;q_->y2J=0.0;return v_;}());
}}
(self->frzJ=mkT<float>(roundj((srJ*1.2))));
(self->frzOnJ=0.0);
(self->frzLvlJ=0.0);
(self->quietJ=0.0);
(self->playedJ=0.0);
(self->rhJ=arrOf({[&]{auto*q_=new Ob165();V v_(K::Obj,q_);q_->sJ=0.0;q_->aJ=0.0;q_->initJ=0.0;return v_;}(),[&]{auto*q_=new Ob165();V v_(K::Obj,q_);q_->sJ=0.0;q_->aJ=0.0;q_->initJ=0.0;return v_;}()}));
(self->slJ=[&]{auto*q_=new Ob167();V v_(K::Obj,q_);q_->lenJ=0.0;q_->ageJ=0.0;q_->stJ=0.0;q_->actJ=0.0;q_->panJ=0.5;return v_;}());
(self->burstJ=0.0);
(self->feJ=0.0);
(self->fbmJ=0.0);
(self->phJ=0.0);
(self->ph2J=0.5);
(self->phcJ=0.0);
(self->apJ=mkArr());
{int iJ=0;for(;(iJ<12);(void)((iJ++))){A(self->apJ)->a.push_back([&]{auto*q_=new Ob169();V v_(K::Obj,q_);q_->x1J=0.0;q_->y1J=0.0;return v_;}());
}}
(self->oLJ=0.0);
(self->oRJ=0.0);
(self->insJ=0.0);
(self->x2J=mkT<float>(900.0));
(self->d2J=mkT<float>(400.0));
(self->pvJ=new_XPV(4096.0));
(self->dvJ=new_XDiv(srJ));
(self->osJ=new_XOS(srJ));
(self->uhJ=0.0);
(self->ucJ=(1.0-std::exp(((((double)((-2))*3.141592653589793)*20.0)/srJ))));
(self->RL2J=new_XRing((double)((int32_t)((uint32_t)1<<(16&31)))));
(self->aa3J=new_TriBQ());
(self->aa4J=new_TriBQ());
TriBQ_set(O<TriBQ>(self->aa3J),0.0,(srJ*0.11),0.707,0.0,srJ);
TriBQ_set(O<TriBQ>(self->aa4J),0.0,(srJ*0.11),0.707,0.0,srJ);
(self->thJ=arrOf({new_TriBQ(),new_TriBQ()}));
(self->tlJ=arrOf({new_TriBQ(),new_TriBQ()}));
TriBQ_set(O<TriBQ>(at(self->tlJ,0)),0.0,13000.0,0.707,0.0,srJ);
TriBQ_set(O<TriBQ>(at(self->tlJ,1)),0.0,13000.0,0.707,0.0,srJ);
(self->pendJ=(double)((-1)));
(self->xgJ=1.0);
}return me_;}
static double HxAurora_rnd(HxAurora*self){double xJ=self->rsJ;
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(13&31)));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^i32((double)((uint32_t)i32(xJ)>>(17&31))));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(5&31)));xJ=(double)(n_);return n_;}();
(self->rsJ=(double)((uint32_t)i32(xJ)>>(0&31)));
return (self->rsJ/4294967296.0);return NaN;}
static double HxAurora_hann(HxAurora*self,double tJ){return (0.5-(0.5*std::cos(((2.0*3.141592653589793)*tJ))));return NaN;}
static void HxAurora_capFrz(HxAurora*self){int NJ=T<float>(self->frzJ)->n;V RJ=self->RJ;double offJ=roundj((0.16*self->srJ));
{int iJ=0;for(;(iJ<NJ);(void)((iJ++))){tset<float>(self->frzJ,iJ,tat<float>(O<XRing>(RJ)->bJ,(i32((((O<XRing>(RJ)->wJ-offJ)-(double)(NJ))+(double)(iJ)))&i32(O<XRing>(RJ)->MJ))));
}}
(self->frzOnJ=1.0);
(self->playedJ=0.0);
(self->grJ=mkArr());
}
static void HxAurora_fset(HxAurora*self,double sizeJ,double t60J,double dampJ,double modJ){V kJ=add(add(add(add([&]{auto l_=V(add(V(sizeJ),V("|")));auto s_=V(V(fixed(t60J,2)));return add(l_,s_);}(),V("|")),V(dampJ)),V("|")),V(modJ));
if((!seq(kJ,self->fkeyJ))){(self->fkeyJ=kJ);

XFDN_set(O<XFDN>(self->fdnJ),V(sizeJ),V(t60J),V(dampJ),modJ);
}
}
static void HxAurora_reset(HxAurora*self){XFDN_clear(O<XFDN>(self->fdnJ));
XRing_clear(O<XRing>(self->RDJ));
XRing_clear(O<XRing>(self->RPJ));
XRing_clear(O<XRing>(self->RFJ));
(self->grJ=mkArr());
(self->frzOnJ=0.0);
(self->frzLvlJ=0.0);
(self->playedJ=0.0);
(self->burstJ=0.0);
(self->fbmJ=0.0);
(self->swJ=0.0);
tfill<double>(self->zJ,0.0);
(self->q1J=V::null());
(self->q2J=V::null());
(self->q3J=V::null());
(self->q4J=V::null());
(self->q5J=V::null());
(self->q6J=V::null());
{V z_(self->vJ);for(int y_=0;y_<len(z_);y_++){V vJ=at(z_,y_);{(O<XVoice>(vJ)->stJ=0.0);

(O<XVoice>(vJ)->phJ=0.0);
}}}
{V z_(self->apJ);for(int y_=0;y_<len(z_);y_++){V pJ=at(z_,y_);{(O<Ob169>(pJ)->x1J=0.0);

(O<Ob169>(pJ)->y1J=0.0);
}}}
{V z_(self->rhJ);for(int y_=0;y_<len(z_);y_++){V hJ=at(z_,y_);{(O<Ob165>(hJ)->initJ=0.0);
}}}
(O<Ob167>(self->slJ)->lenJ=0.0);
(self->fkeyJ=V(""));
TriBQ_set(O<TriBQ>(self->lp1J),0.0,7000.0,0.707,0.0,self->srJ);
XPV_clear(O<XPV>(self->pvJ));
XRing_clear(O<XRing>(self->RL2J));
int hfJ=((self->sndJ==13.0)?25:(tru(at(g_AXI,i32(self->sndJ)))?35:80));
TriBQ_set(O<TriBQ>(at(self->thJ,0)),1.0,(double)(hfJ),0.707,0.0,self->srJ);
TriBQ_set(O<TriBQ>(at(self->thJ,1)),1.0,(double)(hfJ),0.707,0.0,self->srJ);
}
static void HxAurora_track(HxAurora*self){V RJ=self->RJ;V bJ=O<XRing>(RJ)->bJ;double MJ=O<XRing>(RJ)->MJ;double wJ=O<XRing>(RJ)->wJ;int nJ=480;double mxJ=minj(300.0,std::floor(((self->srJ/2.0)/70.0)));double mnJ=std::floor(((self->srJ/2.0)/1100.0));V xJ=self->x2J;V dJ=self->d2J;
{int iJ=0;for(;((double)(iJ)<(((double)(nJ)+mxJ)+2.0));(void)((iJ++))){double pJ=(wJ-(2.0*((((double)(nJ)+mxJ)+2.0)-(double)(iJ))));

tset<float>(xJ,iJ,(0.5*(tat<float>(bJ,(i32(pJ)&i32(MJ)))+tat<float>(bJ,(i32((pJ+1.0))&i32(MJ))))));
}}
double runJ=0.0;double tauJ=(double)((-1));
{int tJ=1;for(;((double)(tJ)<=mxJ);(void)((tJ++))){double sJ=0.0;

{int iJ=0;for(;(iJ<nJ);(void)((iJ+=2))){double vJ=(tat<float>(xJ,iJ)-tat<float>(xJ,(iJ+tJ)));

(sJ+=(vJ*vJ));
}}

(runJ+=sJ);

tset<float>(dJ,tJ,((runJ>0.0)?((sJ*(double)(tJ))/runJ):1.0));
}}
{double tJ=mnJ;for(;(tJ<mxJ);(void)((tJ++))){if(((tat<float>(dJ,i32(tJ))<0.18)&&(tat<float>(dJ,i32(tJ))<=tat<float>(dJ,i32((tJ+1.0)))))){(tauJ=tJ);

break;}
}}
if((tauJ>0.0)){double aJ=tat<float>(dJ,i32((tauJ-1.0)));double cJ=tat<float>(dJ,i32((tauJ+1.0)));double denJ=((aJ-(2.0*tat<float>(dJ,i32(tauJ))))+cJ);double shJ=(tru(denJ)?((aJ-cJ)/(2.0*denJ)):0.0);

(self->f0J=((self->srJ/2.0)/(tauJ+shJ)));
}
}
static void HxAurora_detect(HxAurora*self,double sJ){double srJ=self->srJ;double tJ=(self->nJ/srJ);double hpJ=TriBQ_run(O<TriBQ>(self->ohJ),sJ);double aJ=((hpJ<0.0)?(-hpJ):hpJ);double AJ=((sJ<0.0)?(-sJ):sJ);
(self->envJ+=((AJ-self->envJ)*((AJ>self->envJ)?0.2:0.0008)));
(self->efJ+=((aJ-self->efJ)*((aJ>self->efJ)?0.5:0.004)));
(self->esJ+=((self->efJ-self->esJ)*0.00035));
double riseJ=(self->efJ-self->epJ);
(self->epJ=self->efJ);
(self->onsetJ=0.0);
if(((((self->efJ>(self->esJ*1.35))&&(self->efJ>0.002))&&(riseJ>0.0))&&((tJ-self->lastJ)>0.09))){if((self->lastJ>0.0)){double ioiJ=(tJ-self->lastJ);

if((ioiJ<2.2)){A(self->onsJ)->a.push_back(V(ioiJ));

if(((int)A(self->onsJ)->a.size()>8)){shift(self->onsJ);
}
}
}

(self->lastJ=tJ);

(self->onsetJ=1.0);

(self->ageJ=0.0);

if(((int)A(self->onsJ)->a.size()>=3)){V cJ=sortA(mapA(self->onsJ,[&](const auto&p0_,const auto&p1_)->double{double vJ=num(V(p0_));{double pJ=vJ;
while((pJ<0.33)){(pJ*=2.0);
}
while((pJ>=0.8)){(pJ/=2.0);
}
return pJ;return NaN;}}),[&](const auto&p0_,const auto&p1_)->double{double xJ=num(V(p0_));double yJ=num(V(p1_));{return (xJ-yJ);}});

(self->PJ+=((num(at(cJ,((int)A(cJ)->a.size()>>(1&31))))-self->PJ)*0.5));
}
}
(self->ageJ++);
}
static void HxAurora_grains(HxAurora*self,V srcJ,V frzJ){double glJ=0.0;double grJ=0.0;
{int iJ=((int)A(self->grJ)->a.size()-1);for(;(iJ>=0);(void)((iJ--))){V GJ=at(self->grJ,iJ);double eJ=HxAurora_hann(self,(O<Ob180>(GJ)->ageJ/O<Ob180>(GJ)->lenJ));

double vJ=NaN;

if(tru(frzJ)){double ipJ=std::floor(O<Ob180>(GJ)->pJ);double frJ=(O<Ob180>(GJ)->pJ-ipJ);

(vJ=(((tat<float>(frzJ,i32(ipJ))*(1.0-frJ))+(tat<float>(frzJ,i32((ipJ+1.0)))*frJ))*eJ));
}else {(vJ=(XRing_at(O<XRing>((tru(O<Ob180>(GJ)->qJ)?self->RL2J:srcJ)),V(O<Ob180>(GJ)->pJ))*eJ));
}

(O<Ob180>(GJ)->pJ+=O<Ob180>(GJ)->rJ);

(O<Ob180>(GJ)->ageJ++);

(glJ+=(vJ*(1.0-O<Ob180>(GJ)->panJ)));

(grJ+=(vJ*O<Ob180>(GJ)->panJ));

if((O<Ob180>(GJ)->ageJ>=O<Ob180>(GJ)->lenJ)){splice(self->grJ,iJ,1);
}
}}
(self->glJ=glJ);
(self->gRJ=grJ);
}
static double HxAurora_rev(HxAurora*self,double LsJ,double rateJ){double rvJ=0.0;
{int hJ=0;for(;(hJ<2);(void)((hJ++))){V HJ=at(self->rhJ,hJ);

if((!tru(O<Ob165>(HJ)->initJ))){(O<Ob165>(HJ)->initJ=1.0);

(O<Ob165>(HJ)->aJ=(double)((tru(hJ)?(i32(LsJ)>>(1&31)):0)));

(O<Ob165>(HJ)->sJ=(O<XRing>(self->RJ)->wJ-1.0));
}

if((O<Ob165>(HJ)->aJ>=LsJ)){(O<Ob165>(HJ)->aJ=0.0);

(O<Ob165>(HJ)->sJ=(O<XRing>(self->RJ)->wJ-1.0));
}

[&]{auto o_=rvJ;auto n_=(o_+[&]{auto l_=XRing_at(O<XRing>(self->RJ),V((O<Ob165>(HJ)->sJ-(O<Ob165>(HJ)->aJ*rateJ))));auto s_=HxAurora_hann(self,(O<Ob165>(HJ)->aJ/LsJ));return (l_*s_);}());rvJ=n_;return n_;}();

(O<Ob165>(HJ)->aJ++);
}}
return rvJ;return NaN;}
static void HxAurora_step(HxAurora*self,double sndJ,double sJ,double cJ,double mJ,bool holdJ){double srJ=self->srJ;V vJ=self->vJ;V FJ=self->fdnJ;
switch(i32(sndJ)){case 0:{{HxAurora_fset(self,1.5,(holdJ?99.0:(7.0+(5.0*mJ))),7000.0,2.0);
[&]{const V&a_=self->lfoJ;const int i_=0;auto o_=tat<double>(a_,i_);auto n_=(o_+(((2.0*3.141592653589793)*(0.025+(0.22*mJ)))/srJ));tset<double>(a_,i_,n_);return n_;}();
double cuJ=(0.5+(0.5*std::sin(tat<double>(self->lfoJ,0))));
double gsJ=(0.2+(0.55*cJ));double shJ=[&]{double a0_=TriBQ_run(O<TriBQ>(self->lp1J),((sJ*0.5)+(self->fbmJ*0.6)));double a1_=2.0;double a2_=(cuJ*gsJ);double a3_=2.9966;double a4_=(((1.0-cuJ)*0.7)*gsJ);return XPV_run(O<XPV>(self->pvJ),a0_,a1_,a2_,a3_,a4_);}();
XFDN_run(O<XFDN>(FJ),((holdJ?0.0:(sJ*0.45))+shJ));
(self->fbmJ=((O<XFDN>(FJ)->LJ+O<XFDN>(FJ)->RJ)*0.5));
(self->oLJ=O<XFDN>(FJ)->LJ);
(self->oRJ=O<XFDN>(FJ)->RJ);
(self->insJ=0.0);
break;}}
case 1:{{if(tru(self->onsetJ)){(self->swJ*=0.3);
}
(self->swJ+=((1.0-self->swJ)*(1.0/((0.12+(0.35*mJ))*srJ))));
if(((!tru(self->rf0J))||(std::fabs((self->f0J-self->rf0J))>(self->f0J*0.01)))){(self->rf0J=self->f0J);

V hsJ=arrOf({V((double)(2)),V((double)(3)),V((double)(4)),V((double)(6))});

{int iJ=0;for(;(iJ<4);(void)((iJ++))){double fJ=minj((self->f0J*num(at(hsJ,iJ))),9000.0);double wJ=(((2.0*3.141592653589793)*fJ)/srJ);double bwJ=(4.0+(fJ*0.002));double rJ=std::exp((((-3.141592653589793)*bwJ)/srJ));V RzJ=at(self->resJ,iJ);

(O<Ob163>(RzJ)->c1J=((2.0*rJ)*std::cos(wJ)));

(O<Ob163>(RzJ)->c2J=((-rJ)*rJ));

(O<Ob163>(RzJ)->gJ=(((1.0-rJ)*2.0)*std::sin(wJ)));
}}
}
double rsJ=0.0;
{int iJ=0;for(;(iJ<4);(void)((iJ++))){V RzJ=at(self->resJ,iJ);double yJ=(((O<Ob163>(RzJ)->c1J*O<Ob163>(RzJ)->y1J)+(O<Ob163>(RzJ)->c2J*O<Ob163>(RzJ)->y2J))+(O<Ob163>(RzJ)->gJ*sJ));

(O<Ob163>(RzJ)->y2J=O<Ob163>(RzJ)->y1J);

(O<Ob163>(RzJ)->y1J=yJ);

(rsJ+=(yJ*(1.0-((double)(iJ)*0.18))));
}}
double dAJ=XVoice_run(O<XVoice>(at(vJ,0)),self->RJ,(0.06+(0.14*mJ)),srJ);double dBJ=XVoice_run(O<XVoice>(at(vJ,1)),self->RJ,(-(0.05+(0.12*mJ))),srJ);double glJ=(self->swJ*(((sJ*0.35)+((dAJ+dBJ)*0.45))+(rsJ*(0.4+(1.6*cJ)))));
HxAurora_fset(self,1.0,2.6,9000.0,1.5);
XFDN_run(O<XFDN>(FJ),(glJ*0.5));
(self->oLJ=(glJ+(O<XFDN>(FJ)->LJ*0.6)));
(self->oRJ=((glJ*0.92)+(O<XFDN>(FJ)->RJ*0.6)));
(self->insJ=1.0);
break;}}
case 2:{{double TJ=((0.16+(0.5*mJ))*srJ);double ivJ=num(at(arrOf({V((double)(5)),V((double)(7)),V((double)(12))}),i32(minj(2.0,std::floor((cJ*3.0))))));double dJ=XRing_rd(O<XRing>(self->RDJ),V(TJ));double upJ=[&]{double a0_=XRing_rd(O<XRing>(self->RDJ),V((TJ-O<XPV>(self->pvJ)->NJ)));double a1_=powj(2.0,(ivJ/12.0));double a2_=1.0;double a3_=1.0;double a4_=0.0;return XPV_run(O<XPV>(self->pvJ),a0_,a1_,a2_,a3_,a4_);}();
[&]{const V&a_=self->zJ;const int i_=0;auto o_=tat<double>(a_,i_);auto n_=(o_+((upJ-tat<double>(self->zJ,0))*0.3));tset<double>(a_,i_,n_);return n_;}();
XRing_push(O<XRing>(self->RDJ),((holdJ?0.0:sJ)+(tat<double>(self->zJ,0)*(holdJ?0.96:0.62))));
(self->oLJ=(dJ*0.85));
(self->oRJ=[&]{auto l_=(XRing_rd(O<XRing>(self->RDJ),V((TJ*1.5)))*0.6);auto s_=(dJ*0.25);return (l_+s_);}());
(self->insJ=0.0);
break;}}
case 3:{{double densJ=(6.0+(44.0*mJ));
if(([&]{auto l_=HxAurora_rnd(self);auto s_=(densJ/srJ);return (l_<s_);}()&&((int)A(self->grJ)->a.size()<28))){V chJ=((cJ<0.34)?arrOf({V((double)(2))}):((cJ<0.67)?arrOf({V((double)(2)),V(1.5)}):arrOf({V((double)(2)),V((double)(3)),V((double)(4))})));double rJ=num(at(chJ,i32(std::floor([&]{auto l_=HxAurora_rnd(self);auto s_=(int)A(chJ)->a.size();return (l_*(double)(s_));}()))));double lenJ=roundj(((0.03+(0.07*HxAurora_rnd(self)))*srJ));double backJ=([&]{auto l_=roundj(((0.04+(0.6*HxAurora_rnd(self)))*srJ));auto s_=std::ceil((lenJ*rJ));return (l_+s_);}()+8.0);

A(self->grJ)->a.push_back([&]{auto*q_=new Ob180();V v_(K::Obj,q_);q_->pJ=(O<XRing>(self->RLJ)->wJ-backJ);q_->rJ=rJ;q_->lenJ=lenJ;q_->ageJ=0.0;q_->panJ=HxAurora_rnd(self);q_->qJ=V((double)(((rJ>2.5)?1:0)));return v_;}());
}
HxAurora_grains(self,self->RLJ,V::null());
double scJ=(1.4/std::sqrt((1.0+(densJ*0.06))));double glJ=(self->glJ*scJ);double grJ=(self->gRJ*scJ);
HxAurora_fset(self,1.2,2.2,8000.0,1.0);
XFDN_run(O<XFDN>(FJ),((glJ+grJ)*0.35));
(self->oLJ=(glJ+(O<XFDN>(FJ)->LJ*0.5)));
(self->oRJ=(grJ+(O<XFDN>(FJ)->RJ*0.5)));
(self->insJ=0.0);
break;}}
case 4:{{if(((i32(self->nJ)&63)==0)){TriBQ_set(O<TriBQ>(self->lp1J),0.0,(1800.0+(7000.0*(1.0-cJ))),0.6,0.0,srJ);
}
double rvJ=HxAurora_rev(self,roundj(((0.25+(0.9*mJ))*srJ)),1.0);double dkJ=TriBQ_run(O<TriBQ>(self->lp1J),rvJ);
HxAurora_fset(self,1.3,(3.0+(3.0*mJ)),6000.0,1.5);
XFDN_run(O<XFDN>(FJ),(dkJ*0.5));
(self->oLJ=((dkJ*0.6)+(O<XFDN>(FJ)->LJ*(0.4+(0.6*cJ)))));
(self->oRJ=((dkJ*0.6)+(O<XFDN>(FJ)->RJ*(0.4+(0.6*cJ)))));
(self->insJ=0.0);
break;}}
case 5:{{if(tru(self->onsetJ)){(self->burstJ=1.0);
}
(self->burstJ*=std::exp(((double)((-1))/((0.1+(0.45*mJ))*srJ))));
double upJ=XPV_run(O<XPV>(self->pvJ),sJ,2.0,1.0,1.0,0.0);
HxAurora_fset(self,1.6,(holdJ?99.0:(2.2+(3.0*cJ))),8000.0,2.5);
XFDN_run(O<XFDN>(FJ),(((sJ+(upJ*(0.3+(0.7*cJ))))*self->burstJ)*1.2));
(self->oLJ=(O<XFDN>(FJ)->LJ*1.3));
(self->oRJ=(O<XFDN>(FJ)->RJ*1.3));
(self->insJ=0.0);
break;}}
case 6:{{double dnJ=XPV_run(O<XPV>(self->pvJ),self->fbmJ,powj(2.0,((-(1.0+(11.0*cJ)))/12.0)),1.0,1.0,0.0);
HxAurora_fset(self,1.8,(holdJ?99.0:(4.0+(8.0*mJ))),3200.0,2.0);
XFDN_run(O<XFDN>(FJ),((holdJ?0.0:(sJ*0.55))+(dnJ*0.35)));
(self->fbmJ=(std::tanh(((O<XFDN>(FJ)->LJ+O<XFDN>(FJ)->RJ)*0.6))/1.2));
(self->oLJ=O<XFDN>(FJ)->LJ);
(self->oRJ=O<XFDN>(FJ)->RJ);
(self->insJ=0.0);
break;}}
case 7:{{V subsJ=arrOf({V(0.5),V((1.0/3.0)),V(0.25),V((1.0/6.0)),V(0.125)});double subJ=num(at(subsJ,i32(minj(4.0,std::floor((mJ*5.0))))));
(self->phJ+=(1.0/((self->PJ*subJ)*srJ)));
if((self->phJ>=1.0)){(self->phJ-=1.0);
}
double shJ=(1.0+(8.0*cJ));
(self->oLJ=((sJ*powj((0.5+(0.5*std::cos(((2.0*3.141592653589793)*self->phJ)))),shJ))*1.4));
(self->oRJ=((sJ*powj((0.5+(0.5*std::cos(((2.0*3.141592653589793)*(self->phJ+0.5))))),shJ))*1.4));
(self->insJ=1.0);
break;}}
case 8:{{double nlJ=0.0;double nrJ=0.0;
double depJ=((0.0006+(0.0035*cJ))*srJ);double rateJ=(0.08+(0.9*mJ));
{int iJ=0;for(;(iJ<6);(void)((iJ++))){[&]{const V&a_=self->lfoJ;const int i_=iJ;auto o_=tat<double>(a_,i_);auto n_=(o_+((((2.0*3.141592653589793)*rateJ)*(0.7+(0.23*(double)(iJ))))/srJ));tset<double>(a_,i_,n_);return n_;}();

double mdJ=((std::sin(tat<double>(self->lfoJ,iJ))*0.6)+(std::sin(((tat<double>(self->lfoJ,iJ)*0.37)+(double)(iJ)))*0.4));double dJ=(((0.007+(0.0032*(double)(iJ)))*srJ)+(mdJ*depJ));double xJ=XRing_rd(O<XRing>(self->RJ),V(dJ));double pJ=((tru((iJ%2))?0.8:0.2)+((iJ<2)?0.0:((iJ<4)?0.1:(-0.1))));

(nlJ+=(xJ*(1.0-pJ)));

(nrJ+=(xJ*pJ));
}}
(self->oLJ=((sJ*0.55)+(nlJ*0.38)));
(self->oRJ=((sJ*0.55)+(nrJ*0.38)));
(self->insJ=1.0);
break;}}
case 9:{{(self->phJ+=((0.02+(0.35*mJ))/srJ));
if((self->phJ>=1.0)){(self->phJ-=1.0);
}
double fbJ=(cJ*0.75);
double yAJ=0.0;double yBJ=0.0;
{int chJ=0;for(;(chJ<2);(void)((chJ++))){double ppJ=fmodj((self->phJ+((double)(chJ)*0.5)),1.0);double fJ=(60.0*powj(2.0,(ppJ*7.5)));double wvJ=std::sin((3.141592653589793*ppJ));double tnJ=std::tan(((3.141592653589793*minj(fJ,(srJ*0.45)))/srJ));double aaJ=((tnJ-1.0)/(tnJ+1.0));

double xJ=(sJ+(tat<double>(self->zJ,(2+chJ))*fbJ));

{int kJ=0;for(;(kJ<6);(void)((kJ++))){V AJ=at(self->apJ,i32((((double)(chJ)*6.0)+(double)(kJ))));double yJ=(((aaJ*xJ)+O<Ob169>(AJ)->x1J)-(aaJ*O<Ob169>(AJ)->y1J));

(O<Ob169>(AJ)->x1J=xJ);

(O<Ob169>(AJ)->y1J=yJ);

(xJ=yJ);
}}

tset<double>(self->zJ,(2+chJ),xJ);

if(tru(chJ)){(yBJ=(xJ*wvJ));
}else {(yAJ=(xJ*wvJ));
}
}}
(self->oLJ=(((sJ+yAJ)+yBJ)*0.6));
(self->oRJ=(((sJ+(yAJ*0.4))+(yBJ*1.6))*0.6));
(self->insJ=1.0);
break;}}
case 10:{{if(tru(self->onsetJ)){(self->gageJ=0.0);
}
(self->gageJ++);
double TJ=((0.3+(2.7*mJ))*srJ);double uJ=minj(1.0,(self->gageJ/TJ));double smJ=((uJ*uJ)*(3.0-(2.0*uJ)));double yJ=XVoice_run(O<XVoice>(at(vJ,0)),self->RJ,((-(1.0+(11.0*cJ)))*smJ),srJ);
(self->oLJ=yJ);
(self->oRJ=yJ);
(self->insJ=1.0);
break;}}
case 11:{{double ratJ=num(at(arrOf({V(0.5),V(1.5),V((double)(2)),V(2.5),V((double)(3)),V(3.5),V(4.2)}),i32(minj(6.0,std::floor((cJ*7.0))))));
[&]{const V&a_=self->lfoJ;const int i_=7;auto o_=tat<double>(a_,i_);auto n_=(o_+(((2.0*3.141592653589793)*(0.2+(5.0*mJ)))/srJ));tset<double>(a_,i_,n_);return n_;}();
double fcJ=((self->f0J*ratJ)*(1.0+((0.004*mJ)*std::sin(tat<double>(self->lfoJ,7)))));
(self->phcJ+=(((2.0*3.141592653589793)*fcJ)/srJ));
if((self->phcJ>6.2832)){(self->phcJ-=6.2832);
}
(self->ph2J+=((((2.0*3.141592653589793)*fcJ)*1.003)/srJ));
if((self->ph2J>6.2832)){(self->ph2J-=6.2832);
}
double rlJ=(sJ*std::sin(self->phcJ));double rrJ=(sJ*std::sin(self->ph2J));
HxAurora_fset(self,1.0,1.8,7000.0,1.0);
XFDN_run(O<XFDN>(FJ),((rlJ+rrJ)*0.25));
(self->oLJ=((rlJ*1.1)+(O<XFDN>(FJ)->LJ*0.4)));
(self->oRJ=((rrJ*1.1)+(O<XFDN>(FJ)->RJ*0.4)));
(self->insJ=1.0);
break;}}
case 12:{{V VJ=arrOf({arrOf({V((double)(800)),V((double)(1150)),V((double)(2900))}),arrOf({V((double)(400)),V((double)(1600)),V((double)(2700))}),arrOf({V((double)(300)),V((double)(2300)),V((double)(3000))}),arrOf({V((double)(450)),V((double)(800)),V((double)(2830))}),arrOf({V((double)(325)),V((double)(700)),V((double)(2700))})});
[&]{const V&a_=self->lfoJ;const int i_=8;auto o_=tat<double>(a_,i_);auto n_=(o_+(((2.0*3.141592653589793)*(0.05+(0.6*mJ)))/srJ));tset<double>(a_,i_,n_);return n_;}();
double ctlJ=minj(0.999,maxj(0.0,(((self->envJ*3.2)+(0.25*std::sin(tat<double>(self->lfoJ,8))))+0.1)));double vpJ=(ctlJ*4.0);double i0J=std::floor(vpJ);double frJ=(vpJ-i0J);double i1J=minj(4.0,(i0J+1.0));
if(((i32(self->nJ)&15)==0)){{int fJ=0;for(;(fJ<3);(void)((fJ++))){XSVF_set(O<XSVF>(at(self->svfJ,fJ)),((num(at(at(VJ,i32(i0J)),fJ))*(1.0-frJ))+(num(at(at(VJ,i32(i1J)),fJ))*frJ)),(5.0+(15.0*cJ)),srJ);
}}
}
double yJ=0.0;
V ggJ=arrOf({V((double)(1)),V(0.75),V(0.45)});double kqJ=(1.0/(5.0+(15.0*cJ)));
{int fJ=0;for(;(fJ<3);(void)((fJ++))){XSVF_run(O<XSVF>(at(self->svfJ,fJ)),sJ);

(yJ+=((O<XSVF>(at(self->svfJ,fJ))->bpJ*num(at(ggJ,fJ)))*kqJ));
}}
(self->oLJ=(yJ*3.0));
(self->oRJ=(yJ*3.0));
(self->insJ=1.0);
break;}}
case 13:{{if(((i32(self->nJ)&63)==0)){TriBQ_set(O<TriBQ>(self->lp1J),0.0,(300.0+(900.0*mJ)),0.707,0.0,srJ);
}
V DJ=self->dvJ;
XDiv_run(O<XDiv>(DJ),sJ);
double subJ=TriBQ_run(O<TriBQ>(self->lp1J),((O<XDiv>(DJ)->o1J*0.9)+(O<XDiv>(DJ)->o2J*(0.25+(0.9*cJ)))));
(subJ=(std::tanh((subJ*1.6))*0.7));
(self->oLJ=(subJ*1.3));
(self->oRJ=(subJ*1.3));
(self->insJ=0.0);
break;}}
case 14:{{if((self->envJ>0.02)){(self->playedJ=1.0);

(self->quietJ=0.0);
}else {if((self->envJ<0.006)){(self->quietJ++);
}
}
if((((tru(self->playedJ)&&(self->quietJ>(0.14*srJ)))&&(!tru(self->frzOnJ)))||((holdJ&&(!tru(self->frzOnJ)))&&(self->envJ>0.01)))){HxAurora_capFrz(self);
}
if(tru(self->frzOnJ)){int tgJ=(((self->envJ>0.02)&&(!holdJ))?0:1);

(self->frzLvlJ+=(((double)(tgJ)-self->frzLvlJ)*(((double)(tgJ)>self->frzLvlJ)?0.00008:0.0003)));

if(((self->frzLvlJ<0.0005)&&(tgJ==0))){(self->frzOnJ=0.0);
}

if((((int)A(self->grJ)->a.size()<6)&&[&]{auto l_=HxAurora_rnd(self);auto s_=(12.0/srJ);return (l_<s_);}())){int NJ=T<float>(self->frzJ)->n;double lenJ=roundj(((0.18+(0.15*HxAurora_rnd(self)))*srJ));V ratesJ=arrOf({V((double)(1)),V(1.004),V(0.996),V(((cJ>0.5)?2.0:1.5))});double rJ=num(at(ratesJ,i32(std::floor((HxAurora_rnd(self)*4.0)))));

A(self->grJ)->a.push_back([&]{auto*q_=new Ob180();V v_(K::Obj,q_);q_->pJ=[&]{auto l_=HxAurora_rnd(self);auto s_=maxj(0.0,(((double)(NJ)-(lenJ*rJ))-4.0));return (l_*s_);}();q_->rJ=rJ;q_->lenJ=lenJ;q_->ageJ=0.0;q_->panJ=HxAurora_rnd(self);return v_;}());
}

HxAurora_grains(self,V::null(),self->frzJ);

double glJ=(self->glJ*self->frzLvlJ);double grJ=(self->gRJ*self->frzLvlJ);

HxAurora_fset(self,1.4,(4.0+(12.0*mJ)),7500.0,2.0);

XFDN_run(O<XFDN>(FJ),((glJ+grJ)*0.4));

(self->oLJ=((glJ*0.7)+O<XFDN>(FJ)->LJ));

(self->oRJ=((grJ*0.7)+O<XFDN>(FJ)->RJ));
}else {HxAurora_fset(self,1.4,(4.0+(12.0*mJ)),7500.0,2.0);

XFDN_run(O<XFDN>(FJ),0.0);

(self->oLJ=O<XFDN>(FJ)->LJ);

(self->oRJ=O<XFDN>(FJ)->RJ);
}
(self->insJ=0.0);
break;}}
case 15:{{double rvJ=HxAurora_rev(self,roundj(((0.3+(0.9*mJ))*srJ)),0.5);double fwJ=XVoice_run(O<XVoice>(at(vJ,0)),self->RJ,(double)((-12)),srJ);double yJ=((rvJ*(1.0-(cJ*0.6)))+((fwJ*cJ)*0.8));
HxAurora_fset(self,1.2,2.4,6000.0,1.0);
XFDN_run(O<XFDN>(FJ),(yJ*0.35));
(self->oLJ=((yJ*0.9)+(O<XFDN>(FJ)->LJ*0.5)));
(self->oRJ=((yJ*0.9)+(O<XFDN>(FJ)->RJ*0.5)));
(self->insJ=0.0);
break;}}
case 16:{{V subsJ=arrOf({V(0.5),V(0.25),V(0.125),V(0.0625)});double lenJ=maxj(64.0,roundj(((self->PJ*num(at(subsJ,i32(minj(3.0,std::floor((mJ*4.0)))))))*srJ)));V SJ=self->slJ;
if(((O<Ob167>(SJ)->ageJ>=O<Ob167>(SJ)->lenJ)||(!tru(O<Ob167>(SJ)->lenJ)))){(O<Ob167>(SJ)->lenJ=lenJ);

(O<Ob167>(SJ)->ageJ=0.0);

(O<Ob167>(SJ)->stJ=(O<XRing>(self->RJ)->wJ-lenJ));

(O<Ob167>(SJ)->actJ=((HxAurora_rnd(self)>cJ)?0.0:(1.0+std::floor((HxAurora_rnd(self)*4.0)))));

(O<Ob167>(SJ)->panJ=HxAurora_rnd(self));
}
double aJ=O<Ob167>(SJ)->ageJ;double fJ=minj(1.0,(aJ/96.0),((O<Ob167>(SJ)->lenJ-aJ)/96.0));
double yJ=NaN;
switch(i32(O<Ob167>(SJ)->actJ)){case 0:{(yJ=sJ);
break;}
case 1:{(yJ=XRing_at(O<XRing>(self->RJ),V((O<Ob167>(SJ)->stJ+aJ))));
break;}
case 2:{(yJ=XRing_at(O<XRing>(self->RJ),V((((O<Ob167>(SJ)->stJ+O<Ob167>(SJ)->lenJ)-1.0)-aJ))));
break;}
case 3:{(yJ=XRing_at(O<XRing>(self->RJ),V((O<Ob167>(SJ)->stJ+fmodj((aJ*2.0),O<Ob167>(SJ)->lenJ)))));
break;}
default:{(yJ=XRing_at(O<XRing>(self->RJ),V((O<Ob167>(SJ)->stJ+(aJ*0.5)))));
}}
if(tru(O<Ob167>(SJ)->actJ)){(yJ=((yJ*fJ)+(sJ*(1.0-fJ))));
}
(O<Ob167>(SJ)->ageJ++);
(self->oLJ=((yJ*(1.0-(0.5*O<Ob167>(SJ)->panJ)))*1.2));
(self->oRJ=((yJ*(0.5+(0.5*O<Ob167>(SJ)->panJ)))*1.2));
(self->insJ=1.0);
break;}}
case 17:{{[&]{const V&a_=self->lfoJ;const int i_=9;auto o_=tat<double>(a_,i_);auto n_=(o_+(((2.0*3.141592653589793)*0.37)/srJ));tset<double>(a_,i_,n_);return n_;}();
double TJ=(((0.28+(0.6*mJ))*srJ)+((std::sin(tat<double>(self->lfoJ,9))*0.0035)*srJ));double dJ=XRing_rd(O<XRing>(self->RDJ),V(TJ));
XRing_push(O<XRing>(self->RPJ),dJ);
double upJ=XVoice_run(O<XVoice>(at(vJ,0)),self->RPJ,0.3,srJ);
[&]{const V&a_=self->zJ;const int i_=1;auto o_=tat<double>(a_,i_);auto n_=(o_+((upJ-tat<double>(self->zJ,1))*0.25));tset<double>(a_,i_,n_);return n_;}();
XRing_push(O<XRing>(self->RDJ),((holdJ?0.0:sJ)+(tat<double>(self->zJ,1)*(holdJ?0.97:0.68))));
HxAurora_fset(self,1.5,3.5,7000.0,2.0);
XFDN_run(O<XFDN>(FJ),((dJ*0.45)*(0.3+cJ)));
(self->oLJ=((dJ*0.7)+(O<XFDN>(FJ)->LJ*(0.5+(0.8*cJ)))));
(self->oRJ=[&]{auto l_=(XRing_rd(O<XRing>(self->RDJ),V((TJ*0.62)))*0.5);auto s_=(O<XFDN>(FJ)->RJ*(0.5+(0.8*cJ)));return (l_+s_);}());
(self->insJ=0.0);
break;}}
case 18:{{if(tru(self->onsetJ)){(self->feJ=1.0);
}
(self->feJ*=std::exp(((double)((-1))/((0.06+(0.6*mJ))*srJ))));
XDiv_run(O<XDiv>(self->dvJ),sJ);
double abJ=((sJ<0.0)?(-sJ):sJ);
(self->uhJ+=((abJ-self->uhJ)*self->ucJ));
double upJ=(abJ-self->uhJ);double xJ=((sJ+(upJ*0.8))+(O<XDiv>(self->dvJ)->o1J*0.6));double fzJ=XOS_run(O<XOS>(self->osJ),xJ,(5.0+(14.0*cJ)));
if(((i32(self->nJ)&15)==0)){XSVF_set(O<XSVF>(at(self->svfJ,0)),(220.0+(6500.0*powj(self->feJ,1.6))),(1.5+(5.0*cJ)),srJ);
}
double yJ=XSVF_run(O<XSVF>(at(self->svfJ,0)),fzJ);
(self->oLJ=(yJ*0.55));
(self->oRJ=(yJ*0.55));
(self->insJ=1.0);
break;}}
case 19:{{V QJ=[&]()->V{V l_=self->q1J;return tru(l_)?l_:(self->q1J=[&]{auto*q_=new Ob193();V v_(K::Obj,q_);q_->stJ=mkArr();q_->vsJ=mkArr();q_->iJ=0.0;q_->tJ=0.0;q_->pkJ=0.0;q_->viJ=0.0;q_->dirJ=1.0;return v_;}());}();
if((!tru((int)A(O<Ob193>(QJ)->vsJ)->a.size()))){{int iJ=0;for(;(iJ<5);(void)((iJ++))){A(O<Ob193>(QJ)->vsJ)->a.push_back([&]{auto*q_=new Ob196();V v_(K::Obj,q_);q_->bJ=mkT<float>(1024.0);q_->wJ=0.0;q_->nJ=100.5;q_->lpJ=0.0;q_->gJ=0.0;q_->panJ=0.5;return v_;}());
}}
}
(O<Ob193>(QJ)->pkJ=maxj(self->envJ,(O<Ob193>(QJ)->pkJ*(holdJ?1.0:0.999985))));
if(((self->ageJ==roundj((0.055*srJ)))&&(self->envJ>0.01))){HxAurora_track(self);

double ntJ=(69.0+(12.0*std::log2((self->f0J/440.0))));double rJ=roundj(ntJ);

if(((rJ>30.0)&&(rJ<96.0))){double jJ=indexOf(O<Ob193>(QJ)->stJ,V(rJ));

if((jJ>=0.0)){splice(O<Ob193>(QJ)->stJ,i32(jJ),1);
}

A(O<Ob193>(QJ)->stJ)->a.push_back(V(rJ));

if(((int)A(O<Ob193>(QJ)->stJ)->a.size()>5)){shift(O<Ob193>(QJ)->stJ);
}
}
}
(O<Ob193>(QJ)->tJ-=(1.0/srJ));
if(((O<Ob193>(QJ)->tJ<=0.0)&&tru((int)A(O<Ob193>(QJ)->stJ)->a.size()))){(O<Ob193>(QJ)->tJ+=(self->PJ*num(at(arrOf({V(0.5),V((1.0/3.0)),V(0.25),V((1.0/6.0))}),i32(minj(3.0,std::floor((mJ*4.0))))))));

if((O<Ob193>(QJ)->tJ<=0.0)){(O<Ob193>(QJ)->tJ=0.1);
}

V ordJ=sortA(aslice(O<Ob193>(QJ)->stJ),[&](const auto&p0_,const auto&p1_)->double{double aJ=num(V(p0_));double bJ=num(V(p1_));{return (aJ-bJ);}});int LJ=(int)A(ordJ)->a.size();

(O<Ob193>(QJ)->iJ=fmodj((O<Ob193>(QJ)->iJ+1.0),((double)(LJ)*2.0)));

int ocJ=((cJ<0.34)?12:((cJ<0.67)?((O<Ob193>(QJ)->iJ>=(double)(LJ))?24:12):((O<Ob193>(QJ)->iJ>=(double)(LJ))?24:(tru((i32(O<Ob193>(QJ)->iJ)&1))?12:0))));double ntJ=(num(at(ordJ,i32(fmodj(O<Ob193>(QJ)->iJ,(double)(LJ)))))+(double)(ocJ));double fJ=minj(3600.0,(440.0*powj(2.0,((ntJ-69.0)/12.0))));V VJ=at(O<Ob193>(QJ)->vsJ,i32((O<Ob193>(QJ)->viJ=fmodj((O<Ob193>(QJ)->viJ+1.0),5.0))));double lvJ=minj(0.5,(O<Ob193>(QJ)->pkJ*1.3));

if((lvJ>0.004)){(O<Ob196>(VJ)->nJ=((srJ/fJ)-0.5));

(O<Ob196>(VJ)->gJ=(0.9965-(0.004*minj(1.0,(fJ/3600.0)))));

(O<Ob196>(VJ)->panJ=(0.5+(0.42*std::sin((O<Ob193>(QJ)->iJ*2.4)))));

double zJ=0.0;

double NJ=(std::ceil(O<Ob196>(VJ)->nJ)+2.0);

{int iJ=0;for(;((double)(iJ)<NJ);(void)((iJ++))){[&]{auto o_=zJ;auto n_=(o_+([&]{auto l_=((HxAurora_rnd(self)*2.0)-1.0);auto s_=zJ;return (l_-s_);}()*0.55));zJ=n_;return n_;}();

tset<float>(O<Ob196>(VJ)->bJ,(i32(((O<Ob196>(VJ)->wJ-1.0)-(double)(iJ)))&1023),((tat<float>(O<Ob196>(VJ)->bJ,(i32(((O<Ob196>(VJ)->wJ-1.0)-(double)(iJ)))&1023))*0.2)+((zJ*lvJ)*1.6)));
}}
}
}
double lJ=0.0;double rJ=0.0;
{V z_(O<Ob193>(QJ)->vsJ);for(int y_=0;y_<len(z_);y_++){V VJ=at(z_,y_);{double pJ=(O<Ob196>(VJ)->wJ-O<Ob196>(VJ)->nJ);double ipJ=std::floor(pJ);double frJ=(pJ-ipJ);double vJ=((tat<float>(O<Ob196>(VJ)->bJ,(i32(ipJ)&1023))*(1.0-frJ))+(tat<float>(O<Ob196>(VJ)->bJ,(i32((ipJ+1.0))&1023))*frJ));

(O<Ob196>(VJ)->lpJ+=((vJ-O<Ob196>(VJ)->lpJ)*0.62));

tset<float>(O<Ob196>(VJ)->bJ,i32(O<Ob196>(VJ)->wJ),(O<Ob196>(VJ)->lpJ*O<Ob196>(VJ)->gJ));

(O<Ob196>(VJ)->wJ=(double)((i32((O<Ob196>(VJ)->wJ+1.0))&1023)));

(lJ+=(vJ*(1.0-O<Ob196>(VJ)->panJ)));

(rJ+=(vJ*O<Ob196>(VJ)->panJ));
}}}
HxAurora_fset(self,1.5,3.4,8500.0,1.5);
XFDN_run(O<XFDN>(FJ),((lJ+rJ)*0.4));
(self->oLJ=((lJ*1.2)+(O<XFDN>(FJ)->LJ*0.7)));
(self->oRJ=((rJ*1.2)+(O<XFDN>(FJ)->RJ*0.7)));
(self->insJ=0.0);
break;}}
case 20:{{V QJ=[&]()->V{V l_=self->q2J;return tru(l_)?l_:(self->q2J=[&]{auto*q_=new Ob198();V v_(K::Obj,q_);q_->uJ=0.0;q_->bJ=0.0;return v_;}());}();double TJ=((0.5+(1.9*mJ))*srJ);double AJ=(0.55+(0.45*cJ));
(O<Ob198>(QJ)->uJ+=(1.0/TJ));
if((O<Ob198>(QJ)->uJ>=1.0)){(O<Ob198>(QJ)->uJ-=1.0);
}
auto tapJ=[&](double uJ)->double{return (40.0+(((AJ*TJ)*(1.0-std::cos(((2.0*3.141592653589793)*uJ))))/(2.0*3.141592653589793)));};double aJ=XRing_rd(O<XRing>(self->RJ),V(tapJ(O<Ob198>(QJ)->uJ)));double bJ=XRing_rd(O<XRing>(self->RJ),V(tapJ(fmodj((O<Ob198>(QJ)->uJ+0.5),1.0))));double wJ=(0.5+(0.5*std::cos(((2.0*3.141592653589793)*O<Ob198>(QJ)->uJ))));
HxAurora_fset(self,1.3,(holdJ?20.0:(2.4+(2.0*cJ))),6500.0,2.0);
XFDN_run(O<XFDN>(FJ),((aJ+bJ)*0.3));
(self->oLJ=((aJ*(0.55+(0.45*wJ)))+(O<XFDN>(FJ)->LJ*0.65)));
(self->oRJ=((bJ*(1.0-(0.45*wJ)))+(O<XFDN>(FJ)->RJ*0.65)));
(self->insJ=0.0);
break;}}
case 21:{{V QJ=[&]()->V{V l_=self->q3J;return tru(l_)?l_:(self->q3J=[&]{auto*q_=new Ob199();V v_(K::Obj,q_);q_->eJ=0.0;q_->lJ=0.0;return v_;}());}();V R2J=self->RLJ;int tgJ=((self->envJ>0.006)?1:0);
(O<Ob199>(QJ)->eJ+=(((double)(tgJ)-O<Ob199>(QJ)->eJ)/(srJ*(((double)(tgJ)>O<Ob199>(QJ)->eJ)?(0.05+(0.5*mJ)):(holdJ?30.0:(0.35+(0.9*mJ)))))));
double lvJ=(1.0/(0.05+(self->envJ*2.2)));double upJ=((cJ>0.02)?XPV_run(O<XPV>(self->pvJ),sJ,2.0,1.0,1.0,0.0):0.0);double xJ=(((sJ+((upJ*1.3)*cJ))*lvJ)*0.34);double zJ=XOS_run(O<XOS>(self->osJ),xJ,3.2);
if(((i32(self->nJ)&63)==0)){TriBQ_set(O<TriBQ>(self->lp1J),0.0,(2600.0+(3800.0*cJ)),0.6,0.0,srJ);
}
double yJ=[&]{auto l_=TriBQ_run(O<TriBQ>(self->lp1J),zJ);auto s_=O<Ob199>(QJ)->eJ;return (l_*s_);}();
XRing_push(O<XRing>(R2J),yJ);
(O<Ob199>(QJ)->lJ+=(1.0/srJ));
double w1J=(((2.0*3.141592653589793)*0.62)*O<Ob199>(QJ)->lJ);double w2J=(((2.0*3.141592653589793)*5.9)*O<Ob199>(QJ)->lJ);
double lJ=0.0;double rJ=0.0;
{int iJ=0;for(;(iJ<3);(void)((iJ++))){double pJ=((double)(iJ)*2.0944);double dJ=(((0.0055+(0.0018*std::sin((w1J+pJ))))+(0.00032*std::sin((w2J+pJ))))*srJ);double vJ=XRing_rd(O<XRing>(R2J),V(dJ));

(lJ+=(vJ*((iJ==0)?1.0:((iJ==1)?0.55:0.15))));

(rJ+=(vJ*((iJ==0)?0.15:((iJ==1)?0.55:1.0))));
}}
HxAurora_fset(self,1.4,2.6,7000.0,1.5);
XFDN_run(O<XFDN>(FJ),((lJ+rJ)*0.22));
(self->oLJ=((lJ*0.42)+(O<XFDN>(FJ)->LJ*0.6)));
(self->oRJ=((rJ*0.42)+(O<XFDN>(FJ)->RJ*0.6)));
(self->insJ=0.0);
break;}}
case 22:{{V QJ=[&]()->V{V l_=self->q4J;return tru(l_)?l_:(self->q4J=[&]{auto*q_=new Ob200();V v_(K::Obj,q_);q_->aJ=0.0;q_->bJ=0.0;q_->fJ=1.0;q_->nJ=0.0;return v_;}());}();double TJ=((0.36+(2.2*mJ))*srJ);double dJ=XRing_rd(O<XRing>(self->RDJ),V((TJ+(std::sin(((self->nJ*0.9)/srJ))*10.0))));
if(((i32(self->nJ)&255)==0)){XSVF_set(O<XSVF>(at(self->svfJ,0)),(2500.0-(900.0*cJ)),0.75,srJ);

XSVF_set(O<XSVF>(at(self->svfJ,1)),(420.0+(260.0*cJ)),0.75,srJ);
}
XSVF_run(O<XSVF>(at(self->svfJ,1)),dJ);
double hpJ=((dJ-O<XSVF>(at(self->svfJ,1))->lpJ)-(O<XSVF>(at(self->svfJ,1))->bpJ*0.4));double bpJ=XSVF_run(O<XSVF>(at(self->svfJ,0)),hpJ);double sgJ=(std::tanh((bpJ*(2.0+(4.0*cJ))))*0.62);double abJ=((sgJ<0.0)?(-sgJ):sgJ);
(O<Ob200>(QJ)->nJ+=((abJ-O<Ob200>(QJ)->nJ)*((abJ>O<Ob200>(QJ)->nJ)?0.01:0.00006)));
double tJ=(self->nJ/srJ);double fdJ=(1.0-((cJ*0.75)*powj((0.5+(0.5*std::sin(((tJ*2.3)+(1.7*std::sin((tJ*0.71))))))),2.0)));double feJ=(1.0-((cJ*0.75)*powj((0.5+(0.5*std::sin((((tJ*1.9)+2.0)+(1.4*std::sin((tJ*0.53))))))),2.0)));double nzJ=[&]{auto l_=[&]{auto l_=((HxAurora_rnd(self)*2.0)-1.0);auto s_=(0.012+(0.16*cJ));return (l_*s_);}();auto s_=minj(1.0,(O<Ob200>(QJ)->nJ*7.0));return (l_*s_);}();
(O<Ob200>(QJ)->aJ+=((nzJ-O<Ob200>(QJ)->aJ)*0.35));
XRing_push(O<XRing>(self->RDJ),((holdJ?0.0:sJ)+(std::tanh((bpJ*1.1))*(holdJ?0.93:0.5))));
(self->oLJ=(((sgJ+O<Ob200>(QJ)->aJ)*fdJ)*1.2));
(self->oRJ=(((sgJ+O<Ob200>(QJ)->aJ)*feJ)*1.2));
(self->insJ=0.0);
break;}}
case 23:{{V QJ=[&]()->V{V l_=self->q5J;return tru(l_)?l_:(self->q5J=[&]{auto*q_=new Ob201();V v_(K::Obj,q_);q_->eJ=0.0;q_->lJ=0.0;q_->fJ=arrOf({new_XSVF(),new_XSVF(),new_XSVF(),new_XSVF()});return v_;}());}();int tgJ=((self->envJ>0.006)?1:0);
(O<Ob201>(QJ)->eJ+=(((double)(tgJ)-O<Ob201>(QJ)->eJ)/(srJ*(((double)(tgJ)>O<Ob201>(QJ)->eJ)?(0.12+(0.5*mJ)):(holdJ?30.0:(0.7+(1.3*mJ)))))));
double lvJ=(1.0/(0.05+(self->envJ*2.2)));double upJ=XPV_run(O<XPV>(self->pvJ),sJ,2.0,0.8,1.006,0.8);double xJ=((((sJ*0.8)+upJ)*lvJ)*0.3);double zJ=[&]{auto l_=XOS_run(O<XOS>(self->osJ),xJ,1.9);auto s_=(((HxAurora_rnd(self)*2.0)-1.0)*0.02);return (l_+s_);}();
(O<Ob201>(QJ)->lJ+=(1.0/srJ));
if(((i32(self->nJ)&31)==0)){double vJ=minj(1.0,maxj(0.0,(cJ+(0.28*std::sin((O<Ob201>(QJ)->lJ*0.55))))));V AJ=arrOf({V((double)(330)),V((double)(780)),V((double)(2550)),V((double)(3350))});V BJ=arrOf({V((double)(720)),V((double)(1180)),V((double)(2900)),V((double)(3700))});

{int iJ=0;for(;(iJ<4);(void)((iJ++))){XSVF_set(O<XSVF>(at(O<Ob201>(QJ)->fJ,iJ)),((num(at(AJ,iJ))*(1.0-vJ))+(num(at(BJ,iJ))*vJ)),num(at(arrOf({V((double)(4)),V((double)(6)),V((double)(9)),V((double)(9))}),iJ)),srJ);
}}
}
double yJ=0.0;
V gJ=arrOf({V((double)(1)),V(0.7),V(0.3),V(0.18)});
{int iJ=0;for(;(iJ<4);(void)((iJ++))){XSVF_run(O<XSVF>(at(O<Ob201>(QJ)->fJ,iJ)),zJ);

(yJ+=(((O<XSVF>(at(O<Ob201>(QJ)->fJ,iJ))->bpJ*num(at(gJ,iJ)))/num(at(arrOf({V((double)(4)),V((double)(6)),V((double)(9)),V((double)(9))}),iJ)))*3.4));
}}
(yJ=((yJ+(zJ*0.05))*O<Ob201>(QJ)->eJ));
XRing_push(O<XRing>(self->RLJ),yJ);
double lJ=0.0;double rJ=0.0;
{int iJ=0;for(;(iJ<4);(void)((iJ++))){double vJ=XRing_rd(O<XRing>(self->RLJ),V((((0.009+(0.006*(double)(iJ)))+(0.0016*std::sin(((((2.0*3.141592653589793)*(0.31+(0.13*(double)(iJ))))*O<Ob201>(QJ)->lJ)+(double)(iJ)))))*srJ)));

if(tru((iJ&1))){(rJ+=vJ);
}else {(lJ+=vJ);
}
}}
HxAurora_fset(self,1.8,(holdJ?20.0:(3.5+(3.0*mJ))),6800.0,2.0);
XFDN_run(O<XFDN>(FJ),((lJ+rJ)*0.3));
(self->oLJ=((lJ*0.6)+(O<XFDN>(FJ)->LJ*0.9)));
(self->oRJ=((rJ*0.6)+(O<XFDN>(FJ)->RJ*0.9)));
(self->insJ=0.0);
break;}}
case 24:{{V QJ=[&]()->V{V l_=self->q6J;return tru(l_)?l_:(self->q6J=[&]{auto*q_=new Ob208();V v_(K::Obj,q_);q_->axJ=(double)((-1));q_->shJ=0.0;q_->curJ=0.0;q_->qtJ=0.0;return v_;}());}();
if((self->envJ>0.01)){(O<Ob208>(QJ)->qtJ=0.0);
}else {(O<Ob208>(QJ)->qtJ++);
}
if((O<Ob208>(QJ)->qtJ>(1.2*srJ))){(O<Ob208>(QJ)->axJ=(double)((-1)));
}
if((((i32(self->nJ)&511)==0)&&(self->envJ>0.01))){double ntJ=(69.0+(12.0*std::log2((self->f0J/440.0))));

if((self->ageJ>(0.045*srJ))){if((O<Ob208>(QJ)->axJ<0.0)){(O<Ob208>(QJ)->axJ=(roundj(ntJ)+(roundj(((cJ-0.5)*14.0))/2.0)));
}

(O<Ob208>(QJ)->shJ=maxj((double)((-24)),minj(24.0,roundj((2.0*(O<Ob208>(QJ)->axJ-ntJ))))));
}
}
(O<Ob208>(QJ)->curJ+=((O<Ob208>(QJ)->shJ-O<Ob208>(QJ)->curJ)*0.0015));
XRing_push(O<XRing>(self->RPJ),XVoice_run(O<XVoice>(at(vJ,0)),self->RJ,O<Ob208>(QJ)->curJ,srJ));
double yJ=XRing_rd(O<XRing>(self->RPJ),V((2.0+((mJ*0.36)*srJ))));
HxAurora_fset(self,1.3,2.4,7000.0,1.5);
XFDN_run(O<XFDN>(FJ),(yJ*0.3));
(self->oLJ=(sJ+(O<XFDN>(FJ)->LJ*0.45)));
(self->oRJ=((yJ*1.15)+(O<XFDN>(FJ)->RJ*0.45)));
(self->insJ=1.0);
break;}}
default:{break;}}
}
static bool HxAurora_process(HxAurora*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V LJ=at(oJ,0);V RrJ=[&]()->V{V l_=at(oJ,1);return tru(l_)?l_:at(oJ,0);}();V i0J=at(insJ,0);
if(((!tru(i0J))||(!tru(at(i0J,0))))){tfill<float>(LJ,0.0);

if((!seq(RrJ,LJ))){tfill<float>(RrJ,0.0);
}

return true;}
V aJ=at(i0J,0);V bJ=[&]()->V{V l_=at(i0J,1);return tru(l_)?l_:at(i0J,0);}();double sndJ=minj(24.0,maxj(0.0,roundj(tat<float>(at(PJ,0),0))));double cJ=tat<float>(at(PJ,1),0);double mJ=tat<float>(at(PJ,2),0);double mixJ=tat<float>(at(PJ,3),0);bool holdJ=(tat<float>(at(PJ,4),0)>0.5);
if((self->sndJ<0.0)){(self->sndJ=sndJ);

HxAurora_reset(self);
}else {(self->pendJ=((sndJ!=self->sndJ)?sndJ:(double)((-1))));
}
{int kJ=0;for(;(kJ<T<float>(aJ)->n);(void)((kJ++))){double dlJ=tat<float>(aJ,kJ);double drJ=tat<float>(bJ,kJ);double sJ=((dlJ+drJ)*0.5);

XRing_push(O<XRing>(self->RJ),sJ);

XRing_push(O<XRing>(self->RLJ),TriBQ_run(O<TriBQ>(self->aa2J),TriBQ_run(O<TriBQ>(self->aa1J),sJ)));

XRing_push(O<XRing>(self->RL2J),TriBQ_run(O<TriBQ>(self->aa4J),TriBQ_run(O<TriBQ>(self->aa3J),sJ)));

HxAurora_detect(self,sJ);

if((((i32((self->tkJ++))&1023)==0)&&(self->envJ>0.008))){HxAurora_track(self);
}

HxAurora_step(self,self->sndJ,sJ,cJ,mJ,holdJ);

double gJ=num(at(g_AXG,i32(self->sndJ)));

double wlJ=(self->oLJ*gJ);double wrJ=(self->oRJ*gJ);

if(((((((wlJ!=wlJ)||(wrJ!=wrJ))||(wlJ>8.0))||(wlJ<(double)((-8))))||(wrJ>8.0))||(wrJ<(double)((-8))))){HxAurora_reset(self);

(self->oLJ=(self->oRJ=0.0));

(wlJ=0.0);

(wrJ=0.0);
}

(wlJ=HxAurora_sat(self,TriBQ_run(O<TriBQ>(at(self->tlJ,0)),TriBQ_run(O<TriBQ>(at(self->thJ,0)),wlJ))));

(wrJ=HxAurora_sat(self,TriBQ_run(O<TriBQ>(at(self->tlJ,1)),TriBQ_run(O<TriBQ>(at(self->thJ,1)),wrJ))));

if((self->pendJ>=0.0)){(self->xgJ-=(1.0/384.0));

if((self->xgJ<=0.0)){(self->xgJ=0.0);

(self->sndJ=self->pendJ);

(self->pendJ=(double)((-1)));

HxAurora_reset(self);
}
}else {if((self->xgJ<1.0)){(self->xgJ=minj(1.0,(self->xgJ+(1.0/960.0))));
}
}

double meJ=(mixJ*self->xgJ);

if(tru(self->insJ)){tset<float>(LJ,kJ,((dlJ*(1.0-meJ))+(wlJ*meJ)));

tset<float>(RrJ,kJ,((drJ*(1.0-meJ))+(wrJ*meJ)));
}else {tset<float>(LJ,kJ,(dlJ+(wlJ*meJ)));

tset<float>(RrJ,kJ,(drJ+(wrJ*meJ)));
}

(self->nJ++);
}}
return true;return false;}
static double HxAurora_sat(HxAurora*self,double xJ){double AJ=((xJ<0.0)?(-xJ):xJ);
if((AJ<=0.85)){return xJ;}
double eJ=(0.85+(0.15*std::tanh(((AJ-0.85)/0.15))));
return ((xJ<0.0)?(-eJ):eJ);return NaN;}
static V new_YG(double lenJ){auto*self=new YG();V me_(K::Obj,self);{(self->LJ=lenJ);
(self->pJ=0.0);
}return me_;}
static double YG_run(YG*self,V RJ,double rJ){double LJ=self->LJ;
(self->pJ+=((1.0-rJ)/LJ));
(self->pJ-=std::floor(self->pJ));
double p1J=self->pJ;double p2J=((p1J<0.5)?(p1J+0.5):(p1J-0.5));double s1J=std::sin((3.141592653589793*p1J));double s2J=std::sin((3.141592653589793*p2J));
return [&]{auto l_=((XRing_rd(O<XRing>(RJ),V((3.0+(p1J*LJ))))*s1J)*s1J);auto s_=((XRing_rd(O<XRing>(RJ),V((3.0+(p2J*LJ))))*s2J)*s2J);return (l_+s_);}();return NaN;}
static V new_HxTime(){auto*self=new HxTime();V me_(K::Obj,self);{double srJ=G().sr;
(self->srJ=srJ);
(self->RJ=new_XRing((double)((int32_t)((uint32_t)1<<(18&31)))));
(self->SJ=new_XRing((double)((int32_t)((uint32_t)1<<(13&31)))));
(self->shJ=new_YG(roundj((0.05*srJ))));
(self->rvJ=new_XFDN(srJ));
(self->dJ=(0.3*srJ));
(self->l1J=0.0);
(self->h1J=0.0);
(self->l2J=0.0);
(self->wpJ=0.0);
(self->fpJ=1.3);
(self->cpJ=2.1);
(self->rwJ=0.0);
(self->rsJ=24680.0);
(self->qJ=0.0);
(self->lyJ=(double)((-1)));
(self->EJ=V::null());
(self->lpcJ=0.3);
(self->hpcJ=0.01);
(self->idleJ=0.0);
(self->fadeJ=1.0);
(self->jJ=0.0);
(self->jxJ=0.0);
(self->JJ=arrOf({[&]{auto*q_=new Ob210();V v_(K::Obj,q_);q_->posJ=0.0;q_->sJ=1.0;q_->gJ=0.0;q_->onJ=0.0;return v_;}(),[&]{auto*q_=new Ob210();V v_(K::Obj,q_);q_->posJ=0.0;q_->sJ=1.0;q_->gJ=0.0;q_->onJ=0.0;return v_;}()}));
(self->jrJ=(1.0-std::exp(((double)((-1))/(0.32*srJ)))));
}return me_;}
static double HxTime_rnd(HxTime*self){double xJ=self->rsJ;
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(13&31)));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^i32((double)((uint32_t)i32(xJ)>>(17&31))));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(5&31)));xJ=(double)(n_);return n_;}();
(self->rsJ=(double)((uint32_t)i32(xJ)>>(0&31)));
return (self->rsJ/4294967296.0);return NaN;}
static V HxTime_era(HxTime*self,double yJ){V AJ=arrOf({V(0.05),V(0.15),V(0.25),V(0.35),V(0.6),V(0.95)});V TJ=[&]{auto*q_=new Ob213();V v_(K::Obj,q_);q_->lpJ=arrOf({V((double)(2700)),V((double)(3600)),V((double)(2500)),V((double)(11000)),V((double)(8500)),V((double)(7500))});q_->hpJ=arrOf({V((double)(150)),V((double)(110)),V((double)(90)),V((double)(55)),V((double)(80)),V((double)(120))});q_->satJ=arrOf({V(1.5),V(1.9),V(1.1),V((double)(0)),V((double)(0)),V((double)(0))});q_->wowJ=arrOf({V(0.5),V(0.9),V(0.15),V((double)(0)),V(0.05),V(0.12)});q_->fltJ=arrOf({V(0.1),V(0.18),V(0.03),V((double)(0)),V((double)(0)),V((double)(0))});q_->choJ=arrOf({V((double)(0)),V((double)(0)),V(1.2),V(0.7),V(0.35),V(0.25)});q_->spJ=arrOf({V((double)(0)),V(0.15),V(0.3),V(0.85),V((double)(1)),V((double)(1))});q_->rvJ=arrOf({V(0.3),V(0.18),V(0.06),V(0.12),V(0.5),V(0.7)});q_->rszJ=arrOf({V(0.35),V(0.4),V(0.6),V(0.8),V(1.2),V(1.5)});q_->rtJ=arrOf({V(1.1),V(1.3),V(1.6),V(1.8),V(3.2),V((double)(5))});q_->rdJ=arrOf({V((double)(3000)),V((double)(3500)),V((double)(4000)),V((double)(7500)),V((double)(6500)),V((double)(8000))});q_->revJ=arrOf({V((double)(0)),V((double)(0)),V((double)(0)),V((double)(0)),V((double)(0)),V((double)(1))});q_->shmJ=arrOf({V((double)(0)),V((double)(0)),V((double)(0)),V((double)(0)),V(0.08),V(0.4)});return v_;}();
int iJ=0;
while(((iJ<((int)A(AJ)->a.size()-2))&&(yJ>num(at(AJ,(iJ+1)))))){(iJ++);
}
double tJ=((yJ-num(at(AJ,iJ)))/(num(at(AJ,(iJ+1)))-num(at(AJ,iJ))));
(tJ=((tJ<0.0)?0.0:((tJ>1.0)?1.0:tJ)));
V oJ=[&]{auto*q_=new Ob227();V v_(K::Obj,q_);return v_;}();
{(O<Ob227>(oJ)->lpJ=V((num(at(O<Ob213>(TJ)->lpJ,iJ))+((num(at(O<Ob213>(TJ)->lpJ,(iJ+1)))-num(at(O<Ob213>(TJ)->lpJ,iJ)))*tJ))));
}{(O<Ob227>(oJ)->hpJ=V((num(at(O<Ob213>(TJ)->hpJ,iJ))+((num(at(O<Ob213>(TJ)->hpJ,(iJ+1)))-num(at(O<Ob213>(TJ)->hpJ,iJ)))*tJ))));
}{(O<Ob227>(oJ)->satJ=V((num(at(O<Ob213>(TJ)->satJ,iJ))+((num(at(O<Ob213>(TJ)->satJ,(iJ+1)))-num(at(O<Ob213>(TJ)->satJ,iJ)))*tJ))));
}{(O<Ob227>(oJ)->wowJ=V((num(at(O<Ob213>(TJ)->wowJ,iJ))+((num(at(O<Ob213>(TJ)->wowJ,(iJ+1)))-num(at(O<Ob213>(TJ)->wowJ,iJ)))*tJ))));
}{(O<Ob227>(oJ)->fltJ=V((num(at(O<Ob213>(TJ)->fltJ,iJ))+((num(at(O<Ob213>(TJ)->fltJ,(iJ+1)))-num(at(O<Ob213>(TJ)->fltJ,iJ)))*tJ))));
}{(O<Ob227>(oJ)->choJ=V((num(at(O<Ob213>(TJ)->choJ,iJ))+((num(at(O<Ob213>(TJ)->choJ,(iJ+1)))-num(at(O<Ob213>(TJ)->choJ,iJ)))*tJ))));
}{(O<Ob227>(oJ)->spJ=V((num(at(O<Ob213>(TJ)->spJ,iJ))+((num(at(O<Ob213>(TJ)->spJ,(iJ+1)))-num(at(O<Ob213>(TJ)->spJ,iJ)))*tJ))));
}{(O<Ob227>(oJ)->rvJ=V((num(at(O<Ob213>(TJ)->rvJ,iJ))+((num(at(O<Ob213>(TJ)->rvJ,(iJ+1)))-num(at(O<Ob213>(TJ)->rvJ,iJ)))*tJ))));
}{(O<Ob227>(oJ)->rszJ=V((num(at(O<Ob213>(TJ)->rszJ,iJ))+((num(at(O<Ob213>(TJ)->rszJ,(iJ+1)))-num(at(O<Ob213>(TJ)->rszJ,iJ)))*tJ))));
}{(O<Ob227>(oJ)->rtJ=V((num(at(O<Ob213>(TJ)->rtJ,iJ))+((num(at(O<Ob213>(TJ)->rtJ,(iJ+1)))-num(at(O<Ob213>(TJ)->rtJ,iJ)))*tJ))));
}{(O<Ob227>(oJ)->rdJ=V((num(at(O<Ob213>(TJ)->rdJ,iJ))+((num(at(O<Ob213>(TJ)->rdJ,(iJ+1)))-num(at(O<Ob213>(TJ)->rdJ,iJ)))*tJ))));
}{(O<Ob227>(oJ)->revJ=V((num(at(O<Ob213>(TJ)->revJ,iJ))+((num(at(O<Ob213>(TJ)->revJ,(iJ+1)))-num(at(O<Ob213>(TJ)->revJ,iJ)))*tJ))));
}{(O<Ob227>(oJ)->shmJ=V((num(at(O<Ob213>(TJ)->shmJ,iJ))+((num(at(O<Ob213>(TJ)->shmJ,(iJ+1)))-num(at(O<Ob213>(TJ)->shmJ,iJ)))*tJ))));
}return oJ;return V();}
static void HxTime_jstart(HxTime*self,V gJ){(O<Ob210>(gJ)->posJ=(O<XRing>(self->RJ)->wJ-self->dJ));
(O<Ob210>(gJ)->sJ=1.0);
(O<Ob210>(gJ)->onJ=1.0);
}
static bool HxTime_process(HxTime*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V LJ=at(oJ,0);V RrJ=[&]()->V{V l_=at(oJ,1);return tru(l_)?l_:at(oJ,0);}();V i0J=at(insJ,0);
if(((!tru(i0J))||(!tru(at(i0J,0))))){tfill<float>(LJ,0.0);

if((!seq(RrJ,LJ))){tfill<float>(RrJ,0.0);
}

(self->idleJ++);

return true;}
if((self->idleJ>8.0)){XRing_clear(O<XRing>(self->RJ));

XRing_clear(O<XRing>(self->SJ));

XFDN_clear(O<XFDN>(self->rvJ));

(self->l1J=(self->h1J=(self->l2J=0.0)));

(self->fadeJ=0.0);
}
(self->idleJ=0.0);
V aJ=at(i0J,0);V bJ=[&]()->V{V l_=at(i0J,1);return tru(l_)?l_:at(i0J,0);}();double srJ=self->srJ;double yJ=tat<float>(at(PJ,0),0);double trJ=tat<float>(at(PJ,1),0);double repJ=tat<float>(at(PJ,2),0);double fxJ=tat<float>(at(PJ,3),0);double mixJ=tat<float>(at(PJ,4),0);bool jumpJ=(tat<float>(at(PJ,5),0)>0.5);double NJ=O<XRing>(self->RJ)->NJ;double TWJ=(2.0*3.141592653589793);
if(((!tru(self->EJ))||(std::fabs((yJ-self->lyJ))>0.002))){(self->lyJ=yJ);

V EJ=(self->EJ=HxTime_era(self,yJ));

XFDN_set(O<XFDN>(self->rvJ),O<Ob227>(EJ)->rszJ,O<Ob227>(EJ)->rtJ,O<Ob227>(EJ)->rdJ,6.0);

(self->lpcJ=(1.0-std::exp(((((double)((-2))*3.141592653589793)*num(O<Ob227>(EJ)->lpJ))/srJ))));

(self->hpcJ=(1.0-std::exp(((((double)((-2))*3.141592653589793)*num(O<Ob227>(EJ)->hpJ))/srJ))));
}
V EJ=self->EJ;double dTJ=((0.06*powj((1.6/0.06),trJ))*srJ);double fbJ=minj(0.95,(repJ*0.95));V satJ=O<Ob227>(EJ)->satJ;double wowDJ=(((num(O<Ob227>(EJ)->wowJ)*(0.4+(fxJ*1.6)))*0.001)*srJ);double fltDJ=(((num(O<Ob227>(EJ)->fltJ)*(0.3+(fxJ*1.7)))*0.001)*srJ);double driftDJ=(((fxJ*fxJ)*0.004)*srJ);double choDJ=(((num(O<Ob227>(EJ)->choJ)*(0.6+(fxJ*0.8)))*0.001)*srJ);V spJ=O<Ob227>(EJ)->spJ;V rvAJ=O<Ob227>(EJ)->rvJ;V revJ=O<Ob227>(EJ)->revJ;V shmJ=O<Ob227>(EJ)->shmJ;double wetJ=(mixJ*1.1);double lrJ=minj(self->dJ,(1.4*srJ));
if((jumpJ&&(!tru(self->jJ)))){(self->jJ=1.0);

HxTime_jstart(self,at(self->JJ,0));

(O<Ob210>(at(self->JJ,1))->onJ=0.0);
}else {if(((!jumpJ)&&tru(self->jJ))){(self->jJ=0.0);
}
}
{int kJ=0;for(;(kJ<T<float>(aJ)->n);(void)((kJ++))){double xJ=((tat<float>(aJ,kJ)+tat<float>(bJ,kJ))*0.5);

if((self->fadeJ<1.0)){(self->fadeJ=minj(1.0,(self->fadeJ+0.0005)));
}

(self->dJ+=((dTJ-self->dJ)*0.00012));

(self->wpJ+=((TWJ*(0.5+(fxJ*0.7)))/srJ));

if((self->wpJ>TWJ)){(self->wpJ-=TWJ);
}

(self->fpJ+=((TWJ*(6.5+(fxJ*4.0)))/srJ));

if((self->fpJ>TWJ)){(self->fpJ-=TWJ);
}

(self->cpJ+=((TWJ*0.63)/srJ));

if((self->cpJ>TWJ)){(self->cpJ-=TWJ);
}

[&]{auto o_=self->rwJ;auto n_=(o_+([&]{auto l_=((HxTime_rnd(self)*2.0)-1.0);auto s_=self->rwJ;return (l_-s_);}()*0.00003));self->rwJ=n_;return n_;}();

double mdJ=(((std::sin(self->wpJ)*wowDJ)+(std::sin(self->fpJ)*fltDJ))+(self->rwJ*driftDJ));double cdJ=(std::sin(self->cpJ)*choDJ);

double e1J=XRing_rd(O<XRing>(self->RJ),V(maxj(8.0,((self->dJ+mdJ)+cdJ))));

(self->l1J+=((e1J-self->l1J)*self->lpcJ));

(e1J=self->l1J);

(self->h1J+=((e1J-self->h1J)*self->hpcJ));

(e1J-=self->h1J);

double e2J=e1J;

if((num(spJ)>0.01)){[&]{auto o_=self->l2J;auto n_=(o_+[&]{auto l_=[&]{auto l_=XRing_rd(O<XRing>(self->RJ),V(maxj(8.0,(((self->dJ*(1.0+(num(spJ)*0.5)))+mdJ)-cdJ))));auto s_=self->l2J;return (l_-s_);}();auto s_=self->lpcJ;return (l_*s_);}());self->l2J=n_;return n_;}();

(e2J=self->l2J);
}

double fJ=((num(satJ)>0.01)?(std::tanh((e1J*num(satJ)))/num(satJ)):e1J);

if((num(shmJ)>0.001)){XRing_push(O<XRing>(self->SJ),fJ);

(fJ=[&]{auto l_=(fJ*(1.0-(num(shmJ)*0.5)));auto s_=(YG_run(O<YG>(self->shJ),self->SJ,2.0)*num(shmJ));return (l_+s_);}());
}

XRing_push(O<XRing>(self->RJ),((xJ*self->fadeJ)+(fJ*fbJ)));

double wlJ=e1J;double wrJ=((e2J*num(spJ))+(e1J*(1.0-num(spJ))));

if((num(rvAJ)>0.001)){XFDN_run(O<XFDN>(self->rvJ),((e1J+e2J)*0.5));

(wlJ+=((O<XFDN>(self->rvJ)->LJ*num(rvAJ))*1.25));

(wrJ+=((O<XFDN>(self->rvJ)->RJ*num(rvAJ))*1.25));
}

if((num(revJ)>0.001)){(self->qJ+=(1.0/(2.0*lrJ)));

if((self->qJ>=1.0)){(self->qJ-=1.0);
}

double q1J=self->qJ;double q2J=((q1J<0.5)?(q1J+0.5):(q1J-0.5));double s1J=std::sin((3.141592653589793*q1J));double s2J=std::sin((3.141592653589793*q2J));double rrJ=[&]{auto l_=((XRing_rd(O<XRing>(self->RJ),V((8.0+((2.0*lrJ)*q1J))))*s1J)*s1J);auto s_=((XRing_rd(O<XRing>(self->RJ),V((8.0+((2.0*lrJ)*q2J))))*s2J)*s2J);return (l_+s_);}();

(wlJ+=((rrJ*num(revJ))*0.6));

(wrJ+=((rrJ*num(revJ))*0.6));
}

(self->jxJ+=(((double)((tru(self->jJ)?1:0))-self->jxJ)*0.003));

double dgJ=1.0;

if((self->jxJ>0.0005)){double joJ=0.0;

{int mJ=0;for(;(mJ<2);(void)((mJ++))){V gJ=at(self->JJ,mJ);

(O<Ob210>(gJ)->gJ+=(((double)(((tru(O<Ob210>(gJ)->onJ)&&tru(self->jJ))?1:0))-O<Ob210>(gJ)->gJ)*0.0025));

if(((O<Ob210>(gJ)->gJ<0.0002)&&(!tru(O<Ob210>(gJ)->onJ)))){continue;}

(O<Ob210>(gJ)->sJ+=((3.4-O<Ob210>(gJ)->sJ)*self->jrJ));

(O<Ob210>(gJ)->posJ-=O<Ob210>(gJ)->sJ);

double ddJ=(O<XRing>(self->RJ)->wJ-O<Ob210>(gJ)->posJ);

if((ddJ>(NJ-2048.0))){(ddJ=(NJ-2048.0));

if(tru(O<Ob210>(gJ)->onJ)){(O<Ob210>(gJ)->onJ=0.0);

HxTime_jstart(self,at(self->JJ,(1-mJ)));
}
}

[&]{auto o_=joJ;auto n_=(o_+[&]{auto l_=XRing_rd(O<XRing>(self->RJ),V(ddJ));auto s_=O<Ob210>(gJ)->gJ;return (l_*s_);}());joJ=n_;return n_;}();
}}

(wlJ=((wlJ*(1.0-self->jxJ))+((joJ*self->jxJ)*1.25)));

(wrJ=((wrJ*(1.0-self->jxJ))+((joJ*self->jxJ)*1.25)));

(dgJ=(1.0-(0.55*self->jxJ)));
}

[&]{const V&a_=LJ;const int i_=kJ;auto r_=f_ysoft(((tat<float>(aJ,kJ)*dgJ)+(wlJ*wetJ)));tset<float>(a_,i_,r_);return r_;}();

[&]{const V&a_=RrJ;const int i_=kJ;auto r_=f_ysoft(((tat<float>(bJ,kJ)*dgJ)+(wrJ*wetJ)));tset<float>(a_,i_,r_);return r_;}();
}}
return true;return false;}
static V new_HxRocket(){auto*self=new HxRocket();V me_(K::Obj,self);{double srJ=G().sr;
(self->srJ=srJ);
(self->RJ=new_XRing((double)((int32_t)((uint32_t)1<<(14&31)))));
(self->DLJ=new_XRing((double)((int32_t)((uint32_t)1<<(16&31)))));
(self->DRJ=new_XRing((double)((int32_t)((uint32_t)1<<(16&31)))));
auto mkJ=[&](double sJ)->V{return [&]{auto*q_=new Ob228();V v_(K::Obj,q_);q_->shJ=new_YG(roundj((0.042*srJ)));q_->gJ=0.0;q_->tJ=1000000000.0;q_->liveJ=0.0;q_->sideJ=sJ;q_->lpJ=0.0;q_->dcJ=0.0;return v_;}();};
(self->VJ=arrOf({mkJ(1.0),mkJ((double)((-1)))}));
(self->curJ=0.0);
(self->efJ=0.0);
(self->esJ=0.0);
(self->epJ=0.0);
(self->lastJ=(double)((-1000000000)));
(self->nJ=0.0);
(self->idleJ=0.0);
(self->fadeJ=1.0);
(self->flJ=0.0);
(self->frJ=0.0);
(self->dtJ=(0.2*srJ));
}return me_;}
static bool HxRocket_process(HxRocket*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V LJ=at(oJ,0);V RrJ=[&]()->V{V l_=at(oJ,1);return tru(l_)?l_:at(oJ,0);}();V i0J=at(insJ,0);
if(((!tru(i0J))||(!tru(at(i0J,0))))){tfill<float>(LJ,0.0);

if((!seq(RrJ,LJ))){tfill<float>(RrJ,0.0);
}

(self->idleJ++);

return true;}
if((self->idleJ>8.0)){XRing_clear(O<XRing>(self->RJ));

XRing_clear(O<XRing>(self->DLJ));

XRing_clear(O<XRing>(self->DRJ));

(O<Ob228>(at(self->VJ,0))->gJ=(O<Ob228>(at(self->VJ,1))->gJ=0.0));

(O<Ob228>(at(self->VJ,0))->liveJ=(O<Ob228>(at(self->VJ,1))->liveJ=0.0));

(self->flJ=(self->frJ=0.0));

(self->fadeJ=0.0);
}
(self->idleJ=0.0);
V aJ=at(i0J,0);V bJ=[&]()->V{V l_=at(i0J,1);return tru(l_)?l_:at(i0J,0);}();double srJ=self->srJ;double ascJ=(tat<float>(at(PJ,0),0)*24.0);double BJ=(0.08+(tat<float>(at(PJ,1),0)*2.4));double trJ=tat<float>(at(PJ,2),0);double mixJ=tat<float>(at(PJ,3),0);bool thrJ=(tat<float>(at(PJ,4),0)>0.5);double fbJ=(trJ*0.78);double tlJ=(trJ*1.1);double dTJ=((0.12+(tat<float>(at(PJ,1),0)*0.25))*srJ);double KJ=0.0577623;
{int kJ=0;for(;(kJ<T<float>(aJ)->n);(void)((kJ++))){double xJ=((tat<float>(aJ,kJ)+tat<float>(bJ,kJ))*0.5);

if((self->fadeJ<1.0)){(self->fadeJ=minj(1.0,(self->fadeJ+0.0005)));
}

XRing_push(O<XRing>(self->RJ),(xJ*self->fadeJ));

double AJ=((xJ<0.0)?(-xJ):xJ);double tJ=(self->nJ/srJ);

(self->efJ+=((AJ-self->efJ)*((AJ>self->efJ)?0.25:0.0007)));

(self->esJ+=((self->efJ-self->esJ)*0.00025));

double riseJ=(self->efJ-self->epJ);

(self->epJ=self->efJ);

if(((((self->efJ>(self->esJ*1.6))&&(self->efJ>0.008))&&(riseJ>0.0))&&((tJ-self->lastJ)>0.07))){(self->lastJ=tJ);

V oldJ=at(self->VJ,i32(self->curJ));

(O<Ob228>(oldJ)->liveJ=0.0);

[&]{auto o_=self->curJ;auto n_=(i32(o_)^1);self->curJ=(double)(n_);return n_;}();

V vJ=at(self->VJ,i32(self->curJ));

(O<Ob228>(vJ)->tJ=0.0);

(O<Ob228>(vJ)->liveJ=1.0);

(O<Ob228>(vJ)->sideJ=(-O<Ob228>(oldJ)->sideJ));
}

double slJ=0.0;double sRJ=0.0;

{int mJ=0;for(;(mJ<2);(void)((mJ++))){V vJ=at(self->VJ,mJ);

if(((!tru(O<Ob228>(vJ)->liveJ))&&(O<Ob228>(vJ)->gJ<0.0001))){continue;}

double ttJ=(O<Ob228>(vJ)->tJ/srJ);

double sJ=NaN;double ampJ=NaN;

if((ttJ<BJ)){double uJ=(ttJ/BJ);

(sJ=(((ascJ*uJ)*uJ)*(3.0-(2.0*uJ))));

(ampJ=1.0);
}else {double uJ=minj(1.0,((ttJ-BJ)/((BJ*0.9)+0.05)));

(sJ=(ascJ+(((5.0+(ascJ*0.5))*uJ)*uJ)));

(ampJ=(1.0-((uJ*uJ)*(3.0-(2.0*uJ)))));
}

double tgJ=(tru(O<Ob228>(vJ)->liveJ)?ampJ:0.0);

(O<Ob228>(vJ)->gJ+=((tgJ-O<Ob228>(vJ)->gJ)*((tgJ>O<Ob228>(vJ)->gJ)?0.005:0.0018)));

double yJ=YG_run(O<YG>(O<Ob228>(vJ)->shJ),self->RJ,std::exp((sJ*KJ)));

(O<Ob228>(vJ)->lpJ+=((yJ-O<Ob228>(vJ)->lpJ)*minj(0.9,((((2.0*3.141592653589793)*1800.0)*std::exp(((sJ*KJ)*0.85)))/srJ))));

(yJ=O<Ob228>(vJ)->lpJ);

if(thrJ){double qJ=((yJ<0.0)?(-yJ):yJ);

(O<Ob228>(vJ)->dcJ+=((qJ-O<Ob228>(vJ)->dcJ)*0.003));

(yJ=((yJ*0.55)+(std::tanh(((qJ-O<Ob228>(vJ)->dcJ)*7.0))*0.32)));
}

double panJ=((O<Ob228>(vJ)->sideJ*minj(1.0,(ttJ/BJ)))*0.7);double wJ=(yJ*O<Ob228>(vJ)->gJ);

(slJ+=(wJ*std::sqrt((0.5*(1.0-panJ)))));

(sRJ+=(wJ*std::sqrt((0.5*(1.0+panJ)))));

(O<Ob228>(vJ)->tJ++);
}}

(self->dtJ+=((dTJ-self->dtJ)*0.0002));

double olJ=XRing_rd(O<XRing>(self->DLJ),V(self->dtJ));double orrJ=XRing_rd(O<XRing>(self->DRJ),V(self->dtJ));

(self->flJ+=((olJ-self->flJ)*0.35));

(self->frJ+=((orrJ-self->frJ)*0.35));

XRing_push(O<XRing>(self->DLJ),(((slJ+sRJ)*0.5)+(self->frJ*fbJ)));

XRing_push(O<XRing>(self->DRJ),(self->flJ*fbJ));

[&]{const V&a_=LJ;const int i_=kJ;auto r_=f_ysoft((tat<float>(aJ,kJ)+(((slJ+(olJ*tlJ))*mixJ)*1.2)));tset<float>(a_,i_,r_);return r_;}();

[&]{const V&a_=RrJ;const int i_=kJ;auto r_=f_ysoft((tat<float>(bJ,kJ)+(((sRJ+(orrJ*tlJ))*mixJ)*1.2)));tset<float>(a_,i_,r_);return r_;}();

(self->nJ++);
}}
return true;return false;}
static V new_HxLiquid(){auto*self=new HxLiquid();V me_(K::Obj,self);{double srJ=G().sr;
(self->srJ=srJ);
(self->CJ=mapA(arrOf({V((double)(0)),V((double)(1)),V((double)(2)),V((double)(3))}),[&](const auto&p0_,const auto&p1_)->V{{return new_XRing((double)((int32_t)((uint32_t)1<<(12&31))));}}));
(self->lpJ=mkT<double>(4.0));
(self->mJ=mkT<double>(4.0));
(self->mtJ=mkT<double>(4.0));
(self->tmJ=mkT<double>(4.0));
(self->spJ=mkT<double>(4.0));
(self->A1J=new_XRing((double)((int32_t)((uint32_t)1<<(10&31)))));
(self->A2J=new_XRing((double)((int32_t)((uint32_t)1<<(10&31)))));
(self->rsJ=13579.0);
(self->efJ=0.0);
(self->esJ=0.0);
(self->epJ=0.0);
(self->lastJ=(double)((-1000000000)));
(self->nJ=0.0);
(self->idleJ=0.0);
(self->fadeJ=1.0);
(self->spdJ=std::exp(((double)((-1))/(0.32*srJ))));
}return me_;}
static double HxLiquid_rnd(HxLiquid*self){double xJ=self->rsJ;
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(13&31)));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^i32((double)((uint32_t)i32(xJ)>>(17&31))));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(5&31)));xJ=(double)(n_);return n_;}();
(self->rsJ=(double)((uint32_t)i32(xJ)>>(0&31)));
return (self->rsJ/4294967296.0);return NaN;}
static bool HxLiquid_process(HxLiquid*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V LJ=at(oJ,0);V RrJ=[&]()->V{V l_=at(oJ,1);return tru(l_)?l_:at(oJ,0);}();V i0J=at(insJ,0);
if(((!tru(i0J))||(!tru(at(i0J,0))))){tfill<float>(LJ,0.0);

if((!seq(RrJ,LJ))){tfill<float>(RrJ,0.0);
}

(self->idleJ++);

return true;}
if((self->idleJ>8.0)){{V z_(self->CJ);for(int y_=0;y_<len(z_);y_++){V cJ=at(z_,y_);{XRing_clear(O<XRing>(cJ));
}}}

XRing_clear(O<XRing>(self->A1J));

XRing_clear(O<XRing>(self->A2J));

tfill<double>(self->lpJ,0.0);

tfill<double>(self->spJ,0.0);

(self->fadeJ=0.0);
}
(self->idleJ=0.0);
V aJ=at(i0J,0);V bJ=[&]()->V{V l_=at(i0J,1);return tru(l_)?l_:at(i0J,0);}();double srJ=self->srJ;double flowJ=tat<float>(at(PJ,0),0);double alJ=tat<float>(at(PJ,1),0);double meltJ=tat<float>(at(PJ,2),0);double mixJ=tat<float>(at(PJ,3),0);bool mercJ=(tat<float>(at(PJ,4),0)>0.5);double baseJ=(150.0*powj(6.5,alJ));double gJ=(0.5+(meltJ*0.45));double dcJ=(1.0-std::exp(((((double)((-2))*3.141592653589793)*(2200.0+(alJ*9000.0)))/srJ)));double rateJ=(0.04*powj(100.0,flowJ));double kmJ=(1.0-std::exp((((((double)((-2))*3.141592653589793)*rateJ)*0.6)/srJ)));double depJ=(0.03+(flowJ*0.07));double nrmJ=(std::sqrt((1.0-(gJ*gJ)))*1.15);double smJ=((meltJ>0.55)?(((meltJ-0.55)/0.45)*0.55):0.0);V RATJ=arrOf({V((double)(1)),V(2.756),V(5.404),V(8.933)});V SGJ=arrOf({V((double)(1)),V((double)((-1))),V((double)(1)),V((double)((-1)))});V GWJ=arrOf({V((double)(1)),V(0.8),V(0.62),V(0.48)});
{int kJ=0;for(;(kJ<T<float>(aJ)->n);(void)((kJ++))){double xJ=(((tat<float>(aJ,kJ)+tat<float>(bJ,kJ))*0.5)*self->fadeJ);

if((self->fadeJ<1.0)){(self->fadeJ=minj(1.0,(self->fadeJ+0.0005)));
}

double AJ=((xJ<0.0)?(-xJ):xJ);double tJ=(self->nJ/srJ);

(self->efJ+=((AJ-self->efJ)*((AJ>self->efJ)?0.25:0.0007)));

(self->esJ+=((self->efJ-self->esJ)*0.00025));

double riseJ=(self->efJ-self->epJ);

(self->epJ=self->efJ);

if(((((mercJ&&(self->efJ>(self->esJ*1.6)))&&(self->efJ>0.008))&&(riseJ>0.0))&&((tJ-self->lastJ)>0.07))){(self->lastJ=tJ);

{int iJ=0;for(;(iJ<4);(void)((iJ++))){[&]{const V&a_=self->spJ;const int i_=iJ;auto r_=(0.22+(0.2*HxLiquid_rnd(self)));tset<double>(a_,i_,r_);return r_;}();
}}
}

double wlJ=0.0;double wrJ=0.0;

{int iJ=0;for(;(iJ<4);(void)((iJ++))){if(([&]{const V&a_=self->tmJ;const int i_=iJ;auto o_=tat<double>(a_,i_);auto n_=(o_-1.0);tset<double>(a_,i_,n_);return n_;}()<=0.0)){[&]{const V&a_=self->mtJ;const int i_=iJ;auto r_=((HxLiquid_rnd(self)*2.0)-1.0);tset<double>(a_,i_,r_);return r_;}();

[&]{const V&a_=self->tmJ;const int i_=iJ;auto r_=(srJ/(rateJ*(0.6+(0.8*HxLiquid_rnd(self)))));tset<double>(a_,i_,r_);return r_;}();
}

[&]{const V&a_=self->mJ;const int i_=iJ;auto o_=tat<double>(a_,i_);auto n_=(o_+((tat<double>(self->mtJ,iJ)-tat<double>(self->mJ,iJ))*kmJ));tset<double>(a_,i_,n_);return n_;}();

[&]{const V&a_=self->spJ;const int i_=iJ;auto o_=tat<double>(a_,i_);auto n_=(o_*self->spdJ);tset<double>(a_,i_,n_);return n_;}();

double DJ=maxj(2.0,minj(4000.0,(srJ/((baseJ*num(at(RATJ,iJ)))*((1.0+(depJ*tat<double>(self->mJ,iJ)))+tat<double>(self->spJ,iJ))))));

[&]{const V&a_=self->lpJ;const int i_=iJ;auto o_=tat<double>(a_,i_);auto n_=(o_+([&]{auto l_=XRing_rd(O<XRing>(at(self->CJ,iJ)),V(DJ));auto s_=tat<double>(self->lpJ,iJ);return (l_-s_);}()*dcJ));tset<double>(a_,i_,n_);return n_;}();

double fbvJ=((num(at(SGJ,iJ))*gJ)*tat<double>(self->lpJ,iJ));

XRing_push(O<XRing>(at(self->CJ,iJ)),std::tanh((xJ+fbvJ)));

double wJ=(fbvJ*num(at(GWJ,iJ)));

if(tru((iJ&1))){(wrJ+=wJ);

(wlJ+=(wJ*0.35));
}else {(wlJ+=wJ);

(wrJ+=(wJ*0.35));
}
}}

(wlJ*=nrmJ);

(wrJ*=nrmJ);

if((smJ>0.0)){double dJ=XRing_rd(O<XRing>(self->A1J),V((double)(173)));double vJ=(wlJ+(smJ*dJ));

XRing_push(O<XRing>(self->A1J),vJ);

(wlJ=(dJ-(smJ*vJ)));

(dJ=XRing_rd(O<XRing>(self->A2J),V((double)(241))));

(vJ=(wrJ+(smJ*dJ)));

XRing_push(O<XRing>(self->A2J),vJ);

(wrJ=(dJ-(smJ*vJ)));
}

[&]{const V&a_=LJ;const int i_=kJ;auto r_=f_ysoft(((tat<float>(aJ,kJ)*(1.0-(mixJ*0.35)))+((wlJ*mixJ)*1.7)));tset<float>(a_,i_,r_);return r_;}();

[&]{const V&a_=RrJ;const int i_=kJ;auto r_=f_ysoft(((tat<float>(bJ,kJ)*(1.0-(mixJ*0.35)))+((wrJ*mixJ)*1.7)));tset<float>(a_,i_,r_);return r_;}();

(self->nJ++);
}}
return true;return false;}
static V new_HxGolden(){auto*self=new HxGolden();V me_(K::Obj,self);{double srJ=G().sr;
(self->srJ=srJ);
(self->RJ=new_XRing((double)((int32_t)((uint32_t)1<<(18&31)))));
(self->QJ=new_XRing((double)((int32_t)((uint32_t)1<<(18&31)))));
(self->shJ=new_YG(roundj((0.05*srJ))));
(self->tdJ=mkT<double>(13.0));
(self->tgJ=mkT<double>(13.0));
(self->gnJ=mkT<double>(13.0));
(self->gtJ=mkT<double>(13.0));
(self->lpJ=mkT<double>(13.0));
(self->lcJ=mkT<double>(13.0));
(self->glJ=mkT<double>(13.0));
(self->grJ=mkT<double>(13.0));
{int kJ=0;for(;(kJ<13);(void)((kJ++))){double pJ=(std::sin(((double)((kJ+1))*2.39996))*0.9);

tset<double>(self->glJ,kJ,std::sqrt((0.5*(1.0-pJ))));

tset<double>(self->grJ,kJ,std::sqrt((0.5*(1.0+pJ))));

tset<double>(self->lcJ,kJ,(1.0-std::exp((((((double)((-2))*3.141592653589793)*9500.0)*powj(0.84,(double)(kJ)))/srJ))));

tset<double>(self->tdJ,kJ,(((double)((kJ+1))*0.1)*srJ));
}}
(self->lsJ=(double)((-1)));
(self->lzJ=(double)((-1)));
(self->lbJ=(double)((-1)));
(self->idleJ=0.0);
(self->fadeJ=1.0);
(self->fbvJ=0.0);
(self->lastJ=12.0);
(self->pgJ=0.0);
}return me_;}
static void HxGolden_plan(HxGolden*self,double spJ,double szJ,double blJ){double srJ=self->srJ;double PHIJ=1.6180339887;double GJ=((0.06*powj((0.75/0.06),szJ))*srJ);double eJ=((spJ-0.5)*2.0);double nJ=(3.0+(blJ*10.0));double decJ=(0.58+(blJ*0.3));double limJ=(O<XRing>(self->RJ)->NJ-8192.0);
double tJ=0.0;double e2J=0.0;
(self->lastJ=0.0);
{int kJ=0;for(;(kJ<13);(void)((kJ++))){(tJ+=(GJ*powj(PHIJ,(eJ*(double)(kJ)))));

double onJ=(((double)(kJ)<nJ)?minj(1.0,(nJ-(double)(kJ))):0.0);

tset<double>(self->tgJ,kJ,minj(tJ,limJ));

tset<double>(self->gtJ,kJ,((tJ<limJ)?(onJ*powj(decJ,(double)(kJ))):0.0));

(e2J+=(tat<double>(self->gtJ,kJ)*tat<double>(self->gtJ,kJ)));

if((tat<double>(self->gtJ,kJ)>0.0)){(self->lastJ=(double)(kJ));
}
}}
(self->nmJ=(1.3/std::sqrt(maxj(0.5,e2J))));
}
static bool HxGolden_process(HxGolden*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V LJ=at(oJ,0);V RrJ=[&]()->V{V l_=at(oJ,1);return tru(l_)?l_:at(oJ,0);}();V i0J=at(insJ,0);
if(((!tru(i0J))||(!tru(at(i0J,0))))){tfill<float>(LJ,0.0);

if((!seq(RrJ,LJ))){tfill<float>(RrJ,0.0);
}

(self->idleJ++);

return true;}
if((self->idleJ>8.0)){XRing_clear(O<XRing>(self->RJ));

XRing_clear(O<XRing>(self->QJ));

tfill<double>(self->lpJ,0.0);

(self->fbvJ=0.0);

(self->fadeJ=0.0);
}
(self->idleJ=0.0);
V aJ=at(i0J,0);V bJ=[&]()->V{V l_=at(i0J,1);return tru(l_)?l_:at(i0J,0);}();double spJ=tat<float>(at(PJ,0),0);double szJ=tat<float>(at(PJ,1),0);double blJ=tat<float>(at(PJ,2),0);double mixJ=tat<float>(at(PJ,3),0);bool phiJ=(tat<float>(at(PJ,4),0)>0.5);double PHIJ=1.6180339887;double fbgJ=(blJ*0.3);
if((((std::fabs((spJ-self->lsJ))+std::fabs((szJ-self->lzJ)))+std::fabs((blJ-self->lbJ)))>0.002)){(self->lsJ=spJ);

(self->lzJ=szJ);

(self->lbJ=blJ);

HxGolden_plan(self,spJ,szJ,blJ);
}
{int kJ=0;for(;(kJ<T<float>(aJ)->n);(void)((kJ++))){double xJ=((tat<float>(aJ,kJ)+tat<float>(bJ,kJ))*0.5);

if((self->fadeJ<1.0)){(self->fadeJ=minj(1.0,(self->fadeJ+0.0005)));
}

XRing_push(O<XRing>(self->RJ),((xJ*self->fadeJ)+(self->fbvJ*fbgJ)));

(self->pgJ+=(((double)((phiJ?1:0))-self->pgJ)*0.002));

XRing_push(O<XRing>(self->QJ),((self->pgJ>0.001)?YG_run(O<YG>(self->shJ),self->RJ,PHIJ):0.0));

double wlJ=0.0;double wrJ=0.0;double loJ=0.0;

{int jJ=0;for(;(jJ<13);(void)((jJ++))){[&]{const V&a_=self->gnJ;const int i_=jJ;auto o_=tat<double>(a_,i_);auto n_=(o_+((tat<double>(self->gtJ,jJ)-tat<double>(self->gnJ,jJ))*0.002));tset<double>(a_,i_,n_);return n_;}();

if((tat<double>(self->gnJ,jJ)<0.0001)){continue;}

[&]{const V&a_=self->tdJ;const int i_=jJ;auto o_=tat<double>(a_,i_);auto n_=(o_+((tat<double>(self->tgJ,jJ)-tat<double>(self->tdJ,jJ))*0.00025));tset<double>(a_,i_,n_);return n_;}();

double sJ=XRing_rd(O<XRing>(self->RJ),V(tat<double>(self->tdJ,jJ)));

if((tru((jJ&1))&&(self->pgJ>0.001))){(sJ=[&]{auto l_=(sJ*(1.0-self->pgJ));auto s_=([&]{auto l_=XRing_rd(O<XRing>(self->QJ),V(tat<double>(self->tdJ,jJ)));auto s_=self->pgJ;return (l_*s_);}()*1.1);return (l_+s_);}());
}

[&]{const V&a_=self->lpJ;const int i_=jJ;auto o_=tat<double>(a_,i_);auto n_=(o_+((sJ-tat<double>(self->lpJ,jJ))*tat<double>(self->lcJ,jJ)));tset<double>(a_,i_,n_);return n_;}();

double vJ=(tat<double>(self->lpJ,jJ)*tat<double>(self->gnJ,jJ));

(wlJ+=(vJ*tat<double>(self->glJ,jJ)));

(wrJ+=(vJ*tat<double>(self->grJ,jJ)));

if(((double)(jJ)==self->lastJ)){(loJ=tat<double>(self->lpJ,jJ));
}
}}

(self->fbvJ=loJ);

double nmJ=[&]()->double{auto l_=self->nmJ;return tru(l_)?l_:1.0;}();

[&]{const V&a_=LJ;const int i_=kJ;auto r_=f_ysoft((tat<float>(aJ,kJ)+((wlJ*mixJ)*nmJ)));tset<float>(a_,i_,r_);return r_;}();

[&]{const V&a_=RrJ;const int i_=kJ;auto r_=f_ysoft((tat<float>(bJ,kJ)+((wrJ*mixJ)*nmJ)));tset<float>(a_,i_,r_);return r_;}();
}}
return true;return false;}
static V new_HxMason(){auto*self=new HxMason();V me_(K::Obj,self);{double srJ=G().sr;
(self->srJ=srJ);
(self->UJ=new_XRing((double)((int32_t)((uint32_t)1<<(13&31)))));
(self->OJ=new_XRing((double)((int32_t)((uint32_t)1<<(13&31)))));
(self->FJ=new_XRing((double)((int32_t)((uint32_t)1<<(13&31)))));
(self->DJ=new_XRing((double)((int32_t)((uint32_t)1<<(13&31)))));
(self->SJ=new_XRing((double)((int32_t)((uint32_t)1<<(13&31)))));
(self->soJ=new_YG(roundj((0.04*srJ))));
(self->sfJ=new_YG(roundj((0.045*srJ))));
(self->sdJ=new_YG(roundj((0.06*srJ))));
(self->ssJ=new_YG(roundj((0.065*srJ))));
(self->rvJ=new_XFDN(srJ));
int nJ=33;
(self->bdJ=mkT<double>((double)(nJ)));
(self->dmJ=mkT<double>((double)(nJ)));
(self->cJ=mkT<double>((double)(nJ)));
(self->sJ=mkT<double>((double)(nJ)));
(self->caJ=mkT<double>((double)(nJ)));
(self->saJ=mkT<double>((double)(nJ)));
(self->glJ=mkT<double>((double)(nJ)));
(self->grJ=mkT<double>((double)(nJ)));
(self->lyJ=mkT<int8_t>((double)(nJ)));
(self->vgJ=mkT<double>((double)(nJ)));
{int iJ=0;for(;(iJ<nJ);(void)((iJ++))){tset<double>(self->bdJ,iJ,(((7.0+fmodj(((double)(iJ)*7.37),26.0))*0.001)*srJ));

tset<double>(self->dmJ,iJ,(((0.35+fmodj(((double)(iJ)*0.53),0.8))*0.001)*srJ));

double wJ=(((2.0*3.141592653589793)*(0.07+fmodj(((double)(iJ)*0.0137),0.22)))/srJ);

tset<double>(self->caJ,iJ,std::cos(wJ));

tset<double>(self->saJ,iJ,std::sin(wJ));

tset<double>(self->cJ,iJ,std::cos(((double)(iJ)*0.61)));

tset<double>(self->sJ,iJ,std::sin(((double)(iJ)*0.61)));

double pJ=(std::sin(((double)(iJ)*2.39996))*0.85);

tset<double>(self->glJ,iJ,std::sqrt((0.5*(1.0-pJ))));

tset<double>(self->grJ,iJ,std::sqrt((0.5*(1.0+pJ))));

tset<int8_t>(self->lyJ,iJ,(double)(((iJ<11)?0:((iJ<17)?1:((iJ<22)?2:3)))));
}}
(self->efJ=0.0);
(self->esJ=0.0);
(self->swJ=0.0);
(self->seJ=0.0);
(self->ltJ=(double)((-1)));
(self->idleJ=0.0);
(self->fadeJ=1.0);
(self->slpJ=0.0);
(self->cntJ=0.0);
}return me_;}
static bool HxMason_process(HxMason*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V LJ=at(oJ,0);V RrJ=[&]()->V{V l_=at(oJ,1);return tru(l_)?l_:at(oJ,0);}();V i0J=at(insJ,0);
if(((!tru(i0J))||(!tru(at(i0J,0))))){tfill<float>(LJ,0.0);

if((!seq(RrJ,LJ))){tfill<float>(RrJ,0.0);
}

(self->idleJ++);

return true;}
if((self->idleJ>8.0)){{V z_(arrOf({self->UJ,self->OJ,self->FJ,self->DJ,self->SJ}));for(int y_=0;y_<len(z_);y_++){V rJ=at(z_,y_);{XRing_clear(O<XRing>(rJ));
}}}

XFDN_clear(O<XFDN>(self->rvJ));

(self->swJ=0.0);

(self->seJ=0.0);

(self->slpJ=0.0);

(self->fadeJ=0.0);
}
(self->idleJ=0.0);
V aJ=at(i0J,0);V bJ=[&]()->V{V l_=at(i0J,1);return tru(l_)?l_:at(i0J,0);}();double srJ=self->srJ;double degJ=tat<float>(at(PJ,0),0);double tpJ=tat<float>(at(PJ,1),0);double ritJ=tat<float>(at(PJ,2),0);double mixJ=tat<float>(at(PJ,3),0);bool secJ=(tat<float>(at(PJ,4),0)>0.5);double nvJ=(1.0+(degJ*32.0));double nrmJ=(1.5/std::sqrt(nvJ));double rmJ=(0.25+(tpJ*0.6));
if((std::fabs((tpJ-self->ltJ))>0.002)){(self->ltJ=tpJ);

XFDN_set(O<XFDN>(self->rvJ),V((0.6+tpJ)),V((1.4+(tpJ*7.5))),V((3000.0+(tpJ*3200.0))),10.0);
}
double attJ=(1.0-std::exp(((double)((-1))/((0.008+(ritJ*1.4))*srJ))));double relJ=(1.0-std::exp(((double)((-1))/((0.25+(ritJ*0.8))*srJ))));double motJ=(0.6+(ritJ*0.9));double actJ=minj(33.0,std::ceil(nvJ));V RGJ=arrOf({self->UJ,self->OJ,self->FJ,self->DJ});
{int iJ=0;for(;(iJ<33);(void)((iJ++))){tset<double>(self->vgJ,iJ,maxj(0.0,minj(1.0,(nvJ-(double)(iJ)))));
}}
bool nOJ=(actJ>11.0);bool nFJ=(actJ>17.0);bool nDJ=((actJ>22.0)||secJ);
{int kJ=0;for(;(kJ<T<float>(aJ)->n);(void)((kJ++))){double xJ=((tat<float>(aJ,kJ)+tat<float>(bJ,kJ))*0.5);

if((self->fadeJ<1.0)){(self->fadeJ=minj(1.0,(self->fadeJ+0.0005)));
}

XRing_push(O<XRing>(self->UJ),(xJ*self->fadeJ));

XRing_push(O<XRing>(self->OJ),(nOJ?YG_run(O<YG>(self->soJ),self->UJ,2.0):0.0));

XRing_push(O<XRing>(self->FJ),(nFJ?YG_run(O<YG>(self->sfJ),self->UJ,1.5):0.0));

XRing_push(O<XRing>(self->DJ),(nDJ?YG_run(O<YG>(self->sdJ),self->UJ,0.5):0.0));

XRing_push(O<XRing>(self->SJ),(secJ?YG_run(O<YG>(self->ssJ),self->UJ,0.6667):0.0));

double AJ=((xJ<0.0)?(-xJ):xJ);

(self->efJ+=((AJ-self->efJ)*((AJ>self->efJ)?0.02:0.0004)));

(self->esJ+=((self->efJ-self->esJ)*0.0003));

if(((self->efJ>(self->esJ*1.5))&&(self->efJ>0.006))){(self->swJ*=(1.0-(ritJ*0.002)));
}

int tgtJ=((self->efJ>0.003)?1:0);

(self->swJ+=(((double)(tgtJ)-self->swJ)*(((double)(tgtJ)>self->swJ)?attJ:relJ)));

double wlJ=0.0;double wrJ=0.0;

{int iJ=0;for(;((double)(iJ)<actJ);(void)((iJ++))){double cJ=tat<double>(self->cJ,iJ);double sJ=tat<double>(self->sJ,iJ);

tset<double>(self->cJ,iJ,((cJ*tat<double>(self->caJ,iJ))-(sJ*tat<double>(self->saJ,iJ))));

tset<double>(self->sJ,iJ,((sJ*tat<double>(self->caJ,iJ))+(cJ*tat<double>(self->saJ,iJ))));

V ringJ=at(RGJ,i32(tat<int8_t>(self->lyJ,iJ)));double vJ=[&]{auto l_=XRing_at(O<XRing>(ringJ),V((O<XRing>(ringJ)->wJ-(tat<double>(self->bdJ,iJ)+((tat<double>(self->sJ,iJ)*tat<double>(self->dmJ,iJ))*motJ)))));auto s_=tat<double>(self->vgJ,iJ);return (l_*s_);}();

(wlJ+=(vJ*tat<double>(self->glJ,iJ)));

(wrJ+=(vJ*tat<double>(self->grJ,iJ)));
}}

if(((i32((++self->cntJ))&1023)==0)){{int iJ=0;for(;(iJ<33);(void)((iJ++))){double rJ=(1.0/std::sqrt(((tat<double>(self->cJ,iJ)*tat<double>(self->cJ,iJ))+(tat<double>(self->sJ,iJ)*tat<double>(self->sJ,iJ)))));

[&]{const V&a_=self->cJ;const int i_=iJ;auto o_=tat<double>(a_,i_);auto n_=(o_*rJ);tset<double>(a_,i_,n_);return n_;}();

[&]{const V&a_=self->sJ;const int i_=iJ;auto o_=tat<double>(a_,i_);auto n_=(o_*rJ);tset<double>(a_,i_,n_);return n_;}();
}}
}

(wlJ*=(nrmJ*self->swJ));

(wrJ*=(nrmJ*self->swJ));

if((secJ||(self->seJ>0.0005))){int onJ=((secJ&&(self->efJ>0.003))?1:0);

(self->seJ+=(((double)(onJ)-self->seJ)*(tru(onJ)?0.00004:0.000012)));

double loJ=[&]{auto l_=(XRing_at(O<XRing>(self->DJ),V((O<XRing>(self->DJ)->wJ-300.0)))*0.6);auto s_=(XRing_at(O<XRing>(self->SJ),V((O<XRing>(self->SJ)->wJ-400.0)))*0.8);return (l_+s_);}();

(self->slpJ+=((loJ-self->slpJ)*0.06));

(wlJ+=((self->slpJ*self->seJ)*0.5));

(wrJ+=((self->slpJ*self->seJ)*0.5));
}

XFDN_run(O<XFDN>(self->rvJ),((wlJ+wrJ)*0.5));

double olJ=((wlJ*(1.0-(rmJ*0.5)))+((O<XFDN>(self->rvJ)->LJ*rmJ)*1.3));double orJ=((wrJ*(1.0-(rmJ*0.5)))+((O<XFDN>(self->rvJ)->RJ*rmJ)*1.3));

[&]{const V&a_=LJ;const int i_=kJ;auto r_=f_ysoft(((tat<float>(aJ,kJ)*(1.0-(mixJ*0.35)))+((olJ*mixJ)*1.2)));tset<float>(a_,i_,r_);return r_;}();

[&]{const V&a_=RrJ;const int i_=kJ;auto r_=f_ysoft(((tat<float>(bJ,kJ)*(1.0-(mixJ*0.35)))+((orJ*mixJ)*1.2)));tset<float>(a_,i_,r_);return r_;}();
}}
return true;return false;}
static V new_HxListen(){auto*self=new HxListen();V me_(K::Obj,self);{double srJ=G().sr;
(self->srJ=srJ);
(self->onJ=0.0);
(self->onmsg=[=](const V&eJ)mutable->V{V dJ=[&]()->V{V l_=eJ;return tru(l_)?l_:[&]{auto*q_=new Ob237();V v_(K::Obj,q_);return v_;}();}();
if((!nil(dget(dJ,"on")))){(self->onJ=(double)((tru(dget(dJ,"on"))?1:0)));
}
return V();},V());
(self->dNJ=1024.0);
(self->dbJ=mkT<float>(self->dNJ));
(self->dwJ=0.0);
(self->dlJ=0.0);
(self->phJ=0.0);
(self->hopDJ=0.0);
(self->tmpJ=mkT<float>(self->dNJ));
(self->dJ=mkT<float>(420.0));
(self->NJ=4096.0);
(self->fbJ=mkT<float>(self->NJ));
(self->fwJ=0.0);
(self->hopFJ=0.0);
(self->reJ=mkT<double>(self->NJ));
(self->imJ=mkT<double>(self->NJ));
(self->winJ=mkT<float>(self->NJ));
{int iJ=0;for(;((double)(iJ)<self->NJ);(void)((iJ++))){tset<float>(self->winJ,iJ,(0.5-(0.5*std::cos((((2.0*3.141592653589793)*(double)(iJ))/self->NJ)))));
}}
(self->rvJ=mkT<int32_t>(self->NJ));
{int iJ=0;for(;((double)(iJ)<self->NJ);(void)((iJ++))){int rJ=0;int xJ=iJ;

{int bJ=0;for(;(bJ<12);(void)((bJ++))){(rJ=((int32_t)((uint32_t)rJ<<(1&31))|(xJ&1)));

[&]{auto o_=xJ;auto n_=(o_>>(1&31));xJ=n_;return n_;}();
}}

tset<int32_t>(self->rvJ,iJ,(double)(rJ));
}}
(self->csJ=mkT<double>((self->NJ/2.0)));
(self->snJ=mkT<double>((self->NJ/2.0)));
{int iJ=0;for(;((double)(iJ)<(self->NJ/2.0));(void)((iJ++))){tset<double>(self->csJ,iJ,std::cos((((2.0*3.141592653589793)*(double)(iJ))/self->NJ)));

tset<double>(self->snJ,iJ,std::sin((((2.0*3.141592653589793)*(double)(iJ))/self->NJ)));
}}
(self->pcJ=tfill<int8_t>(mkT<int8_t>((self->NJ/2.0)),(double)((-1))));
{int kJ=1;for(;((double)(kJ)<(self->NJ/2.0));(void)((kJ++))){double fJ=(((double)(kJ)*srJ)/self->NJ);

if(((fJ>=58.0)&&(fJ<=2100.0))){tset<int8_t>(self->pcJ,kJ,fmodj((fmodj((roundj((12.0*std::log2((fJ/440.0))))+69.0),12.0)+12.0),12.0));
}
}}
(self->efJ=0.0);
(self->esJ=0.0);
(self->epJ=0.0);
(self->lastOnJ=(double)((-1000000000)));
(self->nJ=0.0);
}return me_;}
static void HxListen_fft(HxListen*self){double NJ=self->NJ;V reJ=self->reJ;V imJ=self->imJ;V rvJ=self->rvJ;
{int iJ=0;for(;((double)(iJ)<NJ);(void)((iJ++))){double jJ=tat<int32_t>(rvJ,iJ);

if((jJ>(double)(iJ))){double tJ=tat<double>(reJ,iJ);

tset<double>(reJ,iJ,tat<double>(reJ,i32(jJ)));

tset<double>(reJ,i32(jJ),tJ);

(tJ=tat<double>(imJ,iJ));

tset<double>(imJ,iJ,tat<double>(imJ,i32(jJ)));

tset<double>(imJ,i32(jJ),tJ);
}
}}
{int sizeJ=2;for(;((double)(sizeJ)<=NJ);(void)([&]{auto o_=sizeJ;auto n_=(int32_t)((uint32_t)o_<<(1&31));sizeJ=n_;return n_;}())){int halfJ=(sizeJ>>(1&31));double stepJ=(NJ/(double)(sizeJ));

{int iJ=0;for(;((double)(iJ)<NJ);(void)((iJ+=sizeJ))){{int kJ=0;for(;(kJ<halfJ);(void)((kJ++))){double wrJ=tat<double>(self->csJ,i32(((double)(kJ)*stepJ)));double wiJ=(-tat<double>(self->snJ,i32(((double)(kJ)*stepJ))));int aJ=(iJ+kJ);int bJ=(aJ+halfJ);double trJ=((tat<double>(reJ,bJ)*wrJ)-(tat<double>(imJ,bJ)*wiJ));double tiJ=((tat<double>(reJ,bJ)*wiJ)+(tat<double>(imJ,bJ)*wrJ));

tset<double>(reJ,bJ,(tat<double>(reJ,aJ)-trJ));

tset<double>(imJ,bJ,(tat<double>(imJ,aJ)-tiJ));

[&]{const V&a_=reJ;const int i_=aJ;auto o_=tat<double>(a_,i_);auto n_=(o_+trJ);tset<double>(a_,i_,n_);return n_;}();

[&]{const V&a_=imJ;const int i_=aJ;auto o_=tat<double>(a_,i_);auto n_=(o_+tiJ);tset<double>(a_,i_,n_);return n_;}();
}}
}}
}}
}
static V HxListen_yin(HxListen*self){double NJ=self->dNJ;V bJ=self->dbJ;double wJ=self->dwJ;V xJ=self->tmpJ;
{int iJ=0;for(;((double)(iJ)<NJ);(void)((iJ++))){tset<float>(xJ,iJ,tat<float>(bJ,i32(fmodj((wJ+(double)(iJ)),NJ))));
}}
double eJ=0.0;
{int iJ=0;for(;((double)(iJ)<NJ);(void)((iJ++))){(eJ+=(tat<float>(xJ,iJ)*tat<float>(xJ,iJ)));
}}
double rmsJ=std::sqrt((eJ/NJ));
if((rmsJ<0.0015)){return arrOf({V((double)(0)),V((double)(0)),V(rmsJ)});}
double srJ=(self->srJ/2.0);double tminJ=maxj(2.0,std::floor((srJ/1400.0)));double tmaxJ=minj(410.0,std::floor((srJ/66.0)));double WJ=(NJ-tmaxJ);V dJ=self->dJ;
double runJ=0.0;
tset<float>(dJ,0,1.0);
{int tJ=1;for(;((double)(tJ)<=tmaxJ);(void)((tJ++))){double sJ=0.0;

{int iJ=0;for(;((double)(iJ)<WJ);(void)((iJ++))){double vJ=(tat<float>(xJ,iJ)-tat<float>(xJ,(iJ+tJ)));

(sJ+=(vJ*vJ));
}}

(runJ+=sJ);

tset<float>(dJ,tJ,((runJ>0.0)?((sJ*(double)(tJ))/runJ):1.0));
}}
double TJ=(double)((-1));
{double tJ=tminJ;for(;(tJ<=tmaxJ);(void)((tJ++))){if((tat<float>(dJ,i32(tJ))<0.15)){while((((tJ+1.0)<=tmaxJ)&&(tat<float>(dJ,i32((tJ+1.0)))<tat<float>(dJ,i32(tJ))))){(tJ++);
}

(TJ=tJ);

break;}
}}
if((TJ<0.0)){double mJ=1.0;

{double tJ=tminJ;for(;(tJ<=tmaxJ);(void)((tJ++))){if((tat<float>(dJ,i32(tJ))<mJ)){(mJ=tat<float>(dJ,i32(tJ)));

(TJ=tJ);
}
}}

if((mJ>0.35)){return arrOf({V((double)(0)),V((1.0-mJ)),V(rmsJ)});}
}
double aJ=((TJ>1.0)?tat<float>(dJ,i32((TJ-1.0))):tat<float>(dJ,i32(TJ)));double cJ=tat<float>(dJ,i32(TJ));double zJ=((TJ<tmaxJ)?tat<float>(dJ,i32((TJ+1.0))):tat<float>(dJ,i32(TJ)));double denJ=((aJ-(2.0*cJ))+zJ);double shJ=((denJ!=0.0)?((0.5*(aJ-zJ))/denJ):0.0);
return arrOf({V((srJ/(TJ+shJ))),V((1.0-cJ)),V(rmsJ)});return V();}
static void HxListen_chroma(HxListen*self,double tJ){double NJ=self->NJ;V reJ=self->reJ;V imJ=self->imJ;V bJ=self->fbJ;double wJ=self->fwJ;
double eJ=0.0;
{int iJ=0;for(;((double)(iJ)<NJ);(void)((iJ++))){double vJ=tat<float>(bJ,i32(fmodj((wJ+(double)(iJ)),NJ)));

(eJ+=(vJ*vJ));

tset<double>(reJ,iJ,(vJ*tat<float>(self->winJ,iJ)));

tset<double>(imJ,iJ,0.0);
}}
double rmsJ=std::sqrt((eJ/NJ));
if((rmsJ<0.002)){(self->post?self->post([&]{auto*q_=new Ob241();V v_(K::Obj,q_);q_->cJ=V::null();q_->rJ=rmsJ;q_->tJ=tJ;return v_;}()):(void)0);

return;}
HxListen_fft(self);
V cJ=afill(arrN(12.0),V((double)(0)));
{int kJ=1;for(;((double)(kJ)<(NJ/2.0));(void)((kJ++))){double pJ=tat<int8_t>(self->pcJ,kJ);

if((pJ<0.0)){continue;}

[&]{const V&a_=cJ;const int i_=i32(pJ);auto o_=V(at(a_,i_));auto n_=(num(o_)+std::sqrt(((tat<double>(reJ,kJ)*tat<double>(reJ,kJ))+(tat<double>(imJ,kJ)*tat<double>(imJ,kJ)))));slot(a_,i_)=V(n_);return n_;}();
}}
(self->post?self->post([&]{auto*q_=new Ob243();V v_(K::Obj,q_);q_->cJ=cJ;q_->rJ=rmsJ;q_->tJ=tJ;return v_;}()):(void)0);
}
static bool HxListen_process(HxListen*self,V insJ,V outsJ){V oJ=at(outsJ,0);
if(tru(oJ)){{V z_(oJ);for(int y_=0;y_<len(z_);y_++){V chJ=at(z_,y_);{tfill<float>(chJ,0.0);
}}}
}
V i0J=at(insJ,0);
if((((!tru(self->onJ))||(!tru(i0J)))||(!tru(at(i0J,0))))){return true;}
V aJ=at(i0J,0);double srJ=self->srJ;
{int kJ=0;for(;(kJ<T<float>(aJ)->n);(void)((kJ++))){double xJ=tat<float>(aJ,kJ);double AJ=((xJ<0.0)?(-xJ):xJ);

(self->efJ+=((AJ-self->efJ)*((AJ>self->efJ)?0.25:0.0009)));

(self->esJ+=((self->efJ-self->esJ)*0.00022));

double riseJ=(self->efJ-self->epJ);

(self->epJ=self->efJ);

if(((((self->efJ>(self->esJ*1.8))&&(self->efJ>0.004))&&(riseJ>0.0))&&((self->nJ-self->lastOnJ)>(srJ*0.06)))){(self->lastOnJ=self->nJ);

(self->post?self->post([&]{auto*q_=new Ob244();V v_(K::Obj,q_);q_->oJ=(G().ct+((double)(kJ)/srJ));q_->sJ=self->efJ;return v_;}()):(void)0);
}

(self->dlJ+=((xJ-self->dlJ)*0.45));

[&]{auto o_=self->phJ;auto n_=(i32(o_)^1);self->phJ=(double)(n_);return n_;}();

if(tru(self->phJ)){tset<float>(self->dbJ,i32(self->dwJ),self->dlJ);

(self->dwJ=fmodj((self->dwJ+1.0),self->dNJ));

if(((++self->hopDJ)>=512.0)){(self->hopDJ=0.0);

V rJ=HxListen_yin(self);

(self->post?self->post([&]{auto*q_=new Ob245();V v_(K::Obj,q_);q_->pJ=num(at(rJ,0));q_->qJ=num(at(rJ,1));q_->rJ=num(at(rJ,2));q_->tJ=(G().ct+((double)(kJ)/srJ));return v_;}()):(void)0);
}
}

tset<float>(self->fbJ,i32(self->fwJ),xJ);

(self->fwJ=fmodj((self->fwJ+1.0),self->NJ));

if(((++self->hopFJ)>=2048.0)){(self->hopFJ=0.0);

HxListen_chroma(self,(G().ct+((double)(kJ)/srJ)));
}

(self->nJ++);
}}
return true;return false;}
static V new_HxRec(){auto*self=new HxRec();V me_(K::Obj,self);{(self->onJ=0.0);
(self->LJ=mkArr());
(self->RJ=mkArr());
(self->cntJ=0.0);
(self->firstJ=0.0);
(self->onmsg=[=](const V&eJ)mutable->V{V dJ=[&]()->V{V l_=eJ;return tru(l_)?l_:[&]{auto*q_=new Ob248();V v_(K::Obj,q_);return v_;}();}();
if((!nil(dget(dJ,"on")))){double wasJ=self->onJ;

(self->onJ=(double)((tru(dget(dJ,"on"))?1:0)));

if((tru(self->onJ)&&(!tru(wasJ)))){(self->LJ=mkArr());

(self->RJ=mkArr());

(self->cntJ=0.0);

(self->firstJ=1.0);
}else {if(((!tru(self->onJ))&&tru(wasJ))){HxRec_flush(self,true);
}
}
}
return V();},V());
}return me_;}
static void HxRec_flush(HxRec*self,bool endJ){double nJ=self->cntJ;V LJ=mkT<float>(nJ);V RJ=mkT<float>(nJ);
int oJ=0;
{int iJ=0;for(;(iJ<(int)A(self->LJ)->a.size());(void)((iJ++))){tcopy<float>(LJ,at(self->LJ,iJ),oJ);

tcopy<float>(RJ,at(self->RJ,iJ),oJ);

(oJ+=T<float>(at(self->LJ,iJ))->n);
}}
(self->post?self->post([&]{auto*q_=new Ob251();V v_(K::Obj,q_);q_->LJ=LJ;q_->RJ=RJ;q_->endJ=(double)((endJ?1:0));return v_;}()):(void)0);
(self->LJ=mkArr());
(self->RJ=mkArr());
(self->cntJ=0.0);
}
static bool HxRec_process(HxRec*self,V insJ,V outsJ){V oJ=at(outsJ,0);
if(tru(oJ)){{V z_(oJ);for(int y_=0;y_<len(z_);y_++){V cJ=at(z_,y_);{tfill<float>(cJ,0.0);
}}}
}
V i0J=at(insJ,0);
if((!tru(self->onJ))){return true;}
if(tru(self->firstJ)){(self->firstJ=0.0);

(self->post?self->post([&]{auto*q_=new Ob254();V v_(K::Obj,q_);q_->startJ=G().ct;return v_;}()):(void)0);
}
V aJ=((tru(i0J)&&tru(at(i0J,0)))?at(i0J,0):mkT<float>(128.0));V bJ=((tru(i0J)&&tru(at(i0J,1)))?at(i0J,1):aJ);
A(self->LJ)->a.push_back(tslice<float>(aJ));
A(self->RJ)->a.push_back(tslice<float>(bJ));
(self->cntJ+=(double)(T<float>(aJ)->n));
if((self->cntJ>=8192.0)){HxRec_flush(self,false);
}
return true;return false;}
static V new_ZEar(double srJ){auto*self=new ZEar();V me_(K::Obj,self);{(self->srJ=srJ);
(self->ohJ=new_TriBQ());
TriBQ_set(O<TriBQ>(self->ohJ),1.0,1800.0,0.7,0.0,srJ);
(self->efJ=0.0);
(self->esJ=0.0);
(self->epJ=0.0);
(self->envJ=0.0);
(self->nJ=0.0);
(self->lastJ=(double)((-1000000000)));
(self->onsetJ=0.0);
(self->f0J=196.0);
(self->okJ=0.0);
(self->x2J=mkT<float>(900.0));
(self->d2J=mkT<float>(400.0));
(self->kJ=0.0);
}return me_;}
static void ZEar_run(ZEar*self,double sJ,V RJ){double srJ=self->srJ;double tJ=(self->nJ/srJ);double hpJ=TriBQ_run(O<TriBQ>(self->ohJ),sJ);double aJ=((hpJ<0.0)?(-hpJ):hpJ);double AJ=((sJ<0.0)?(-sJ):sJ);
(self->envJ+=((AJ-self->envJ)*((AJ>self->envJ)?0.2:0.0008)));
(self->efJ+=((aJ-self->efJ)*((aJ>self->efJ)?0.5:0.004)));
(self->esJ+=((self->efJ-self->esJ)*0.00035));
double riseJ=(self->efJ-self->epJ);
(self->epJ=self->efJ);
(self->onsetJ=0.0);
if(((((self->efJ>(self->esJ*1.35))&&(self->efJ>0.002))&&(riseJ>0.0))&&((tJ-self->lastJ)>0.09))){(self->lastJ=tJ);

(self->onsetJ=1.0);
}
(self->nJ++);
if(((i32((self->kJ++))&1023)==0)){if((self->envJ>0.008)){ZEar_track(self,RJ);
}else {(self->okJ=0.0);
}
}
}
static void ZEar_track(ZEar*self,V RJ){V bJ=O<XRing>(RJ)->bJ;double MJ=O<XRing>(RJ)->MJ;double wJ=O<XRing>(RJ)->wJ;int nJ=480;double mxJ=minj(300.0,std::floor(((self->srJ/2.0)/70.0)));double mnJ=std::floor(((self->srJ/2.0)/1100.0));V xJ=self->x2J;V dJ=self->d2J;
{int iJ=0;for(;((double)(iJ)<(((double)(nJ)+mxJ)+2.0));(void)((iJ++))){double pJ=(wJ-(2.0*((((double)(nJ)+mxJ)+2.0)-(double)(iJ))));

tset<float>(xJ,iJ,(0.5*(tat<float>(bJ,(i32(pJ)&i32(MJ)))+tat<float>(bJ,(i32((pJ+1.0))&i32(MJ))))));
}}
double runJ=0.0;double tauJ=(double)((-1));
{int tJ=1;for(;((double)(tJ)<=mxJ);(void)((tJ++))){double sJ=0.0;

{int iJ=0;for(;(iJ<nJ);(void)((iJ+=2))){double vJ=(tat<float>(xJ,iJ)-tat<float>(xJ,(iJ+tJ)));

(sJ+=(vJ*vJ));
}}

(runJ+=sJ);

tset<float>(dJ,tJ,((runJ>0.0)?((sJ*(double)(tJ))/runJ):1.0));
}}
{double tJ=mnJ;for(;(tJ<mxJ);(void)((tJ++))){if(((tat<float>(dJ,i32(tJ))<0.16)&&(tat<float>(dJ,i32(tJ))<=tat<float>(dJ,i32((tJ+1.0)))))){(tauJ=tJ);

break;}
}}
if((tauJ>0.0)){double aJ=tat<float>(dJ,i32((tauJ-1.0)));double cJ=tat<float>(dJ,i32((tauJ+1.0)));double denJ=((aJ-(2.0*tat<float>(dJ,i32(tauJ))))+cJ);double shJ=(tru(denJ)?((aJ-cJ)/(2.0*denJ)):0.0);

(self->f0J=((self->srJ/2.0)/(tauJ+shJ)));

(self->okJ=1.0);
}else {(self->okJ=0.0);
}
}
static V new_ZSat(){auto*self=new ZSat();V me_(K::Obj,self);{(self->xJ=0.0);
(self->FJ=0.0);
}return me_;}
static double ZSat_run(ZSat*self,double vJ){double FJ=f_lc(vJ);double dJ=(vJ-self->xJ);double yJ=(((dJ>0.00001)||(dJ<(-0.00001)))?((FJ-self->FJ)/dJ):std::tanh((0.5*(vJ+self->xJ))));
(self->xJ=vJ);
(self->FJ=FJ);
return yJ;return NaN;}
static V new_HxComp(){auto*self=new HxComp();V me_(K::Obj,self);{(self->detJ=0.0);
(self->gfJ=0.0);
(self->gsJ=0.0);
(self->hzJ=0.0);
(self->cJ=0.0);
}return me_;}
static bool HxComp_process(HxComp*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V yJ=at(oJ,0);V iJ=at(insJ,0);V xJ=[&]()->V{V l_=iJ;return tru(l_)?at(iJ,0):l_;}();
if((!tru(xJ))){tfill<float>(yJ,0.0);

return true;}
double srJ=G().sr;double vJ=tat<float>(at(PJ,0),0);double aJ=tat<float>(at(PJ,1),0);double thrJ=((double)((-12))-(36.0*vJ));double ratioJ=(3.0+(5.0*vJ));int knJ=9;double slJ=(1.0-(1.0/ratioJ));double atJ=(0.0006+((aJ*aJ)*0.03));double kaJ=(1.0-std::exp(((double)((-1))/(srJ*atJ))));double kfJ=(1.0-std::exp(((double)((-1))/(srJ*0.09))));double ksJ=(1.0-std::exp(((double)((-1))/(srJ*0.55))));double kdJ=(1.0-std::exp(((double)((-1))/(srJ*0.0012))));double krJ=(1.0-std::exp(((double)((-1))/(srJ*0.012))));double mkJ=powj(10.0,(((1.5+(17.5*vJ))+((8.0*vJ)*vJ))/20.0));
{int nJ=0;for(;(nJ<T<float>(xJ)->n);(void)((nJ++))){double sJ=tat<float>(xJ,nJ);double AJ=((sJ<0.0)?(-sJ):sJ);

(self->detJ+=((AJ-self->detJ)*((AJ>self->detJ)?kdJ:krJ)));

double LJ=((8.685889638*std::log((self->detJ+0.000001)))-thrJ);

double gJ=0.0;

if((LJ>((double)(knJ)/2.0))){(gJ=(LJ*slJ));
}else {if((LJ>((double)((-knJ))/2.0))){double qJ=(LJ+((double)(knJ)/2.0));

(gJ=(((slJ*qJ)*qJ)/(2.0*(double)(knJ))));
}
}

(self->gfJ+=((gJ-self->gfJ)*((gJ>self->gfJ)?kaJ:kfJ)));

(self->gsJ+=((gJ-self->gsJ)*((gJ>self->gsJ)?(kaJ*0.25):ksJ)));

double grJ=maxj(self->gfJ,(self->gsJ*0.7));double wJ=((sJ*std::exp(((-grJ)*0.115129255)))*mkJ);double qJ=(wJ*wJ);

(self->hzJ+=((qJ-self->hzJ)*0.004));

double vJ=(wJ+(0.035*(qJ-self->hzJ)));

double avJ=((vJ<0.0)?(-vJ):vJ);

if((avJ>0.4)){(vJ=((double)(((vJ<0.0)?(-1):1))*(0.4+(0.3*std::tanh(((avJ-0.4)/0.3))))));
}

tset<float>(yJ,nJ,vJ);
}}
{int cJ=1;for(;(cJ<(int)A(oJ)->a.size());(void)((cJ++))){tcopy<float>(at(oJ,cJ),yJ,0);
}}
return true;return false;}
static V new_HxCone(){auto*self=new HxCone();V me_(K::Obj,self);{(self->chJ=mapA(arrOf({V((double)(0)),V((double)(1))}),[&](const auto&p0_,const auto&p1_)->V{{return [&]{auto*q_=new Ob257();V v_(K::Obj,q_);q_->loJ=new_XSVF();q_->l2J=0.0;q_->leJ=0.0;q_->thJ=0.0;q_->satJ=new_ZSat();q_->RJ=new_XRing(256.0);q_->bpJ=new_XSVF();return v_;}();}}));
{V z_(self->chJ);for(int y_=0;y_<len(z_);y_++){V cJ=at(z_,y_);{XSVF_set(O<XSVF>(O<Ob257>(cJ)->loJ),150.0,0.7,G().sr);

XSVF_set(O<XSVF>(O<Ob257>(cJ)->bpJ),2300.0,0.8,G().sr);
}}}
}return me_;}
static bool HxCone_process(HxCone*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);V iJ=at(insJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
if(((!tru(iJ))||(!tru(at(iJ,0))))){{V z_(oJ);for(int y_=0;y_<len(z_);y_++){V bJ=at(z_,y_);{tfill<float>(bJ,0.0);
}}}

return true;}
double mJ=tat<float>(at(PJ,0),0);double srJ=G().sr;double kaJ=(1.0-std::exp(((double)((-1))/(srJ*0.004))));double krJ=(1.0-std::exp(((double)((-1))/(srJ*0.09))));double ktJ=(1.0-std::exp(((double)((-1))/(srJ*0.5))));
{int cJ=0;for(;(cJ<(int)A(oJ)->a.size());(void)((cJ++))){V xJ=[&]()->V{V l_=at(iJ,cJ);return tru(l_)?l_:at(iJ,0);}();V yJ=at(oJ,cJ);V SJ=at(self->chJ,(cJ&1));

{int nJ=0;for(;(nJ<T<float>(xJ)->n);(void)((nJ++))){double sJ=tat<float>(xJ,nJ);double loJ=XSVF_run(O<XSVF>(O<Ob257>(SJ)->loJ),sJ);double hiJ=(sJ-loJ);double alJ=((loJ<0.0)?(-loJ):loJ);

(O<Ob257>(SJ)->leJ+=((alJ-O<Ob257>(SJ)->leJ)*((alJ>O<Ob257>(SJ)->leJ)?kaJ:krJ)));

double lgJ=(1.0/(1.0+((mJ*2.2)*O<Ob257>(SJ)->leJ)));

XSVF_run(O<XSVF>(O<Ob257>(SJ)->bpJ),hiJ);

double bJ=O<XSVF>(O<Ob257>(SJ)->bpJ)->bpJ;double kJ=(1.0+((mJ*5.0)*minj(1.0,((O<Ob257>(SJ)->leJ*1.6)+0.25))));double brJ=(ZSat_run(O<ZSat>(O<Ob257>(SJ)->satJ),(bJ*kJ))/kJ);

double vJ=((((loJ*lgJ)*(1.0+(0.12*mJ)))+hiJ)+((mJ*0.55)*(brJ-bJ)));

XRing_push(O<XRing>(O<Ob257>(SJ)->RJ),vJ);

double exJ=maxj((double)((-1)),minj(1.0,((loJ*lgJ)*1.8)));

(vJ=XRing_rd(O<XRing>(O<Ob257>(SJ)->RJ),V((6.0+((4.0*mJ)*exJ)))));

double pJ=(vJ*vJ);

(O<Ob257>(SJ)->thJ+=((pJ-O<Ob257>(SJ)->thJ)*ktJ));

tset<float>(yJ,nJ,(vJ*(1.0-((0.22*mJ)*minj(1.0,(O<Ob257>(SJ)->thJ*6.0))))));
}}
}}
return true;return false;}
static V new_HxFinish(){auto*self=new HxFinish();V me_(K::Obj,self);{double srJ=G().sr;
(self->cJ=mapA(arrOf({V((double)(0)),V((double)(1))}),[&](const auto&p0_,const auto&p1_)->V{{return [&]{auto*q_=new Ob260();V v_(K::Obj,q_);q_->tJ=new_ZSat();q_->eJ=new_ZSat();q_->shJ=new_TriBQ();q_->haJ=new_TriBQ();q_->ha2J=new_TriBQ();q_->khJ=new_TriBQ();q_->ksJ=new_TriBQ();return v_;}();}}));
{V z_(self->cJ);for(int y_=0;y_<len(z_);y_++){V cJ=at(z_,y_);{TriBQ_set(O<TriBQ>(O<Ob260>(cJ)->shJ),2.0,95.0,0.7,2.0,srJ);

TriBQ_set(O<TriBQ>(O<Ob260>(cJ)->haJ),1.0,5200.0,0.7,0.0,srJ);

TriBQ_set(O<TriBQ>(O<Ob260>(cJ)->ha2J),1.0,6200.0,0.7,0.0,srJ);

TriBQ_set(O<TriBQ>(O<Ob260>(cJ)->khJ),1.0,60.0,0.5,0.0,srJ);

TriBQ_set(O<TriBQ>(O<Ob260>(cJ)->ksJ),1.0,1500.0,0.5,0.0,srJ);
}}}
(self->shJ=new_TriBQ());
TriBQ_set(O<TriBQ>(self->shJ),1.0,180.0,0.7,0.0,srJ);
(self->whJ=new_TriBQ());
TriBQ_set(O<TriBQ>(self->whJ),1.0,320.0,0.7,0.0,srJ);
(self->apJ=mapA(arrOf({V((double)(307)),V((double)(701)),V((double)(1301)),V((double)(433)),V((double)(907)),V((double)(1609))}),[&](const auto&p0_,const auto&p1_)->V{double nJ=num(V(p0_));{return [&]{auto*q_=new Ob263();V v_(K::Obj,q_);q_->bJ=mkT<float>(2048.0);q_->iJ=0.0;q_->nJ=roundj(((nJ*srJ)/48000.0));return v_;}();}}));
(self->grJ=0.0);
(self->dtJ=0.0);
(self->msJ=0.0);
(self->pkJ=0.0);
(self->cnJ=0.0);
}return me_;}
static double HxFinish_ap1(HxFinish*self,V AJ,double xJ,double gJ){double dJ=tat<float>(O<Ob263>(AJ)->bJ,i32(O<Ob263>(AJ)->iJ));double yJ=(dJ-(gJ*xJ));
tset<float>(O<Ob263>(AJ)->bJ,i32(O<Ob263>(AJ)->iJ),(xJ+(gJ*yJ)));
(O<Ob263>(AJ)->iJ=fmodj((O<Ob263>(AJ)->iJ+1.0),O<Ob263>(AJ)->nJ));
return yJ;return NaN;}
static bool HxFinish_process(HxFinish*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);V iJ=at(insJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
if(((!tru(iJ))||(!tru(at(iJ,0))))){{V z_(oJ);for(int y_=0;y_<len(z_);y_++){V bJ=at(z_,y_);{tfill<float>(bJ,0.0);
}}}

return true;}
V xlJ=at(iJ,0);V xrJ=[&]()->V{V l_=at(iJ,1);return tru(l_)?l_:at(iJ,0);}();V LJ=at(oJ,0);V RrJ=[&]()->V{V l_=at(oJ,1);return tru(l_)?l_:at(oJ,0);}();double srJ=G().sr;bool onJ=(tat<float>(at(PJ,0),0)>0.5);double wJ=tat<float>(at(PJ,1),0);double gJ=tat<float>(at(PJ,2),0);double wdJ=tat<float>(at(PJ,3),0);double arJ=tat<float>(at(PJ,4),0);double lvJ=tat<float>(at(PJ,5),0);double GJ=(1.0+(2.6*wJ));double igJ=(1.0/(GJ*(1.0-(0.13*wJ))));double thrJ=((double)((-17))-(7.0*gJ));double kaJ=(1.0-std::exp(((double)((-1))/(srJ*0.012))));double krJ=(1.0-std::exp(((double)((-1))/(srJ*0.17))));double kdJ=(1.0-std::exp(((double)((-1))/(srJ*0.006))));double mkJ=powj(10.0,((2.2*gJ)/20.0));V AJ=at(self->cJ,0);V BJ=at(self->cJ,1);V apJ=self->apJ;
{int nJ=0;for(;(nJ<T<float>(xlJ)->n);(void)((nJ++))){double lJ=tat<float>(xlJ,nJ);double rJ=tat<float>(xrJ,nJ);

if(onJ){double l1J=(ZSat_run(O<ZSat>(O<Ob260>(AJ)->tJ),([&]{auto l_=lJ;auto s_=[&]{auto l_=(wJ*0.5);auto s_=[&]{auto l_=TriBQ_run(O<TriBQ>(O<Ob260>(AJ)->shJ),lJ);auto s_=lJ;return (l_-s_);}();return (l_*s_);}();return (l_+s_);}()*GJ))*igJ);double r1J=(ZSat_run(O<ZSat>(O<Ob260>(BJ)->tJ),([&]{auto l_=rJ;auto s_=[&]{auto l_=(wJ*0.5);auto s_=[&]{auto l_=TriBQ_run(O<TriBQ>(O<Ob260>(BJ)->shJ),rJ);auto s_=rJ;return (l_-s_);}();return (l_*s_);}();return (l_+s_);}()*GJ))*igJ);double wmJ=minj(1.0,(wJ*1.6));

(lJ=((lJ*(1.0-wmJ))+(l1J*wmJ)));

(rJ=((rJ*(1.0-wmJ))+(r1J*wmJ)));

double pwJ=(0.5*((lJ*lJ)+(rJ*rJ)));

(self->dtJ+=((pwJ-self->dtJ)*kdJ));

double ovJ=((4.342944819*std::log((self->dtJ+1e-9)))-thrJ);double tgJ=((ovJ>0.0)?((ovJ*0.5)*minj(1.0,(gJ*1.6))):0.0);

(self->grJ+=((tgJ-self->grJ)*((tgJ>self->grJ)?kaJ:krJ)));

double ggJ=(std::exp(((-self->grJ)*0.115129255))*mkJ);

(lJ*=ggJ);

(rJ*=ggJ);

double mJ=((lJ+rJ)*0.5);

double sJ=((lJ-rJ)*0.5);

if((wdJ>0.0)){double shJ=TriBQ_run(O<TriBQ>(self->shJ),sJ);

(sJ+=((shJ*wdJ)*0.9));

double mhJ=TriBQ_run(O<TriBQ>(self->whJ),mJ);double d1J=[&]{V a0_=at(apJ,2);double a1_=[&]{V a0_=at(apJ,1);double a1_=HxFinish_ap1(self,at(apJ,0),mhJ,0.6);double a2_=0.6;return HxFinish_ap1(self,std::move(a0_),a1_,a2_);}();double a2_=0.5;return HxFinish_ap1(self,std::move(a0_),a1_,a2_);}();double d2J=[&]{V a0_=at(apJ,5);double a1_=[&]{V a0_=at(apJ,4);double a1_=HxFinish_ap1(self,at(apJ,3),mhJ,0.6);double a2_=0.6;return HxFinish_ap1(self,std::move(a0_),a1_,a2_);}();double a2_=0.5;return HxFinish_ap1(self,std::move(a0_),a1_,a2_);}();

(sJ+=(((d1J-d2J)*wdJ)*0.2));
}

(lJ=(mJ+sJ));

(rJ=(mJ-sJ));

if((arJ>0.0)){[&]{auto o_=lJ;auto n_=(o_+((TriBQ_run(O<TriBQ>(O<Ob260>(AJ)->ha2J),ZSat_run(O<ZSat>(O<Ob260>(AJ)->eJ),(TriBQ_run(O<TriBQ>(O<Ob260>(AJ)->haJ),lJ)*5.0)))*arJ)*0.16));lJ=n_;return n_;}();

[&]{auto o_=rJ;auto n_=(o_+((TriBQ_run(O<TriBQ>(O<Ob260>(BJ)->ha2J),ZSat_run(O<ZSat>(O<Ob260>(BJ)->eJ),(TriBQ_run(O<TriBQ>(O<Ob260>(BJ)->haJ),rJ)*5.0)))*arJ)*0.16));rJ=n_;return n_;}();
}
}

double klJ=TriBQ_run(O<TriBQ>(O<Ob260>(AJ)->khJ),lJ);double kkJ=TriBQ_run(O<TriBQ>(O<Ob260>(BJ)->khJ),rJ);double e1J=(klJ+(0.6*TriBQ_run(O<TriBQ>(O<Ob260>(AJ)->ksJ),klJ)));double e2J=(kkJ+(0.6*TriBQ_run(O<TriBQ>(O<Ob260>(BJ)->ksJ),kkJ)));

(self->msJ+=(0.5*((e1J*e1J)+(e2J*e2J))));

tset<float>(LJ,nJ,(lJ*lvJ));

tset<float>(RrJ,nJ,(rJ*lvJ));

double paJ=maxj(((tat<float>(LJ,nJ)<0.0)?(-tat<float>(LJ,nJ)):tat<float>(LJ,nJ)),((tat<float>(RrJ,nJ)<0.0)?(-tat<float>(RrJ,nJ)):tat<float>(RrJ,nJ)));

if((paJ>self->pkJ)){(self->pkJ=paJ);
}
}}
(self->cnJ+=(double)(T<float>(xlJ)->n));
if((self->cnJ>=9600.0)){(self->post?self->post([&]{auto*q_=new Ob264();V v_(K::Obj,q_);q_->msJ=(self->msJ/self->cnJ);q_->grJ=self->grJ;q_->pkJ=self->pkJ;return v_;}()):(void)0);

(self->msJ=0.0);

(self->cnJ=0.0);

(self->pkJ=0.0);
}
return true;return false;}
static V new_HxGrain(){auto*self=new HxGrain();V me_(K::Obj,self);{(self->RJ=new_XRing((double)((int32_t)((uint32_t)1<<(18&31)))));
(self->gJ=mkArr());
(self->accJ=0.0);
(self->rsJ=77777.0);
(self->aaJ=new_TriBQ());
TriBQ_set(O<TriBQ>(self->aaJ),0.0,minj(9500.0,(G().sr*0.22)),0.7,0.0,G().sr);
}return me_;}
static double HxGrain_rnd(HxGrain*self){double xJ=self->rsJ;
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(13&31)));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^i32((double)((uint32_t)i32(xJ)>>(17&31))));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(5&31)));xJ=(double)(n_);return n_;}();
(self->rsJ=(double)((uint32_t)i32(xJ)>>(0&31)));
return (self->rsJ/4294967296.0);return NaN;}
static bool HxGrain_process(HxGrain*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V LJ=at(oJ,0);V RrJ=[&]()->V{V l_=at(oJ,1);return tru(l_)?l_:at(oJ,0);}();V iJ=at(insJ,0);V xJ=[&]()->V{V l_=iJ;return tru(l_)?at(iJ,0):l_;}();double srJ=G().sr;V RJ=self->RJ;V gsJ=self->gJ;double sizeJ=tat<float>(at(PJ,0),0);double densJ=tat<float>(at(PJ,1),0);double pitJ=tat<float>(at(PJ,2),0);double sprJ=tat<float>(at(PJ,3),0);bool frJ=(tat<float>(at(PJ,4),0)>0.5);double szJ=roundj(((0.02+((sizeJ*sizeJ)*0.38))*srJ));double rateJ=(2.0+((densJ*densJ)*58.0));double gainJ=(1.7/std::sqrt(maxj(1.0,((rateJ*szJ)/srJ))));
{int kJ=0;for(;(kJ<T<float>(LJ)->n);(void)((kJ++))){if((!frJ)){XRing_push(O<XRing>(RJ),(tru(xJ)?TriBQ_run(O<TriBQ>(self->aaJ),tat<float>(xJ,kJ)):0.0));
}

(self->accJ+=(rateJ/srJ));

if((self->accJ>=1.0)){(self->accJ-=1.0);

if(((int)A(gsJ)->a.size()<48)){double semiJ=[&]{auto l_=((pitJ-0.5)*24.0);auto s_=((((HxGrain_rnd(self)*2.0)-1.0)*sprJ)*7.0);return (l_+s_);}();double rJ=powj(2.0,(semiJ/12.0));double backJ=[&]{double a0_=((O<XRing>(RJ)->NJ-(szJ*3.0))-8.0);double a1_=[&]{auto l_=[&]{auto l_=(0.004*srJ);auto s_=(((HxGrain_rnd(self)*sprJ)*2.6)*srJ);return (l_+s_);}();auto s_=(maxj(1.0,rJ)*szJ);return (l_+s_);}();return minj(a0_,a1_);}();

A(gsJ)->a.push_back([&]{auto*q_=new Ob266();V v_(K::Obj,q_);q_->pJ=(O<XRing>(RJ)->abJ-backJ);q_->aJ=0.0;q_->nJ=szJ;q_->rJ=rJ;q_->panJ=(0.5+[&]{auto l_=(HxGrain_rnd(self)-0.5);auto s_=(0.35+sprJ);return (l_*s_);}());return v_;}());
}
}

double lJ=0.0;double qJ=0.0;

{int jJ=((int)A(gsJ)->a.size()-1);for(;(jJ>=0);(void)((jJ--))){V gJ=at(gsJ,jJ);

if((O<Ob266>(gJ)->aJ>=O<Ob266>(gJ)->nJ)){(slot(gsJ,jJ)=at(gsJ,((int)A(gsJ)->a.size()-1)));

pop(gsJ);

continue;}

double wJ=(0.5-(0.5*std::cos(((6.283185307*O<Ob266>(gJ)->aJ)/O<Ob266>(gJ)->nJ))));double vJ=(XRing_at(O<XRing>(RJ),V((O<Ob266>(gJ)->pJ+(O<Ob266>(gJ)->aJ*O<Ob266>(gJ)->rJ))))*wJ);

(lJ+=(vJ*(1.0-O<Ob266>(gJ)->panJ)));

(qJ+=(vJ*O<Ob266>(gJ)->panJ));

(O<Ob266>(gJ)->aJ++);
}}

tset<float>(LJ,kJ,((lJ*gainJ)*1.35));

tset<float>(RrJ,kJ,((qJ*gainJ)*1.35));
}}
return true;return false;}
static V new_HxHarm(){auto*self=new HxHarm();V me_(K::Obj,self);{(self->RJ=new_XRing((double)((int32_t)((uint32_t)1<<(16&31)))));
(self->earJ=new_ZEar(G().sr));
(self->vJ=arrOf({new_XVoice(),new_XVoice(),new_XVoice()}));
(self->sJ=arrOf({V((double)(4)),V((double)(7)),V((double)(9))}));
(self->lpJ=mapA(arrOf({V((double)(0)),V((double)(1)),V((double)(2))}),[&](const auto&p0_,const auto&p1_)->V{{V bJ=new_TriBQ();
TriBQ_set(O<TriBQ>(bJ),0.0,6500.0,0.7,0.0,G().sr);
return bJ;return V();}}));
(self->hpJ=mapA(arrOf({V((double)(0)),V((double)(1)),V((double)(2))}),[&](const auto&p0_,const auto&p1_)->V{{V bJ=new_TriBQ();
TriBQ_set(O<TriBQ>(bJ),1.0,110.0,0.7,0.0,G().sr);
return bJ;return V();}}));
}return me_;}
static bool HxHarm_process(HxHarm*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V yJ=at(oJ,0);V iJ=at(insJ,0);V xJ=[&]()->V{V l_=iJ;return tru(l_)?at(iJ,0):l_;}();
if((!tru(xJ))){tfill<float>(yJ,0.0);

return true;}
double keyJ=roundj(tat<float>(at(PJ,0),0));bool mnJ=(tat<float>(at(PJ,1),0)>0.5);bool mdJ=(tat<float>(at(PJ,2),0)>0.5);V EJ=self->earJ;V RJ=self->RJ;V VJ=self->vJ;V GJ=arrOf({V(tat<float>(at(PJ,3),0)),V(tat<float>(at(PJ,4),0)),V(tat<float>(at(PJ,5),0))});
V tJ=arrOf({V((double)((mnJ?3:4))),V((double)(7)),V((double)((mnJ?8:9)))});
if((((keyJ>=0.0)&&tru(O<ZEar>(EJ)->okJ))&&(O<ZEar>(EJ)->envJ>0.008))){V scJ=(mdJ?arrOf({V((double)(0)),V((double)(2)),V((double)(3)),V((double)(5)),V((double)(7)),V((double)(8)),V((double)(10))}):arrOf({V((double)(0)),V((double)(2)),V((double)(4)),V((double)(5)),V((double)(7)),V((double)(9)),V((double)(11))}));double pcJ=fmodj((fmodj((roundj((69.0+(12.0*std::log2((O<ZEar>(EJ)->f0J/440.0)))))-keyJ),12.0)+12.0),12.0);

int dJ=0;

{int kJ=0;for(;(kJ<7);(void)((kJ++))){if((num(at(scJ,kJ))<=pcJ)){(dJ=kJ);
}
}}

auto upJ=[&](double nJ)->double{return ((num(at(scJ,i32(fmodj(((double)(dJ)+nJ),7.0))))+(double)(((((double)(dJ)+nJ)>=7.0)?12:0)))-num(at(scJ,dJ)));};

(tJ=arrOf({V(upJ(2.0)),V(upJ(4.0)),V(upJ(5.0))}));
}
{int qJ=0;for(;(qJ<3);(void)((qJ++))){(slot(self->sJ,qJ)=at(tJ,qJ));
}}
{int kJ=0;for(;(kJ<T<float>(xJ)->n);(void)((kJ++))){XRing_push(O<XRing>(RJ),tat<float>(xJ,kJ));

ZEar_run(O<ZEar>(EJ),tat<float>(xJ,kJ),RJ);

double mJ=0.0;

{int qJ=0;for(;(qJ<3);(void)((qJ++))){if((num(at(GJ,qJ))>0.002)){[&]{auto o_=mJ;auto n_=(o_+[&]{auto l_=TriBQ_run(O<TriBQ>(at(self->hpJ,qJ)),TriBQ_run(O<TriBQ>(at(self->lpJ,qJ)),XVoice_run(O<XVoice>(at(VJ,qJ)),RJ,num(at(self->sJ,qJ)),G().sr)));auto s_=V(at(GJ,qJ));return (l_*num(s_));}());mJ=n_;return n_;}();
}
}}

tset<float>(yJ,kJ,mJ);
}}
{int cJ=1;for(;(cJ<(int)A(oJ)->a.size());(void)((cJ++))){tcopy<float>(at(oJ,cJ),yJ,0);
}}
return true;return false;}
static V new_HxSac(){auto*self=new HxSac();V me_(K::Obj,self);{double srJ=G().sr;
(self->RJ=new_XRing((double)((int32_t)((uint32_t)1<<(19&31)))));
(self->EJ=new_ZEar(srJ));
(self->FJ=new_XFDN(srJ));
(self->fkJ=V(""));
(self->VJ=mkArr());
{int iJ=0;for(;(iJ<8);(void)((iJ++))){A(self->VJ)->a.push_back([&]{auto*q_=new Ob279();V v_(K::Obj,q_);q_->onJ=0.0;q_->sJ=0.0;q_->lenJ=0.0;q_->aJ=0.0;q_->durJ=1.0;q_->semiJ=12.0;q_->gJ=0.0;q_->panJ=0.5;q_->phJ=0.0;q_->h1J=0.0;q_->h2J=0.0;q_->g1J=1.0;q_->g2J=1.0;return v_;}());
}}
(self->viJ=0.0);
(self->segJ=mkArr());
(self->markJ=(double)((-1)));
(self->flJ=0.0);
(self->rsJ=424242.0);
(self->upJ=arrOf({new_XVoice(),new_XVoice()}));
(self->lpJ=new_TriBQ());
TriBQ_set(O<TriBQ>(self->lpJ),0.0,5200.0,0.7,0.0,srJ);
(self->sLJ=new_ZSat());
(self->sRJ=new_ZSat());
(self->dvJ=new_XDiv(srJ));
(self->tAJ=(double)((-1)));
(self->wasJ=0.0);
(self->dryJ=1.0);
(self->keepJ=[&]{auto*q_=new Ob282();V v_(K::Obj,q_);q_->sJ=0.0;q_->lenJ=0.0;return v_;}());
(self->cnJ=0.0);
(self->hpJ=arrOf({V((double)(0)),V((double)(0))}));
}return me_;}
static double HxSac_rnd(HxSac*self){double xJ=self->rsJ;
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(13&31)));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^i32((double)((uint32_t)i32(xJ)>>(17&31))));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(5&31)));xJ=(double)(n_);return n_;}();
(self->rsJ=(double)((uint32_t)i32(xJ)>>(0&31)));
return (self->rsJ/4294967296.0);return NaN;}
static void HxSac_burnOne(HxSac*self,double sJ,double lenJ,double gJ,double durJ,double semiJ){V vJ=at(self->VJ,i32(self->viJ));
(self->viJ=fmodj((self->viJ+1.0),8.0));
(O<Ob279>(vJ)->onJ=1.0);
(O<Ob279>(vJ)->sJ=sJ);
(O<Ob279>(vJ)->lenJ=lenJ);
(O<Ob279>(vJ)->aJ=0.0);
(O<Ob279>(vJ)->durJ=roundj((durJ*G().sr)));
(O<Ob279>(vJ)->semiJ=semiJ);
(O<Ob279>(vJ)->gJ=gJ);
(O<Ob279>(vJ)->panJ=(0.5+[&]{auto l_=(0.42*(double)((tru((i32(self->viJ)&1))?1:(-1))));auto s_=(0.4+(0.6*HxSac_rnd(self)));return (l_*s_);}()));
(O<Ob279>(vJ)->phJ=0.0);
(O<Ob279>(vJ)->h1J=0.0);
(O<Ob279>(vJ)->h2J=0.5);
(O<Ob279>(vJ)->g1J=(O<Ob279>(vJ)->g2J=1.0));
(O<Ob279>(vJ)->o1J=V((double)(0)));
(O<Ob279>(vJ)->o2J=V((lenJ*0.1)));
}
static bool HxSac_process(HxSac*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V LJ=at(oJ,0);V RrJ=[&]()->V{V l_=at(oJ,1);return tru(l_)?l_:at(oJ,0);}();V iJ=at(insJ,0);
if(((!tru(iJ))||(!tru(at(iJ,0))))){tfill<float>(LJ,0.0);

if((!seq(RrJ,LJ))){tfill<float>(RrJ,0.0);
}

return true;}
V aJ=at(iJ,0);V bJ=[&]()->V{V l_=at(iJ,1);return tru(l_)?l_:at(iJ,0);}();double srJ=G().sr;double ofJ=tat<float>(at(PJ,0),0);double buJ=tat<float>(at(PJ,1),0);double riJ=tat<float>(at(PJ,2),0);double mixJ=tat<float>(at(PJ,3),0);int allJ=((tat<float>(at(PJ,4),0)>0.5)?1:0);V RJ=self->RJ;V EJ=self->EJ;V FJ=self->FJ;V k0J=[&]{auto l_=V(add(V(fixed((1.1+riJ),2)),V("|")));auto s_=V(V(fixed((1.6+(6.0*riJ)),1)));return add(l_,s_);}();
if((!seq(k0J,self->fkJ))){(self->fkJ=k0J);

XFDN_set(O<XFDN>(FJ),V((1.1+(0.6*riJ))),V((1.6+(6.0*riJ))),V((double)(7600)),1.8);
}
if(((tru(allJ)&&(!tru(self->wasJ)))&&(self->tAJ<0.0))){(self->tAJ=0.0);

double lenJ=roundj((0.9*srJ));

(self->keepJ=[&]{auto*q_=new Ob282();V v_(K::Obj,q_);q_->sJ=(O<XRing>(RJ)->abJ-lenJ);q_->lenJ=lenJ;return v_;}());

V sgJ=aslice(self->segJ,(-7));

int jJ=0;

{V z_(sgJ);for(int y_=0;y_<len(z_);y_++){V qJ=at(z_,y_);{if(((O<XRing>(RJ)->abJ-O<Ob285>(qJ)->sJ)<(O<XRing>(RJ)->NJ-(srJ*4.0)))){HxSac_burnOne(self,O<Ob285>(qJ)->sJ,O<Ob285>(qJ)->lenJ,0.9,(2.1-((double)(jJ)*0.09)),24.0);

(jJ++);
}
}}}

HxSac_burnOne(self,(O<XRing>(RJ)->abJ-lenJ),lenJ,1.0,2.2,24.0);
}
(self->wasJ=(double)(allJ));
double dkJ=std::exp(((double)((-1))/(srJ*(double)(((O<ZEar>(EJ)->envJ>0.01)?16:6)))));
{int nJ=0;for(;(nJ<T<float>(aJ)->n);(void)((nJ++))){double dlJ=tat<float>(aJ,nJ);double drJ=tat<float>(bJ,nJ);double sJ=((dlJ+drJ)*0.5);

XRing_push(O<XRing>(RJ),sJ);

ZEar_run(O<ZEar>(EJ),sJ,RJ);

if(tru(O<ZEar>(EJ)->onsetJ)){if((self->markJ>=0.0)){double lenJ=minj(((O<XRing>(RJ)->abJ-self->markJ)-roundj((0.006*srJ))),roundj((0.95*srJ)));

if((lenJ>(0.07*srJ))){A(self->segJ)->a.push_back([&]{auto*q_=new Ob285();V v_(K::Obj,q_);q_->sJ=((O<XRing>(RJ)->abJ-roundj((0.006*srJ)))-lenJ);q_->lenJ=lenJ;return v_;}());

if(((int)A(self->segJ)->a.size()>8)){shift(self->segJ);
}

if(((self->tAJ<0.0)&&(ofJ>0.01))){HxSac_burnOne(self,((O<XRing>(RJ)->abJ-roundj((0.006*srJ)))-lenJ),lenJ,1.0,(0.55+((2.1*(1.0-buJ))*(0.5+(0.5*riJ)))),(7.0+(roundj((riJ*2.0))*6.0)));

(self->flJ+=(((1.0-self->flJ)*(0.1+(0.2*ofJ)))*minj(1.0,(O<ZEar>(EJ)->envJ*14.0))));
}
}
}

(self->markJ=O<XRing>(RJ)->abJ);
}

(self->flJ*=dkJ);

double wlJ=0.0;double wrJ=0.0;

{int qJ=0;for(;(qJ<8);(void)((qJ++))){V vJ=at(self->VJ,qJ);

if((!tru(O<Ob279>(vJ)->onJ))){continue;}

double uJ=(O<Ob279>(vJ)->aJ/O<Ob279>(vJ)->durJ);

if((uJ>=1.0)){(O<Ob279>(vJ)->onJ=0.0);

continue;}

double rJ=powj(2.0,(((O<Ob279>(vJ)->semiJ*uJ)*uJ)/12.0));double GJ=(0.075*srJ);double stJ=(1.0/GJ);

(O<Ob279>(vJ)->h1J+=stJ);

(O<Ob279>(vJ)->h2J+=stJ);

if((O<Ob279>(vJ)->h1J>=1.0)){(O<Ob279>(vJ)->h1J-=1.0);

(O<Ob279>(vJ)->o1J=V([&]{auto l_=(((0.05+(0.85*uJ))*O<Ob279>(vJ)->lenJ)*0.7);auto s_=([&]{auto l_=HxSac_rnd(self);auto s_=O<Ob279>(vJ)->lenJ;return (l_*s_);}()*0.12);return (l_+s_);}()));

(O<Ob279>(vJ)->g1J=([&]{auto l_=HxSac_rnd(self);auto s_=((buJ*uJ)*0.9);return (l_<s_);}()?0.12:1.0));
}

if((O<Ob279>(vJ)->h2J>=1.0)){(O<Ob279>(vJ)->h2J-=1.0);

(O<Ob279>(vJ)->o2J=V([&]{auto l_=(((0.05+(0.85*uJ))*O<Ob279>(vJ)->lenJ)*0.7);auto s_=([&]{auto l_=HxSac_rnd(self);auto s_=O<Ob279>(vJ)->lenJ;return (l_*s_);}()*0.12);return (l_+s_);}()));

(O<Ob279>(vJ)->g2J=([&]{auto l_=HxSac_rnd(self);auto s_=((buJ*uJ)*0.9);return (l_<s_);}()?0.12:1.0));
}

double p1J=(O<Ob279>(vJ)->sJ+minj((O<Ob279>(vJ)->lenJ-2.0),num(add(O<Ob279>(vJ)->o1J,V(((O<Ob279>(vJ)->h1J*GJ)*rJ))))));double p2J=(O<Ob279>(vJ)->sJ+minj((O<Ob279>(vJ)->lenJ-2.0),num(add(O<Ob279>(vJ)->o2J,V(((O<Ob279>(vJ)->h2J*GJ)*rJ))))));double w1J=std::sin((3.141592653589793*O<Ob279>(vJ)->h1J));double w2J=std::sin((3.141592653589793*O<Ob279>(vJ)->h2J));

double yJ=[&]{auto l_=[&]{auto l_=((XRing_at(O<XRing>(RJ),V(p1J))*w1J)*w1J);auto s_=O<Ob279>(vJ)->g1J;return (l_*s_);}();auto s_=[&]{auto l_=((XRing_at(O<XRing>(RJ),V(p2J))*w2J)*w2J);auto s_=O<Ob279>(vJ)->g2J;return (l_*s_);}();return (l_+s_);}();

double hcJ=(0.01+((0.5*uJ)*uJ));

(O<Ob279>(vJ)->phJ+=((yJ-O<Ob279>(vJ)->phJ)*hcJ));

(yJ=(yJ-(O<Ob279>(vJ)->phJ*minj(1.0,(uJ*1.6)))));

double emJ=[&]{auto l_=(buJ*uJ);auto s_=([&]{auto l_=HxSac_rnd(self);auto s_=(0.004+((0.02*buJ)*uJ));return (l_<s_);}()?6:0);return (l_*(double)(s_));}();

(yJ=(yJ*(1.0+emJ)));

double AJ=((minj(1.0,(O<Ob279>(vJ)->aJ/(0.012*srJ)))*powj((1.0-uJ),1.15))*O<Ob279>(vJ)->gJ);

(yJ*=AJ);

(wlJ+=(yJ*(1.0-O<Ob279>(vJ)->panJ)));

(wrJ+=(yJ*O<Ob279>(vJ)->panJ));

(O<Ob279>(vJ)->aJ++);
}}

(wlJ*=(1.7*ofJ));

(wrJ*=(1.7*ofJ));

double f2J=(self->flJ*self->flJ);double lsJ=TriBQ_run(O<TriBQ>(self->lpJ),sJ);double glJ=((self->flJ>0.02)?(([&]{auto l_=(XVoice_run(O<XVoice>(at(self->upJ,0)),RJ,12.0,srJ)*0.8);auto s_=((XVoice_run(O<XVoice>(at(self->upJ,1)),RJ,19.0,srJ)*0.45)*riJ);return (l_+s_);}()*f2J)*1.1):0.0);

double dgJ=1.0;double subJ=0.0;

if((self->tAJ>=0.0)){double tJ=(self->tAJ/srJ);

(self->tAJ++);

(dgJ=((tJ<2.35)?maxj(0.0,(1.0-(tJ*40.0))):((tJ<2.6)?0.0:minj(1.0,((tJ-2.6)*60.0)))));

double brJ=(((tJ>2.3)&&(tJ<2.6))?maxj(0.0,(1.0-((tJ-2.3)*14.0))):1.0);

(wlJ*=(brJ*1.25));

(wrJ*=(brJ*1.25));

if((tJ>=2.6)){double uJ=(tJ-2.6);double pJ=(O<Ob282>(self->keepJ)->sJ+fmodj((uJ*srJ),maxj(1.0,(O<Ob282>(self->keepJ)->lenJ-2.0))));double eJ=(std::exp(((-uJ)*1.6))*minj(1.0,(uJ*300.0)));

(subJ=((std::sin(((2.0*3.141592653589793)*((52.0*uJ)+((10.0*(1.0-std::exp(((-uJ)*18.0))))/6.28))))*std::exp(((-uJ)*3.2)))*0.34));

double kJ=((XRing_at(O<XRing>(RJ),V(pJ))*eJ)*0.95);

(wlJ+=kJ);

(wrJ+=kJ);

(self->flJ=maxj(self->flJ,std::exp(((-uJ)*0.35))));
}

if((tJ>4.4)){(self->tAJ=(double)((-1)));
}
}

XFDN_run(O<XFDN>(FJ),(((((wlJ+wrJ)*0.42)+(glJ*0.7))+((lsJ*0.1)*self->flJ))+(subJ*0.1)));

double spJ=(0.5+(0.8*riJ));

double xlJ=((wlJ+(glJ*0.55))+(O<XFDN>(FJ)->LJ*spJ));double xrJ=((wrJ+(glJ*0.55))+(O<XFDN>(FJ)->RJ*spJ));

double kJ=(1.15+(buJ*1.2));

(xlJ=[&]{auto l_=((ZSat_run(O<ZSat>(self->sLJ),(xlJ*kJ))/kJ)*1.2);auto s_=subJ;return (l_+s_);}());

(xrJ=[&]{auto l_=((ZSat_run(O<ZSat>(self->sRJ),(xrJ*kJ))/kJ)*1.2);auto s_=subJ;return (l_+s_);}());

double dmJ=(dgJ*(1.0-((0.3*mixJ)*ofJ)));

[&]{const V&a_=LJ;const int i_=nJ;auto r_=f_ysoft(((dlJ*dmJ)+((xlJ*mixJ)*1.15)));tset<float>(a_,i_,r_);return r_;}();

[&]{const V&a_=RrJ;const int i_=nJ;auto r_=f_ysoft(((drJ*dmJ)+((xrJ*mixJ)*1.15)));tset<float>(a_,i_,r_);return r_;}();
}}
if(((self->cnJ+=(double)(T<float>(aJ)->n))>=2048.0)){(self->cnJ=0.0);

(self->post?self->post([&]{auto*q_=new Ob286();V v_(K::Obj,q_);q_->fJ=self->flJ;q_->tJ=((self->tAJ>=0.0)?(self->tAJ/srJ):(double)((-1)));return v_;}()):(void)0);
}
return true;return false;}
static V new_HxField(){auto*self=new HxField();V me_(K::Obj,self);{double srJ=G().sr;
(self->RJ=new_XRing((double)((int32_t)((uint32_t)1<<(19&31)))));
(self->EJ=new_ZEar(srJ));
(self->FJ=new_XFDN(srJ));
(self->fkJ=V(""));
(self->rsJ=1905.0);
(self->tlJ=new_TriBQ());
TriBQ_set(O<TriBQ>(self->tlJ),0.0,1100.0,0.7,0.0,srJ);
(self->hiJ=0.0);
(self->spJ=0.0);
(self->sgJ=1.0);
(self->rzJ=mkArr());
{int kJ=0;for(;(kJ<6);(void)((kJ++))){A(self->rzJ)->a.push_back(new_XSVF());
}}
(self->rfJ=0.0);
(self->tLJ=new_TriBQ());
(self->tRJ=new_TriBQ());
TriBQ_set(O<TriBQ>(self->tLJ),0.0,8200.0,0.6,0.0,srJ);
TriBQ_set(O<TriBQ>(self->tRJ),0.0,8200.0,0.6,0.0,srJ);
(self->sTJ=new_ZSat());
(self->sUJ=new_ZSat());
(self->lfJ=0.0);
(self->BJ=mkArr());
{int kJ=0;for(;(kJ<4);(void)((kJ++))){A(self->BJ)->a.push_back([&]{auto*q_=new Ob289();V v_(K::Obj,q_);q_->onJ=0.0;q_->sJ=0.0;q_->ivJ=0.0;q_->nxJ=0.0;q_->aJ=0.0;q_->gJ=0.0;q_->kJ=0.0;q_->lenJ=0.0;return v_;}());
}}
(self->biJ=0.0);
(self->twJ=arrOf({[&]{auto*q_=new Ob291();V v_(K::Obj,q_);q_->onJ=0.0;return v_;}(),[&]{auto*q_=new Ob291();V v_(K::Obj,q_);q_->onJ=0.0;return v_;}()}));
(self->tiJ=0.0);
(self->tbJ=0.0);
(self->dlJ=arrOf({V((double)(0)),V((double)(0))}));
(self->csJ=0.0);
(self->caJ=1000000000.0);
(self->cnJ=0.0);
(self->spkJ=0.0);
(self->bncJ=0.0);
(self->ageJ=0.0);
(self->rhJ=0.0);
}return me_;}
static double HxField_rnd(HxField*self){double xJ=self->rsJ;
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(13&31)));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^i32((double)((uint32_t)i32(xJ)>>(17&31))));xJ=(double)(n_);return n_;}();
[&]{auto o_=xJ;auto n_=(i32(o_)^(int32_t)((uint32_t)i32(xJ)<<(5&31)));xJ=(double)(n_);return n_;}();
(self->rsJ=(double)((uint32_t)i32(xJ)>>(0&31)));
return (self->rsJ/4294967296.0);return NaN;}
static bool HxField_process(HxField*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
V LJ=at(oJ,0);V RrJ=[&]()->V{V l_=at(oJ,1);return tru(l_)?l_:at(oJ,0);}();V iJ=at(insJ,0);
if(((!tru(iJ))||(!tru(at(iJ,0))))){tfill<float>(LJ,0.0);

if((!seq(RrJ,LJ))){tfill<float>(RrJ,0.0);
}

return true;}
V aJ=at(iJ,0);V bJ=[&]()->V{V l_=at(iJ,1);return tru(l_)?l_:at(iJ,0);}();double srJ=G().sr;double teJ=tat<float>(at(PJ,0),0);double nwJ=tat<float>(at(PJ,1),0);double eiJ=tat<float>(at(PJ,2),0);double enJ=tat<float>(at(PJ,3),0);double maJ=tat<float>(at(PJ,4),0);double liJ=tat<float>(at(PJ,5),0);double mixJ=tat<float>(at(PJ,6),0);int caJ=((tat<float>(at(PJ,7),0)>0.5)?1:0);V RJ=self->RJ;V EJ=self->EJ;V FJ=self->FJ;
V k0J=[&]{auto l_=V(add(V(fixed(maJ,2)),V("|")));auto s_=V(V(fixed(liJ,2)));return add(l_,s_);}();
if((!seq(k0J,self->fkJ))){(self->fkJ=k0J);

XFDN_set(O<XFDN>(FJ),V((0.7+(0.9*maJ))),V((0.9+((5.5*liJ)*liJ))),V((double)(7000)),1.6);
}
if((tru(O<ZEar>(EJ)->okJ)&&(std::fabs((O<ZEar>(EJ)->f0J-self->rfJ))>(self->rfJ*0.004)))){(self->rfJ=O<ZEar>(EJ)->f0J);

{int kJ=0;for(;(kJ<6);(void)((kJ++))){double fJ=(O<ZEar>(EJ)->f0J*num(at(arrOf({V((double)(1)),V((double)(2)),V((double)(3)),V((double)(1)),V((double)(2)),V((double)(4))}),kJ)));

while((fJ>7000.0)){(fJ/=2.0);
}

XSVF_set(O<XSVF>(at(self->rzJ,kJ)),(fJ*((kJ>2)?1.004:0.997)),(9.0+(14.0*enJ)),srJ);
}}
}else {if((!tru(self->rfJ))){(self->rfJ=196.0);

{int kJ=0;for(;(kJ<6);(void)((kJ++))){XSVF_set(O<XSVF>(at(self->rzJ,kJ)),(196.0*num(at(arrOf({V((double)(1)),V((double)(2)),V((double)(3)),V((double)(1)),V((double)(2)),V((double)(4))}),kJ))),12.0,srJ);
}}
}
}
double lagJ=roundj((0.34*srJ));double sDJ=std::exp(((double)((-1))/(0.00022*srJ)));double T0J=(0.13+(0.42*enJ));double restJ=(0.52+(0.4*maJ));double iqJ=(1.0/(9.0+(14.0*enJ)));bool kTJ=(teJ>0.01);bool kNJ=(nwJ>0.01);bool kEJ=(eiJ>0.01);
{int nJ=0;for(;(nJ<T<float>(aJ)->n);(void)((nJ++))){double dlJ=tat<float>(aJ,nJ);double drJ=tat<float>(bJ,nJ);double sJ=((dlJ+drJ)*0.5);

XRing_push(O<XRing>(RJ),sJ);

ZEar_run(O<ZEar>(EJ),sJ,RJ);

double wlJ=0.0;double wrJ=0.0;

double evJ=O<ZEar>(EJ)->envJ;

if(kTJ){double fJ=TriBQ_run(O<TriBQ>(self->tlJ),sJ);double thJ=((evJ*0.16)+0.0006);

if(((!tru(self->hiJ))&&(fJ>thJ))){(self->hiJ=1.0);

(self->spJ=1.0);

(self->sgJ=(-self->sgJ));

(self->spkJ=maxj(self->spkJ,minj(1.0,(evJ*5.0))));
}else {if((tru(self->hiJ)&&(fJ<(-thJ)))){(self->hiJ=0.0);

(self->spJ=0.55);

(self->sgJ=(-self->sgJ));
}
}

(self->spJ*=sDJ);

(self->lfJ+=((6.0+((34.0*enJ)*enJ))/srJ));

if((self->lfJ>=1.0)){(self->lfJ-=1.0);
}

double amJ=(0.72+((0.28*(double)(((self->lfJ<0.5)?1:(-1))))*enJ));double nzJ=((HxField_rnd(self)*2.0)-1.0);double zJ=(((((self->sgJ*self->spJ)*(0.75+((0.5*nzJ)*enJ)))*minj(1.0,(evJ*7.0)))*amJ)*(1.6+(2.4*enJ)));

double lJ=0.0;double rJ=0.0;

{int kJ=0;for(;(kJ<3);(void)((kJ++))){XSVF_run(O<XSVF>(at(self->rzJ,kJ)),zJ);

(lJ+=((O<XSVF>(at(self->rzJ,kJ))->bpJ*(1.0-((double)(kJ)*0.2)))*iqJ));

XSVF_run(O<XSVF>(at(self->rzJ,(kJ+3))),zJ);

(rJ+=((O<XSVF>(at(self->rzJ,(kJ+3)))->bpJ*(1.0-((double)(kJ)*0.2)))*iqJ));
}}

(lJ=TriBQ_run(O<TriBQ>(self->tLJ),ZSat_run(O<ZSat>(self->sTJ),((lJ*1.5)+(zJ*0.55)))));

(rJ=TriBQ_run(O<TriBQ>(self->tRJ),ZSat_run(O<ZSat>(self->sUJ),((rJ*1.5)+(zJ*0.55)))));

(wlJ+=((lJ*teJ)*0.42));

(wrJ+=((rJ*teJ)*0.42));
}

if(kNJ){if(tru(O<ZEar>(EJ)->onsetJ)){V BJ=at(self->BJ,i32(self->biJ));

(self->biJ=(double)((i32((self->biJ+1.0))&3)));

(O<Ob289>(BJ)->onJ=1.0);

(O<Ob289>(BJ)->sJ=(O<XRing>(RJ)->abJ-roundj((0.004*srJ))));

(O<Ob289>(BJ)->ivJ=(T0J*srJ));

(O<Ob289>(BJ)->nxJ=O<Ob289>(BJ)->ivJ);

(O<Ob289>(BJ)->aJ=0.0);

(O<Ob289>(BJ)->gJ=1.0);

(O<Ob289>(BJ)->kJ=0.0);

(O<Ob289>(BJ)->grJ=V((double)(0)));

(O<Ob289>(BJ)->lenJ=0.0);
}

{int qJ=0;for(;(qJ<4);(void)((qJ++))){V BJ=at(self->BJ,qJ);

if((!tru(O<Ob289>(BJ)->onJ))){continue;}

(O<Ob289>(BJ)->aJ++);

if((O<Ob289>(BJ)->aJ>=O<Ob289>(BJ)->nxJ)){(O<Ob289>(BJ)->ivJ*=restJ);

(O<Ob289>(BJ)->nxJ+=O<Ob289>(BJ)->ivJ);

(O<Ob289>(BJ)->gJ=powj(restJ,(O<Ob289>(BJ)->kJ*0.55)));

(O<Ob289>(BJ)->kJ++);

(O<Ob289>(BJ)->grJ=V((double)(1)));

(O<Ob289>(BJ)->pJ=V((double)(0)));

(O<Ob289>(BJ)->lenJ=maxj(48.0,minj((O<Ob289>(BJ)->ivJ*0.96),(0.24*srJ))));

if((O<Ob289>(BJ)->gJ>self->bncJ)){(self->bncJ=O<Ob289>(BJ)->gJ);
}

if(((O<Ob289>(BJ)->ivJ<(0.0035*srJ))||(O<Ob289>(BJ)->kJ>60.0))){(O<Ob289>(BJ)->onJ=0.0);

continue;}
}

if((tru(O<Ob289>(BJ)->grJ)&&(num(O<Ob289>(BJ)->pJ)<O<Ob289>(BJ)->lenJ))){double eJ=(minj(1.0,(num(O<Ob289>(BJ)->pJ)/40.0))*minj(1.0,((O<Ob289>(BJ)->lenJ-num(O<Ob289>(BJ)->pJ))/(O<Ob289>(BJ)->lenJ*0.5))));double yJ=([&]{auto l_=(XRing_at(O<XRing>(RJ),add(V(O<Ob289>(BJ)->sJ),O<Ob289>(BJ)->pJ))*eJ);auto s_=O<Ob289>(BJ)->gJ;return (l_*s_);}()*1.25);double pnJ=(0.5+((tru((i32(O<Ob289>(BJ)->kJ)&1))?0.4:(-0.4))*minj(1.0,((O<Ob289>(BJ)->ivJ/(T0J*srJ))*1.4))));

(wlJ+=(((yJ*(1.0-pnJ))*nwJ)*1.35));

(wrJ+=(((yJ*pnJ)*nwJ)*1.35));

[&]{double o_=num(O<Ob289>(BJ)->pJ);O<Ob289>(BJ)->pJ=V((o_+1.0));return o_;}();
}
}}
}

if(kEJ){V WJ=self->twJ;

if((self->tbJ<=0.0)){V VJ=at(WJ,i32(self->tiJ));

[&]{auto o_=self->tiJ;auto n_=(i32(o_)^1);self->tiJ=(double)(n_);return n_;}();

double plJ=minj(1.0,(evJ*6.0));double zJ=((((1.0-liJ)*0.65)+(enJ*0.2))+(plJ*0.25));int nstJ=((zJ<0.3)?2:((zJ<0.52)?5:((zJ<0.76)?7:12)));double DJ=powj(2.0,((double)(nstJ)/12.0));double beJ=(((DJ*DJ)-1.0)/((DJ*DJ)+1.0));double TJ=((0.7+(1.9*maJ))*srJ);

(O<Ob291>(VJ)->onJ=1.0);

(O<Ob291>(VJ)->aJ=V((double)(0)));

(O<Ob291>(VJ)->DJ=V(DJ));

(O<Ob291>(VJ)->t1J=V(((TJ*(1.0+beJ))/2.0)));

(O<Ob291>(VJ)->TJ=V(TJ));

(O<Ob291>(VJ)->dJ=V((double)(48)));

(O<Ob291>(VJ)->panJ=V((tru(self->tiJ)?0.88:0.12)));

(O<Ob291>(VJ)->lpJ=V((double)(0)));

(self->tbJ=(TJ-(0.05*srJ)));
}

(self->tbJ--);

{int qJ=0;for(;(qJ<2);(void)((qJ++))){V VJ=at(WJ,qJ);

if((!tru(O<Ob291>(VJ)->onJ))){continue;}

bool outJ=(num(O<Ob291>(VJ)->aJ)<num(O<Ob291>(VJ)->t1J));V rtJ=(outJ?V((1.0/num(O<Ob291>(VJ)->DJ))):O<Ob291>(VJ)->DJ);

[&]{auto o_=V(O<Ob291>(VJ)->dJ);auto n_=add(o_,V((1.0-num(rtJ))));O<Ob291>(VJ)->dJ=n_;return n_;}();

if((num(O<Ob291>(VJ)->dJ)<8.0)){(O<Ob291>(VJ)->dJ=V((double)(8)));
}

double distJ=(outJ?(num(O<Ob291>(VJ)->aJ)/num(O<Ob291>(VJ)->t1J)):(1.0-((num(O<Ob291>(VJ)->aJ)-num(O<Ob291>(VJ)->t1J))/(num(O<Ob291>(VJ)->TJ)-num(O<Ob291>(VJ)->t1J)))));double yJ=XRing_rd(O<XRing>(RJ),add(O<Ob291>(VJ)->dJ,V((double)(8))));

[&]{auto o_=V(O<Ob291>(VJ)->lpJ);auto n_=add(o_,V(((yJ-num(O<Ob291>(VJ)->lpJ))*(1.0-(0.72*distJ)))));O<Ob291>(VJ)->lpJ=n_;return n_;}();

double eJ=minj(1.0,(num(O<Ob291>(VJ)->aJ)/(0.03*srJ)),((num(O<Ob291>(VJ)->TJ)-num(O<Ob291>(VJ)->aJ))/(0.05*srJ)));double amJ=(eJ*(1.0-(0.45*distJ)));double pnJ=(0.5+((num(O<Ob291>(VJ)->panJ)-0.5)*distJ));

(wlJ+=((((num(O<Ob291>(VJ)->lpJ)*amJ)*(1.0-pnJ))*eiJ)*2.0));

(wrJ+=((((num(O<Ob291>(VJ)->lpJ)*amJ)*pnJ)*eiJ)*2.0));

if([&]{auto l_=[&]{double o_=num(O<Ob291>(VJ)->aJ);O<Ob291>(VJ)->aJ=V((o_+1.0));return o_+1.0;}();auto s_=V(O<Ob291>(VJ)->TJ);return (l_>=num(s_));}()){(O<Ob291>(VJ)->onJ=0.0);
}
}}
}

(self->csJ+=(((double)(caJ)-self->csJ)*0.002));

double xlJ=dlJ;double xrJ=drJ;

(slot(self->dlJ,0)=V((double)(0)));

if((self->csJ>0.001)){if(tru(O<ZEar>(EJ)->onsetJ)){(self->caJ=0.0);
}

(self->caJ++);

double cJ=self->csJ;double lsJ=roundj((0.11*srJ));

double rvJ=0.0;

{int hJ=0;for(;(hJ<2);(void)((hJ++))){double tJ=fmodj(((self->rhJ/lsJ)+((double)(hJ)*0.5)),1.0);

double agJ=std::floor((tJ*lsJ));

[&]{auto o_=rvJ;auto n_=(o_+[&]{auto l_=XRing_at(O<XRing>(RJ),V(((O<XRing>(RJ)->abJ-2.0)-(2.0*agJ))));auto s_=powj(std::sin((3.141592653589793*tJ)),2.0);return (l_*s_);}());rvJ=n_;return n_;}();
}}

(self->rhJ=fmodj((self->rhJ+1.0),lsJ));

double uJ=(self->caJ/lagJ);double swJ=((uJ<1.0)?((uJ*uJ)*1.5):0.0);

(xlJ=[&]{auto l_=(dlJ*(1.0-cJ));auto s_=(XRing_at(O<XRing>(RJ),V((O<XRing>(RJ)->abJ-lagJ)))*cJ);return (l_+s_);}());

(xrJ=[&]{auto l_=(drJ*(1.0-cJ));auto s_=(XRing_at(O<XRing>(RJ),V((O<XRing>(RJ)->abJ-lagJ)))*cJ);return (l_+s_);}());

(wlJ+=((rvJ*swJ)*cJ));

(wrJ+=((rvJ*swJ)*cJ));
}

XFDN_run(O<XFDN>(FJ),((wlJ+wrJ)*0.3));

double spJ=(0.35+(0.75*liJ));

(wlJ+=(O<XFDN>(FJ)->LJ*spJ));

(wrJ+=(O<XFDN>(FJ)->RJ*spJ));

double dmJ=(1.0-(0.35*mixJ));

[&]{const V&a_=LJ;const int i_=nJ;auto r_=f_ysoft(((xlJ*dmJ)+((wlJ*mixJ)*1.35)));tset<float>(a_,i_,r_);return r_;}();

[&]{const V&a_=RrJ;const int i_=nJ;auto r_=f_ysoft(((xrJ*dmJ)+((wrJ*mixJ)*1.35)));tset<float>(a_,i_,r_);return r_;}();
}}
if(((self->cnJ+=(double)(T<float>(aJ)->n))>=1536.0)){(self->cnJ=0.0);

V VJ=at(self->twJ,(i32(self->tiJ)^1));

(self->post?self->post([&]{auto*q_=new Ob296();V v_(K::Obj,q_);q_->sJ=(self->spkJ*teJ);q_->bJ=(self->bncJ*nwJ);q_->dJ=(tru(O<Ob291>(VJ)->onJ)?((num(O<Ob291>(VJ)->aJ)<num(O<Ob291>(VJ)->t1J))?(num(O<Ob291>(VJ)->aJ)/num(O<Ob291>(VJ)->t1J)):(1.0-((num(O<Ob291>(VJ)->aJ)-num(O<Ob291>(VJ)->t1J))/(num(O<Ob291>(VJ)->TJ)-num(O<Ob291>(VJ)->t1J))))):0.0);return v_;}()):(void)0);

(self->spkJ*=0.5);

(self->bncJ=0.0);
}
return true;return false;}
static V new_HxLim(){auto*self=new HxLim();V me_(K::Obj,self);{(self->gJ=0.0);
(self->sJ=0.0);
}return me_;}
static bool HxLim_process(HxLim*self,V insJ,V outsJ,V PJ){V oJ=at(outsJ,0);V iJ=at(insJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
if(((!tru(iJ))||(!tru(at(iJ,0))))){{V z_(oJ);for(int y_=0;y_<len(z_);y_++){V bJ=at(z_,y_);{tfill<float>(bJ,0.0);
}}}

return true;}
V xlJ=at(iJ,0);V xrJ=[&]()->V{V l_=at(iJ,1);return tru(l_)?l_:at(iJ,0);}();V LJ=at(oJ,0);V RJ=[&]()->V{V l_=at(oJ,1);return tru(l_)?l_:at(oJ,0);}();double srJ=G().sr;double GJ=powj(10.0,(tat<float>(at(PJ,0),0)/20.0));double cJ=powj(10.0,(tat<float>(at(PJ,1),0)/20.0));double kaJ=(1.0-std::exp(((double)((-1))/(srJ*0.0004))));double krJ=(1.0-std::exp(((double)((-1))/(srJ*maxj(0.02,tat<float>(at(PJ,2),0))))));double ksJ=(1.0-std::exp(((double)((-1))/(srJ*0.8))));
auto clJ=[&](double vJ)->double{double aJ=((vJ<0.0)?(-vJ):vJ);double kJ=(cJ*0.82);
return ((aJ<kJ)?vJ:((double)(((vJ<0.0)?(-1):1))*(kJ+((cJ-kJ)*std::tanh(((aJ-kJ)/(cJ-kJ)))))));return NaN;};
{int nJ=0;for(;(nJ<T<float>(xlJ)->n);(void)((nJ++))){double lJ=(tat<float>(xlJ,nJ)*GJ);double rJ=(tat<float>(xrJ,nJ)*GJ);double pJ=maxj(((lJ<0.0)?(-lJ):lJ),((rJ<0.0)?(-rJ):rJ));double tJ=((pJ>(cJ*0.9))?std::log((pJ/(cJ*0.9))):0.0);

(self->gJ+=((tJ-self->gJ)*((tJ>self->gJ)?kaJ:krJ)));

(self->sJ+=((self->gJ-self->sJ)*ksJ));

double gJ=std::exp((-maxj(self->gJ,(self->sJ*0.6))));

[&]{const V&a_=LJ;const int i_=nJ;auto r_=clJ((lJ*gJ));tset<float>(a_,i_,r_);return r_;}();

[&]{const V&a_=RJ;const int i_=nJ;auto r_=clJ((rJ*gJ));tset<float>(a_,i_,r_);return r_;}();
}}
return true;return false;}
static V new_HxShape(V oJ){auto*self=new HxShape();V me_(K::Obj,self);{V cJ=[&]()->V{V l_=[&]()->V{V l_=oJ;return tru(l_)?dget(oJ,"processorOptions"):l_;}();return tru(l_)?dget(dget(oJ,"processorOptions"),"curve"):l_;}();
(self->cJ=[&]()->V{V l_=cJ;return tru(l_)?l_:V::null();}());
(self->stJ=mkArr());
(self->onmsg=[=](const V&eJ)mutable->V{(self->cJ=[&]()->V{V l_=eJ;return tru(l_)?l_:V::null();}());
return V();},V());
}return me_;}
static V HxShape_mk(HxShape*self){return [&]{auto*q_=new Ob298();V v_(K::Obj,q_);q_->uJ=mkT<double>(12.0);q_->vJ=mkT<double>(6.0);q_->wJ=mkT<double>(6.0);q_->xJ=mkT<double>(6.0);q_->yJ=mkT<double>(6.0);q_->dJ=mkT<double>(12.0);return v_;}();return V();}
static bool HxShape_process(HxShape*self,V insJ,V outsJ){V iJ=at(insJ,0);V oJ=at(outsJ,0);
if(((!tru(oJ))||(!tru(at(oJ,0))))){return true;}
if(((!tru(iJ))||(!tru(at(iJ,0))))){{V z_(oJ);for(int y_=0;y_<len(z_);y_++){V bJ=at(z_,y_);{tfill<float>(bJ,0.0);
}}}

return true;}
V cJ=self->cJ;
{int chJ=0;for(;(chJ<(int)A(oJ)->a.size());(void)((chJ++))){V XJ=[&]()->V{V l_=at(iJ,chJ);return tru(l_)?l_:at(iJ,0);}();V YJ=at(oJ,chJ);

if((!tru(cJ))){tcopy<float>(YJ,XJ,0);

continue;}

V sJ=[&]()->V{V l_=at(self->stJ,chJ);return tru(l_)?l_:[&]{const V&a_=self->stJ;const int i_=chJ;auto r_=V(HxShape_mk(self));slot(a_,i_)=r_;return r_;}();}();int NJ=(T<float>(cJ)->n-1);double hJ=((double)(NJ)/2.0);V uJ=O<Ob298>(sJ)->uJ;V vJ=O<Ob298>(sJ)->vJ;V wJ=O<Ob298>(sJ)->wJ;V xxJ=O<Ob298>(sJ)->xJ;V yyJ=O<Ob298>(sJ)->yJ;V dJ=O<Ob298>(sJ)->dJ;

auto shJ=[&](double qJ)->double{double tJ=((qJ+1.0)*hJ);
if((tJ<=0.0)){return tat<float>(cJ,0);}
if((tJ>=(double)(NJ))){return tat<float>(cJ,NJ);}
int kJ=(i32(tJ)|0);double fJ=(tJ-(double)(kJ));
return (tat<float>(cJ,kJ)+((tat<float>(cJ,(kJ+1))-tat<float>(cJ,kJ))*fJ));return NaN;};

{int nJ=0;for(;(nJ<T<float>(XJ)->n);(void)((nJ++))){double zJ=(tat<float>(XJ,nJ)+1e-20);

double aJ=zJ;double bJ=zJ;double tJ=NaN;

(tJ=(((aJ-tat<double>(uJ,1))*num(at(g_SA,0)))+tat<double>(uJ,0)));

tset<double>(uJ,0,aJ);

tset<double>(uJ,1,tJ);

(aJ=tJ);

(tJ=(((aJ-tat<double>(uJ,3))*num(at(g_SA,1)))+tat<double>(uJ,2)));

tset<double>(uJ,2,aJ);

tset<double>(uJ,3,tJ);

(aJ=tJ);

(tJ=(((aJ-tat<double>(uJ,5))*num(at(g_SA,2)))+tat<double>(uJ,4)));

tset<double>(uJ,4,aJ);

tset<double>(uJ,5,tJ);

(aJ=tJ);

(tJ=(((bJ-tat<double>(uJ,7))*num(at(g_SB,0)))+tat<double>(uJ,6)));

tset<double>(uJ,6,bJ);

tset<double>(uJ,7,tJ);

(bJ=tJ);

(tJ=(((bJ-tat<double>(uJ,9))*num(at(g_SB,1)))+tat<double>(uJ,8)));

tset<double>(uJ,8,bJ);

tset<double>(uJ,9,tJ);

(bJ=tJ);

(tJ=(((bJ-tat<double>(uJ,11))*num(at(g_SB,2)))+tat<double>(uJ,10)));

tset<double>(uJ,10,bJ);

tset<double>(uJ,11,tJ);

(bJ=tJ);

double r0J=0.0;double r1J=0.0;

{int kJ=0;for(;(kJ<2);(void)((kJ++))){double eJ=(tru(kJ)?bJ:aJ);

double pJ=eJ;double qJ=eJ;

(tJ=(((pJ-tat<double>(vJ,1))*num(at(g_SC,0)))+tat<double>(vJ,0)));

tset<double>(vJ,0,pJ);

tset<double>(vJ,1,tJ);

(pJ=tJ);

(tJ=(((pJ-tat<double>(vJ,3))*num(at(g_SC,1)))+tat<double>(vJ,2)));

tset<double>(vJ,2,pJ);

tset<double>(vJ,3,tJ);

(pJ=tJ);

(tJ=(((qJ-tat<double>(vJ,5))*num(at(g_SD,0)))+tat<double>(vJ,4)));

tset<double>(vJ,4,qJ);

tset<double>(vJ,5,tJ);

(qJ=tJ);

(pJ=shJ(pJ));

(qJ=shJ(qJ));

double gJ=qJ;double mJ=pJ;

(tJ=(((gJ-tat<double>(wJ,1))*num(at(g_SC,0)))+tat<double>(wJ,0)));

tset<double>(wJ,0,gJ);

tset<double>(wJ,1,tJ);

(gJ=tJ);

(tJ=(((gJ-tat<double>(wJ,3))*num(at(g_SC,1)))+tat<double>(wJ,2)));

tset<double>(wJ,2,gJ);

tset<double>(wJ,3,tJ);

(gJ=tJ);

(tJ=(((mJ-tat<double>(wJ,5))*num(at(g_SD,0)))+tat<double>(wJ,4)));

tset<double>(wJ,4,mJ);

tset<double>(wJ,5,tJ);

(mJ=tJ);

double rJ=(0.5*(gJ+mJ));

if(tru(kJ)){(r1J=rJ);
}else {(r0J=rJ);
}
}}

(aJ=r1J);

(bJ=r0J);

(tJ=(((aJ-tat<double>(dJ,1))*num(at(g_SA,0)))+tat<double>(dJ,0)));

tset<double>(dJ,0,aJ);

tset<double>(dJ,1,tJ);

(aJ=tJ);

(tJ=(((aJ-tat<double>(dJ,3))*num(at(g_SA,1)))+tat<double>(dJ,2)));

tset<double>(dJ,2,aJ);

tset<double>(dJ,3,tJ);

(aJ=tJ);

(tJ=(((aJ-tat<double>(dJ,5))*num(at(g_SA,2)))+tat<double>(dJ,4)));

tset<double>(dJ,4,aJ);

tset<double>(dJ,5,tJ);

(aJ=tJ);

(tJ=(((bJ-tat<double>(dJ,7))*num(at(g_SB,0)))+tat<double>(dJ,6)));

tset<double>(dJ,6,bJ);

tset<double>(dJ,7,tJ);

(bJ=tJ);

(tJ=(((bJ-tat<double>(dJ,9))*num(at(g_SB,1)))+tat<double>(dJ,8)));

tset<double>(dJ,8,bJ);

tset<double>(dJ,9,tJ);

(bJ=tJ);

(tJ=(((bJ-tat<double>(dJ,11))*num(at(g_SB,2)))+tat<double>(dJ,10)));

tset<double>(dJ,10,bJ);

tset<double>(dJ,11,tJ);

(bJ=tJ);

tset<float>(YJ,nJ,(0.5*(aJ+bJ)));
}}
}}
return true;return false;}
static V new_HxClock(){auto*self=new HxClock();V me_(K::Obj,self);{HxClock_z(self);
(self->onmsg=[=](const V&eJ)mutable->V{V dJ=eJ;
if((seq(dJ,V("zero")))){HxClock_z(self);
}else {if((tru(dJ)&&tru(dget(dJ,"lag")))){(self->tplJ=dget(dJ,"lag"));

(self->gapJ=dget(dJ,"gap"));

(self->repsJ=dget(dJ,"reps"));

(self->recJ=mkT<float>((num(dget(dJ,"gap"))*num(dget(dJ,"reps")))));

(self->kJ=0.0);
}
}
return V();},V());
}return me_;}
static void HxClock_z(HxClock*self){(self->t0J=0.0);
(self->avgJ=V::null());
(self->exJ=0.0);
(self->frJ=0.0);
(self->blJ=mkArr());
(self->lastJ=0.0);
(self->nJ=0.0);
}
static bool HxClock_process(HxClock*self,V insJ,V outsJ){double tJ=nowms();double aJ=(G().ct*1000.0);V oJ=at(at(outsJ,0),0);
if((tJ!=self->t0J)){double lateJ=(tJ-aJ);

if((tru(self->t0J)&&tru(self->frJ))){A(self->blJ)->a.push_back(V(self->frJ));

if(((int)A(self->blJ)->a.size()>60)){shift(self->blJ);
}
}

(self->frJ=0.0);

(self->t0J=tJ);

if(((nil(self->avgJ))||(self->nJ<20.0))){(self->avgJ=V(((nil(self->avgJ))?lateJ:minj(num(self->avgJ),lateJ))));
}

double xJ=(lateJ-num(self->avgJ));

if(((self->nJ>=20.0)&&(xJ>self->exJ))){(self->exJ=xJ);
}

[&]{auto o_=V(self->avgJ);auto n_=add(o_,V((xJ*((xJ<0.0)?0.05:0.0005))));self->avgJ=n_;return n_;}();

(self->nJ++);
}
(self->frJ+=128.0);
if(tru(self->recJ)){V xJ=at(at(insJ,0),0);V gJ=self->gapJ;int LJ=len(self->tplJ);

{int iJ=0;for(;(iJ<128);(void)((iJ++)),(void)((self->kJ++))){if((self->kJ>=(double)(T<float>(self->recJ)->n))){break;}

double pJ=fmodj(self->kJ,num(gJ));

tset<float>(oJ,iJ,num(((pJ<(double)(LJ))?atAny(self->tplJ,i32(pJ)):V((double)(0)))));

tset<float>(self->recJ,i32(self->kJ),(tru(xJ)?tat<float>(xJ,iJ):0.0));
}}

if((self->kJ>=(double)(T<float>(self->recJ)->n))){(self->post?self->post([&]{auto*q_=new Ob300();V v_(K::Obj,q_);q_->recJ=self->recJ;return v_;}()):(void)0);

(self->recJ=V::null());
}
}
if(((tJ-self->lastJ)>400.0)){(self->lastJ=tJ);

V bJ=sortA(aslice(self->blJ),[&](const auto&p0_,const auto&p1_)->double{double pJ=num(V(p0_));double qJ=num(V(p1_));{return (pJ-qJ);}});

(self->post?self->post([&]{auto*q_=new Ob301();V v_(K::Obj,q_);q_->exJ=roundj(self->exJ);q_->bufJ=[&]()->double{V l_=at(bJ,((int)A(bJ)->a.size()>>(1&31)));return tru(l_)?num(l_):0.0;}();return v_;}()):(void)0);
}
return true;return false;}
struct ParDef{const char*name;double def;};struct ProcDef{const char*name;V(*make)(const V&);void(*run)(Ref*,const V&,const V&,const V&);std::vector<ParDef>par;};
inline const std::vector<ProcDef>&procDefs(){static const std::vector<ProcDef>d={
{"hx-gate",[](const V&a){(void)a;return new_HxGate();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxGate_process((HxGate*)s,i,o,p);},{{"thr",-62},{"on",1}}},
{"hx-warp",[](const V&a){(void)a;return new_HxWarp();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxWarp_process((HxWarp*)s,i,o,p);},{{"mix",1},{"ramp",0},{"full",0},{"shift",12}}},
{"hx-tube",[](const V&a){(void)a;return new_HxTube();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxTube_process((HxTube*)s,i,o,p);},{{"hd",1},{"feel",0.5},{"k",2},{"mode",0},{"sag",0.4},{"bias",0.04},{"blk",0.5},{"asy",1}}},
{"hx-deity",[](const V&a){(void)a;return new_HxDeity();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxDeity_process((HxDeity*)s,i,o,p);},{{"mode",0},{"amt",0.6},{"time",0.5},{"mix",0.6},{"hell",0}}},
{"hx-clean",[](const V&a){(void)a;return new_HxClean();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxClean_process((HxClean*)s,i,o,p);},{{"on",1},{"amt",0.75}}},
{"hx-chamber",[](const V&a){(void)a;return new_HxChamber();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxChamber_process((HxChamber*)s,i,o,p);},{{"decay",0.5},{"echo",0.3},{"prism",0.5},{"mix",0.4},{"big",0}}},
{"hx-violin",[](const V&a){(void)a;return new_HxViolin();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxViolin_process((HxViolin*)s,i,o,p);},{{"bow",0.45},{"vib",0.5},{"tone",0.5}}},
{"hx-aurora",[](const V&a){(void)a;return new_HxAurora();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxAurora_process((HxAurora*)s,i,o,p);},{{"sound",0},{"color",0.5},{"motion",0.5},{"mix",0.6},{"hold",0}}},
{"hx-time",[](const V&a){(void)a;return new_HxTime();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxTime_process((HxTime*)s,i,o,p);},{{"year",0.15},{"travel",0.45},{"rep",0.4},{"flux",0.35},{"mix",0.4},{"jump",0}}},
{"hx-rocket",[](const V&a){(void)a;return new_HxRocket();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxRocket_process((HxRocket*)s,i,o,p);},{{"asc",0.5},{"burn",0.4},{"trail",0.35},{"mix",0.5},{"thrust",0}}},
{"hx-liquid",[](const V&a){(void)a;return new_HxLiquid();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxLiquid_process((HxLiquid*)s,i,o,p);},{{"flow",0.35},{"alloy",0.5},{"melt",0.55},{"mix",0.5},{"merc",0}}},
{"hx-golden",[](const V&a){(void)a;return new_HxGolden();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxGolden_process((HxGolden*)s,i,o,p);},{{"spiral",0.75},{"size",0.4},{"bloom",0.5},{"mix",0.4},{"phi",0}}},
{"hx-mason",[](const V&a){(void)a;return new_HxMason();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxMason_process((HxMason*)s,i,o,p);},{{"deg",0.5},{"temple",0.5},{"ritual",0.35},{"mix",0.45},{"secret",0}}},
{"hx-listen",[](const V&a){(void)a;return new_HxListen();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxListen_process((HxListen*)s,i,o);},{}},
{"hx-rec",[](const V&a){(void)a;return new_HxRec();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxRec_process((HxRec*)s,i,o);},{}},
{"hx-comp",[](const V&a){(void)a;return new_HxComp();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxComp_process((HxComp*)s,i,o,p);},{{"sus",0.45},{"atk",0.35}}},
{"hx-cone",[](const V&a){(void)a;return new_HxCone();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxCone_process((HxCone*)s,i,o,p);},{{"amt",0.35}}},
{"hx-finish",[](const V&a){(void)a;return new_HxFinish();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxFinish_process((HxFinish*)s,i,o,p);},{{"on",1},{"warm",0.3},{"glue",0.3},{"width",0.25},{"air",0.25},{"lvl",1}}},
{"hx-grain",[](const V&a){(void)a;return new_HxGrain();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxGrain_process((HxGrain*)s,i,o,p);},{{"size",0.4},{"dens",0.5},{"pit",0.5},{"spr",0.3},{"frz",0}}},
{"hx-harm",[](const V&a){(void)a;return new_HxHarm();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxHarm_process((HxHarm*)s,i,o,p);},{{"key",-1},{"min",0},{"mode",0},{"v3",0.6},{"v5",0.5},{"v6",0}}},
{"hx-sacrifice",[](const V&a){(void)a;return new_HxSac();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxSac_process((HxSac*)s,i,o,p);},{{"offer",0.6},{"burn",0.4},{"rise",0.6},{"mix",0.6},{"all",0}}},
{"hx-field",[](const V&a){(void)a;return new_HxField();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxField_process((HxField*)s,i,o,p);},{{"te",0.33},{"nw",0.33},{"ei",0.33},{"energy",0.5},{"mass",0.5},{"light",0.5},{"mix",0.55},{"caus",0}}},
{"hx-lim",[](const V&a){(void)a;return new_HxLim();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxLim_process((HxLim*)s,i,o,p);},{{"gain",0},{"ceil",-3},{"rel",0.15}}},
{"hx-shape",[](const V&a){(void)a;return new_HxShape(a);},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxShape_process((HxShape*)s,i,o);},{}},
{"hx-clock",[](const V&a){(void)a;return new_HxClock();},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;HxClock_process((HxClock*)s,i,o);},{}}};return d;}
}  // namespace jsr
#if defined(__clang__)
#pragma clang diagnostic pop
#endif
