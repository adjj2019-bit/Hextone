// Renders each test script both in Chrome (real Web Audio, OfflineAudioContext) and in the native engine, then compares.
import {chromium} from '/opt/npm-tools/node_modules/playwright/index.mjs';
import fs from 'fs'; import {execFileSync} from 'child_process';
const sr=48000, dur=2.0, N=Math.round(sr*dur);
// guitar-like input: plucked notes with harmonics, plus a little noise
const input=new Float32Array(N);let seed=3;const rnd=()=>{seed=(seed*1103515245+12345)%2147483648;return seed/2147483648};
[[0,82.4],[0.5,110],[1.0,146.8],[1.3,196],[1.6,98]].forEach(([t0,f])=>{const s=Math.round(t0*sr);for(let h=1;h<=10;h++){const a=.25/h,ph=rnd()*6.28;for(let i=0;s+i<N;i++){const t=i/sr;input[s+i]+=a*Math.sin(2*Math.PI*f*h*t+ph)*Math.exp(-t*(1.5+h*.6))*Math.min(1,i/24)}}});
for(let i=0;i<N;i++)input[i]+=(rnd()*2-1)*.002;
fs.writeFileSync('/tmp/hx_in.f32',Buffer.from(input.buffer));
const b64=a=>Buffer.from(new Float32Array(a).buffer).toString('base64');
const tanhCurve=k=>{const n=4096,c=new Float32Array(n);for(let i=0;i<n;i++){const x=i*2/(n-1)-1;c[i]=Math.tanh(k*x)}return {$f32:b64(c)}};
const IN=["new",1,"MediaStreamSource",{}];
const cases={};
const chain=(nodes,extra=[])=>({sr,dur,steps:[{t:0,cmds:[IN,...nodes,...extra]}]});
// biquads
[["lowpass",1200,.7,0],["lowpass",5000,-3,0],["highpass",150,.6,0],["peaking",800,.7,4],["lowshelf",250,.7,-6],["highshelf",2500,.7,5],["bandpass",1000,2,0],["notch",60,5,0],["allpass",500,.7,0]].forEach(([ty,f,q,g],i)=>{
 cases['biquad_'+ty+'_'+i]=chain([["new",2,"BiquadFilter",{}],["set",2,"type",ty],["pv",2,"frequency",f],["pv",2,"Q",q],["pv",2,"gain",g],["con",1,2],["con",2,0]])});
// waveshaper
["none","2x","4x"].forEach(os=>{cases['shaper_'+os]=chain([["new",2,"Gain",{}],["pv",2,"gain",3],["new",3,"WaveShaper",{}],["set",3,"curve",tanhCurve(2.5)],["set",3,"oversample",os],["con",1,2],["con",2,3],["con",3,0]])});
// IIR (3rd order, like a tone stack)
cases.iir=chain([["new",2,"IIRFilter",{feedforward:[0.0281,0.0123,-0.0204,-0.0033],feedback:[1,-2.48,2.06,-0.575]}],["con",1,2],["con",2,0]]);
// convolver: short mono IR (no normalize) and long stereo IR (normalize, exercises the tail stage)
{const L=2400,h=new Float32Array(L);let s2=9;for(let i=0;i<L;i++){s2=(s2*69069+1)%4294967296;h[i]=((s2/4294967296)*2-1)*Math.exp(-i/400)}h[0]=1;
 cases.conv_short=chain([["buf",7,sr,[{$f32:b64(h)}]],["new",2,"Convolver",{}],["set",2,"normalize",false],["set",2,"buffer",7],["con",1,2],["con",2,0]]);
 const L2=Math.round(sr*1.5),hl=new Float32Array(L2),hr=new Float32Array(L2);for(let i=0;i<L2;i++){s2=(s2*69069+1)%4294967296;hl[i]=((s2/4294967296)*2-1)*Math.exp(-i/(sr*.35));s2=(s2*69069+1)%4294967296;hr[i]=((s2/4294967296)*2-1)*Math.exp(-i/(sr*.35))}
 cases.conv_long=chain([["buf",8,sr,[{$f32:b64(hl)},{$f32:b64(hr)}]],["new",2,"Convolver",{}],["set",2,"buffer",8],["con",1,2],["con",2,0]]);}
