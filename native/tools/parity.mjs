// Same presets, same strum: output level and spectrum measured the same way in the browser build and through the native engine.
import {chromium} from '/opt/npm-tools/node_modules/playwright/index.mjs';import {spawn} from 'child_process';import readline from 'readline';
const b=await chromium.launch({executablePath:'/usr/bin/google-chrome',args:['--no-sandbox','--autoplay-policy=no-user-gesture-required']});
const presets=[['Floating Lead',null],['Polar Chorus Clean','f'],['Dive Bomb','f'],['Hi-Gain Solo','f'],['TEXAS BLUES','a'],['GOTHIC ROCK CHIME','a'],['Octave Fuzz Psych','f'],['Big Clean','f'],['Last Sacrifice','f'],['Tesla Coil','f'],['Aurora Lights','f'],['Celestial Choir','f'],['Harmony Dream','f'],['Granular Cloud','f'],['Phoenix Lead','f'],['Cello Section','f']];
async function run(native){
 const p=await b.newPage({viewport:{width:430,height:932}});const errs=[];p.on('pageerror',e=>errs.push(e.message));let host=null,tick=null,closed=false;const W=x=>{if(!closed&&host&&host.stdin.writable)host.stdin.write(JSON.stringify(x)+'\n')};
 if(native){host=spawn('/tmp/hxhost',['/tmp/hxp.f32']);const rl=readline.createInterface({input:host.stdout});await p.exposeFunction('__hxSend',s=>W({cmd:s}));
  rl.on('line',l=>{if(l.length>2)p.evaluate(l=>{for(const f of (window.__evL||[]))f(l)},l).catch(()=>{})});
  await p.addInitScript(()=>{window.__evL=[];window.__JUCE__={backend:{emitEvent:(id,pl)=>{if(id==='hx')window.__hxSend(pl)},addEventListener:(id,f)=>{if(id==='hxev')window.__evL.push(f)}}}});
  tick=setInterval(()=>W({render:1920}),40)}
 await p.goto('http://localhost:8765/'+(native?'nt/index.html':(process.argv[2]||'HEXTONE_Six_String_Atelier.html')));await p.evaluate(()=>localStorage.clear());await p.reload();await p.waitForTimeout(1500);await p.evaluate(()=>init());await p.waitForTimeout(2500);
 await p.evaluate(()=>{window.TAP=C.createAnalyser();TAP.fftSize=8192;STG.out.connect(TAP);window.BANDS=new Float32Array(4096)});
 const out={};
 for(const [name,kind] of presets){await p.evaluate(([n,k])=>{if(k==='f')applyPreset(FACT[n],'');else if(k==='a')applyPreset(ARTIST[n],n);else applyPreset(ARTIST["FLOATING LEAD"],"FLOATING LEAD")},[name,kind]);await p.waitForTimeout(700);
  const r=await p.evaluate(async()=>{strum([0,2,2,1,0,0]);let q=0,n=0;const t=new Float32Array(8192),fd=new Float32Array(4096),acc=new Float64Array(4096);let frames=0;
   for(let k=0;k<30;k++){await new Promise(r=>setTimeout(r,50));TAP.getFloatTimeDomainData(t);for(const v of t){q+=v*v;n++}TAP.getFloatFrequencyData(fd);for(let i=0;i<4096;i++)acc[i]+=Math.pow(10,fd[i]/10);frames++}
   const sr=C.sampleRate,band=(lo,hi)=>{let s=0,c=0;for(let i=Math.floor(lo/sr*8192);i<=Math.floor(hi/sr*8192);i++){s+=acc[i];c++}return 10*Math.log10(s/c/frames+1e-20)};
   return {rms:10*Math.log10(q/n+1e-12),b:[band(80,160),band(300,600),band(1200,2400),band(4000,8000)]}});
  out[name]=r}
 if(tick)clearInterval(tick);closed=true;await p.close();if(host)host.stdin.end();return {out,errs}}
const W=await run(false),N=await run(true);
console.log('preset                 level web / native     bands (80-160, 300-600, 1.2-2.4k, 4-8k) web→native dB');
for(const [name] of presets){const w=W.out[name],n=N.out[name];console.log(name.padEnd(22),w.rms.toFixed(1).padStart(6),'/',n.rms.toFixed(1).padStart(6),'   ',w.b.map((x,i)=>x.toFixed(1)+'→'+n.b[i].toFixed(1)).join('  '))}
console.log('errors web',W.errs.length,'native',N.errs.length,N.errs.slice(0,3).join(' | '));await b.close();
