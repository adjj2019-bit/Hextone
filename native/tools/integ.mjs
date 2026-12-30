// End-to-end: the real HEXTONE page, with the native bridge, driving the native engine. Compares the sound with the browser version.
import {chromium} from '/opt/npm-tools/node_modules/playwright/index.mjs';import {spawn} from 'child_process';import fs from 'fs';import readline from 'readline';
const host=spawn('/tmp/hxhost',['/tmp/hxhost_out.f32']);const rl=readline.createInterface({input:host.stdout});
const b=await chromium.launch({executablePath:'/usr/bin/google-chrome',args:['--no-sandbox','--autoplay-policy=no-user-gesture-required']});
const p=await b.newPage({viewport:{width:430,height:932}});const errs=[];p.on('pageerror',e=>errs.push('PAGEERR '+e.message+' | '+(e.stack||'').split('\n').slice(1,3).join(' ')));p.on('console',m=>{if(m.type()==='error'&&!/Failed to load resource/.test(m.text()))errs.push('CONSOLE '+m.text().slice(0,200))});
let nCmd=0,nBytes=0;
await p.exposeFunction('__hxSend',s=>{nCmd++;nBytes+=s.length;host.stdin.write(JSON.stringify({cmd:s})+'\n')});
const asks=[];rl.on('line',l=>{const f=asks.shift();if(f)f(l)});await p.route('**/hxev*',async r=>{const l=await new Promise(f=>{asks.push(f);host.stdin.write('{"pull":1}\n')});await r.fulfill({status:200,contentType:'application/octet-stream',body:Buffer.from(l,'base64')}).catch(()=>{})});
await p.addInitScript(()=>{window.__evL=[];window.__JUCE__={backend:{emitEvent:(id,pl)=>{if(id==='hx')window.__hxSend(pl)},addEventListener:(id,f)=>{if(id==='hxev')window.__evL.push(f)}}}});
const tick=setInterval(()=>host.stdin.write(JSON.stringify({render:1920})+'\n'),40);
await p.goto('http://localhost:8765/nt/index.html');await p.evaluate(()=>localStorage.clear());await p.reload();await p.waitForTimeout(2500);
console.log('native?',await p.evaluate(()=>!!window.__HX_NATIVE__),'ctx',await p.evaluate(()=>C&&C.constructor.name),'sr',await p.evaluate(()=>C&&C.sampleRate),'worklets',await p.evaluate(()=>!!(C&&C._hxGate)),'tubes',await p.evaluate(()=>!!(amp&&amp.tp)),'cmds',nCmd,'KB',Math.round(nBytes/1024));
// play the built-in strum through a few rigs
const rec=async(label,setup)=>{await p.evaluate(setup);await p.waitForTimeout(600);const s0=fs.statSync('/tmp/hxhost_out.f32').size;await p.evaluate(()=>strum([0,2,2,1,0,0]));await p.waitForTimeout(1500);const s1=fs.statSync('/tmp/hxhost_out.f32').size;
 const fd=fs.openSync('/tmp/hxhost_out.f32','r'),len=s1-s0,buf=Buffer.alloc(len);fs.readSync(fd,buf,0,len,s0);fs.closeSync(fd);const f=new Float32Array(buf.buffer,buf.byteOffset,len/4);let q=0,pk=0;for(const v of f){q+=v*v;pk=Math.max(pk,Math.abs(v))}
 console.log(label.padEnd(28),'rms',(10*Math.log10(q/(f.length||1)+1e-12)).toFixed(1),'dB  peak',(20*Math.log10(pk+1e-9)).toFixed(1),'dB')};
await rec('Floating Lead (default)',()=>{});
await rec('Polar Chorus clean',()=>applyPreset(FACT["Polar Chorus Clean"],""));
await rec('Brit Lead 800 + delay',()=>applyPreset(FACT["Dive Bomb"],""));
await rec('Colossus + Prism (pass)',()=>applyPreset(FACT["Colossus Clean"],""));
await rec('Dual amp preset',()=>applyPreset(ARTIST["GOTHIC ROCK CHIME"],"GOTHIC ROCK CHIME"));
console.log('meters', await p.evaluate(()=>typeof mo==='number'?mo.toFixed(1):String(mo)));
await p.screenshot({path:'/tmp/integ.png'});
clearInterval(tick);console.log(errs.slice(0,12).join('\n')||'NO PAGE ERRORS');await b.close();host.stdin.end();