// delay with feedback loop, and modulated delay
cases.delay_fb=chain([["new",2,"Delay",{maxDelayTime:1}],["pv",2,"delayTime",.25],["new",3,"Gain",{}],["pv",3,"gain",.5],["con",1,2],["con",2,3],["con",3,2],["con",2,0],["con",1,0]]);
cases.delay_mod=chain([["new",2,"Delay",{maxDelayTime:.05}],["pv",2,"delayTime",.0072],["new",3,"Oscillator",{}],["set",3,"type","triangle"],["pv",3,"frequency",.6],["new",4,"Gain",{}],["pv",4,"gain",.0025],["con",3,4],["conp",4,2,"delayTime"],["call",3,"start",[0]],["con",1,2],["con",2,0]]);
// stereo panner, splitter and merger
cases.panner=chain([["new",2,"StereoPanner",{}],["pv",2,"pan",.4],["con",1,2],["con",2,0]]);
cases.split_merge=chain([["new",2,"StereoPanner",{}],["pv",2,"pan",-.6],["new",3,"ChannelSplitter",{numberOfOutputs:2}],["new",4,"ChannelMerger",{numberOfInputs:2}],["con",1,2],["con",2,3],["con",3,4,0,1],["con",3,4,1,0],["con",4,0]]);
// compressor (like the Compressor pedal)
cases.comp=chain([["new",2,"Gain",{}],["pv",2,"gain",3],["new",3,"DynamicsCompressor",{}],["pv",3,"threshold",-30],["pv",3,"knee",8],["pv",3,"ratio",8],["pv",3,"attack",.003],["pv",3,"release",.28],["con",1,2],["con",2,3],["con",3,0]]);
// automation on an oscillator through a gain
{const q=128/sr;cases.automation={sr,dur,steps:[{t:0,cmds:[["new",2,"Oscillator",{}],["pv",2,"frequency",220],["new",3,"Gain",{}],["ps",3,"gain","sv",0,0],["ps",3,"gain","st",.8,.1,.05],["ps",3,"gain","sv",.5,.6],["ps",3,"gain","lr",.1,.9],["ps",3,"gain","er",.6,1.2],["con",2,3],["con",3,0],["call",2,"start",[0]]]},{t:q*600,cmds:[["ps",3,"gain","st",.2,q*600,.02]]}]}}
// low-frequency oscillator shapes
["sine","triangle","square","sawtooth"].forEach(w=>{cases['osc_'+w]={sr,dur,steps:[{t:0,cmds:[["new",2,"Oscillator",{}],["set",2,"type",w],["pv",2,"frequency",3],["new",3,"Gain",{}],["pv",3,"gain",.3],["con",2,3],["con",3,0],["call",2,"start",[0]]]}]}});
// worklets: gate and tube stages
const P=(o)=>Object.entries(o).map(([name,defaultValue])=>({name,defaultValue}));
cases.gate={sr,dur,steps:[{t:0,cmds:[IN,["new",2,"Worklet",{name:"hx-gate",numberOfInputs:1,numberOfOutputs:1,outputChannelCount:[1],params:P({thr:-62,on:1})}],["pv",2,"thr",-30],["con",1,2],["con",2,0]]}]};
cases.tube0={sr,dur,steps:[{t:0,cmds:[IN,["new",5,"Gain",{}],["pv",5,"gain",2.5],["new",2,"Worklet",{name:"hx-tube",numberOfInputs:1,numberOfOutputs:1,outputChannelCount:[1],params:P({k:2,mode:0,sag:.4,bias:.04,blk:.5})}],["pv",2,"k",2.2],["pv",2,"blk",.6],["con",1,5],["con",5,2],["con",2,0]]}]};
cases.tube1={sr,dur,steps:[{t:0,cmds:[IN,["new",5,"Gain",{}],["pv",5,"gain",2.5],["new",2,"Worklet",{name:"hx-tube",numberOfInputs:1,numberOfOutputs:1,outputChannelCount:[1],params:P({k:2,mode:0,sag:.4,bias:.04,blk:.5})}],["pv",2,"mode",1],["pv",2,"sag",.6],["con",1,5],["con",5,2],["con",2,0]]}]};
// impulse train test for the feedback loop timing
cases.delay_fb_imp=chain([["new",2,"Delay",{maxDelayTime:1}],["pv",2,"delayTime",.25],["new",3,"Gain",{}],["pv",3,"gain",.5],["con",1,2],["con",2,3],["con",3,2],["con",2,0]]);
cases.delay_plain=chain([["new",2,"Delay",{maxDelayTime:1}],["pv",2,"delayTime",.25],["con",1,2],["con",2,0]]);
const only=process.argv[2];
const gate=fs.readFileSync('/tmp/gate_src.js','utf8');
const b=await chromium.launch({executablePath:'/usr/bin/google-chrome',args:['--no-sandbox']});const p=await b.newPage();await p.goto('http://localhost:8765/');
await p.evaluate(src=>{window.GATE=src;
 window.runScript=async(S,inp)=>{const sr=S.sr,len=Math.round(S.dur*sr),ctx=new OfflineAudioContext(2,len,sr);
  const u=URL.createObjectURL(new Blob([GATE],{type:'application/javascript'}));await ctx.audioWorklet.addModule(u);
  const dec=j=>{if(j&&j.$f32){const s=atob(j.$f32),a=new Uint8Array(s.length);for(let i=0;i<s.length;i++)a[i]=s.charCodeAt(i);return new Float32Array(a.buffer)}return Float32Array.from(j)};
  const inBuf=ctx.createBuffer(1,inp.length,sr);inBuf.copyToChannel(Float32Array.from(inp),0);
  const N={0:ctx.destination},B={};const PO=(n,k)=>n instanceof AudioWorkletNode?n.parameters.get(k):n[k];
  const apply=cmds=>{for(const c of cmds){const op=c[0];
   if(op==='new'){const [,id,t,o]=c;let n;switch(t){case'Gain':n=ctx.createGain();break;case'BiquadFilter':n=ctx.createBiquadFilter();break;case'WaveShaper':n=ctx.createWaveShaper();break;case'IIRFilter':n=ctx.createIIRFilter(o.feedforward,o.feedback);break;
     case'Convolver':n=ctx.createConvolver();break;case'Delay':n=ctx.createDelay(o.maxDelayTime||1);break;case'StereoPanner':n=ctx.createStereoPanner();break;case'ChannelSplitter':n=ctx.createChannelSplitter(o.numberOfOutputs||2);break;case'ChannelMerger':n=ctx.createChannelMerger(o.numberOfInputs||2);break;
     case'Oscillator':n=ctx.createOscillator();break;case'DynamicsCompressor':n=ctx.createDynamicsCompressor();break;case'MediaStreamSource':n=ctx.createBufferSource();n.buffer=inBuf;n.start(0);break;
     case'Worklet':n=new AudioWorkletNode(ctx,o.name,{numberOfInputs:o.numberOfInputs||1,numberOfOutputs:o.numberOfOutputs||1,outputChannelCount:o.outputChannelCount});break}N[id]=n}
   else if(op==='con')N[c[1]].connect(N[c[2]],c[3]||0,c[4]||0);else if(op==='conp')N[c[1]].connect(PO(N[c[2]],c[3]),c[4]||0);
   else if(op==='set'){const n=N[c[1]];if(c[2]==='curve')n.curve=dec(c[3]);else if(c[2]==='buffer')n.buffer=B[c[3]];else n[c[2]]=c[3]}
   else if(op==='pv')PO(N[c[1]],c[2]).value=c[3];
   else if(op==='ps'){const q=PO(N[c[1]],c[2]),m=c[3];if(m==='st')q.setTargetAtTime(c[4],c[5],c[6]);else if(m==='sv')q.setValueAtTime(c[4],c[5]);else if(m==='lr')q.linearRampToValueAtTime(c[4],c[5]);else if(m==='er')q.exponentialRampToValueAtTime(c[4],c[5]);else if(m==='cs')q.cancelScheduledValues(c[4])}
   else if(op==='call')N[c[1]][c[2]](...(c[3]||[]));
   else if(op==='buf'){const ch=c[3].map(dec),bb=ctx.createBuffer(ch.length,ch[0].length,c[2]);ch.forEach((x,i)=>bb.copyToChannel(x,i));B[c[1]]=bb}}};
  for(const st of S.steps){if(st.t<=0)apply(st.cmds);else ctx.suspend(st.t).then(()=>{apply(st.cmds);ctx.resume()})}
  const r=await ctx.startRendering(),L=r.getChannelData(0),R=r.getChannelData(1),o=new Float32Array(len*2);for(let i=0;i<len;i++){o[2*i]=L[i];o[2*i+1]=R[i]}return Array.from(o)}},gate);
const inArr=Array.from(input);
const rows=[];
for(const [name,S] of Object.entries(cases)){if(only&&!name.includes(only))continue;
 const ref=Float32Array.from(await p.evaluate(([S,i])=>runScript(S,i),[S,inArr]));
 fs.writeFileSync('/tmp/hx_case.json',JSON.stringify(S));execFileSync('/tmp/hxrender',['/tmp/hx_case.json','/tmp/hx_out.f32','/tmp/hx_in.f32'],{stdio:['ignore','ignore','pipe']});
 const buf=fs.readFileSync('/tmp/hx_out.f32'),nat=new Float32Array(buf.buffer,buf.byteOffset,buf.length/4);
 // best lag (native may be later because of oversampling filters), SNR per channel
 let best=-1e9,bl=0;const seg0=Math.round(.2*sr),seg1=Math.round(1.9*sr);
 for(let lag=-320;lag<=320;lag++){let num=0,den=0;for(let i=seg0;i<seg1;i+=3){const a=ref[2*i],c=nat[2*(i+lag)]||0;num+=a*c;den+=c*c}const sc=num/Math.sqrt(den+1e-12);if(sc>best){best=sc;bl=lag}}
 const snr=ch=>{let s=0,e=0;for(let i=seg0;i<seg1;i++){const a=ref[2*i+ch],c=nat[2*(i+bl)+ch]||0;s+=a*a;e+=(a-c)*(a-c)}return s<1e-12?(e<1e-12?999:-99):10*Math.log10(s/(e+1e-20))};
 const lvl=(x,ch,off)=>{let s=0;for(let i=seg0;i<seg1;i++){const v=x[2*(i+off)+ch]||0;s+=v*v}return (10*Math.log10(s/(seg1-seg0)+1e-12)).toFixed(1)};
 rows.push(`${name.padEnd(22)} lag ${String(bl).padStart(4)}  SNR L ${snr(0).toFixed(1).padStart(6)} dB  R ${snr(1).toFixed(1).padStart(6)} dB   level web ${lvl(ref,0,0)} / native ${lvl(nat,0,bl)} dB`)}
console.log(rows.join('\n'));await b.close();
