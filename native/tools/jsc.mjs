// Translates the page's audio effects (AudioWorklet classes in GATE_SRC) to C++, so the native apps run the same effects as the web version.
// Usage: node jsc.mjs page.html out.h
import {createRequire} from 'module';import fs from 'fs';
const req=createRequire(import.meta.url);let acorn;for(const p of ['acorn','/opt/npm-tools/node_modules/acorn','/opt/node-tools/node_modules/acorn'])try{acorn=req(p);break}catch(e){}
const [,,inp,outp]=process.argv;let src=fs.readFileSync(inp,'utf8');if(/<html/i.test(src.slice(0,400))){const i=src.indexOf('const GATE_SRC=`')+16;src=src.slice(i,src.indexOf('`',i))}
/* ZRing is XRing plus a running count, so give XRing the count and use one class for both */
{const z=src.indexOf('class ZRing extends XRing{');if(z>=0){const e=src.indexOf('}}',src.indexOf('this.ab++',z))+2;src=src.slice(0,z)+src.slice(e);src=src.replace(/\bZRing\b/g,'XRing');const c=src.indexOf('class XRing{'),k=src.indexOf('constructor(',c),b=src.indexOf('{',k)+1;src=src.slice(0,b)+'this.ab=0;'+src.slice(b);const q=src.indexOf('push(',c),r=src.indexOf('{',q)+1;src=src.slice(0,r)+'this.ab++;'+src.slice(r)}}
/* Aurora keeps each sound's own state in this.q: give every sound its own, so each has one fixed shape */
{const i=src.indexOf('class HxAurora'),j=src.indexOf('registerProcessor("hx-aurora"');if(i>=0){let a=src.slice(i,j),n=0;a=a.replace(/this\.q\|\|\(this\.q=/g,()=>{n++;return'this.q'+n+'||(this.q'+n+'='});a=a.replace(/this\.q=null;/g,()=>Array.from({length:n},(_,k)=>'this.q'+(k+1)+'=null;').join(''));if(/this\.q\b/.test(a))throw new Error('aurora state');src=src.slice(0,i)+a+src.slice(j)}}
const ast=acorn.parse(src,{ecmaVersion:2022,sourceType:'script'});
const SKIP=/^(HxNam|hxAct|hxTanh|hxSig|hxWaveNet|hxLSTM)/;   // captures run on the official NAM core instead
const at=n=>src.slice(n.start,Math.min(n.end,n.start+110)).replace(/\s+/g,' ');const die=(m,n)=>{throw new Error(m+(n?' :: '+at(n):''))};
/* ---------- types ---------- */
const N={k:'n'},B={k:'b'},S={k:'s'},U={k:'u'},ANY={k:'any'},FN={k:'fn'},PORT={k:'port'},EV={k:'ev'},TK={Float32Array:'F32',Float64Array:'F64',Int32Array:'I32',Int8Array:'I8',Uint8Array:'I8',Int16Array:'I32'},CE={F32:'float',F64:'double',I32:'int32_t',I8:'int8_t'},TT={F32:{k:'F32'},F64:{k:'F64'},I32:{k:'I32'},I8:{k:'I8'}};
let changed=false,uid=0;const fd=t=>{while(t&&t.up)t=t.up;return t};
const newArr=()=>({k:'arr',el:null,id:++uid}),newObj=()=>({k:'obj',f:{},lits:0,seen:{},id:++uid}),cls=n=>classes[n].ty;
function join(a,b){a=fd(a);b=fd(b);if(!a)return b;if(!b||a===b)return a;
 if(a.k==='arr'&&b.k==='arr'){b.up=a;changed=true;a.el=join(a.el,b.el);return fd(a)}
 if(a.k==='obj'&&b.k==='obj'){b.up=a;changed=true;a.lits+=b.lits;for(const k in b.seen)a.seen[k]=(a.seen[k]||0)+b.seen[k];for(const k in b.f)a.f[k]=join(a.f[k]||null,b.f[k]);return fd(a)}
 if(a.k===b.k&&a.k!=='cls')return a;if(a.k==='cls'&&b.k==='cls'&&a.name===b.name)return a;
 if((a.k==='n'&&b.k==='b')||(a.k==='b'&&b.k==='n'))return N;
 const ptr=t=>['arr','obj','cls','F32','F64','I32','I8','fn'].includes(t.k);if(a.k==='u'&&ptr(b))return b;if(b.k==='u'&&ptr(a))return a;return ANY}
const same=(a,b)=>fd(a)===fd(b);/* fields the page fills from options or messages, so their type can't be seen in the code */
const KNOWN={'HxShape.c':'F32'};
const into=(o,k,t)=>{if(o.fixed&&o.fixed[k])t=o[k]=o.fixed[k];const r=join(o[k],t);if(!same(r,o[k])){o[k]=r;changed=true}};
/* ---------- scopes ---------- */
const classes={},funcs={},globals=[];class Sym{constructor(n,kind){this.name=n;this.kind=kind;this.ty=null;this.as=[];this.int=false}}
const root=new Map();const newScope=p=>{const m=new Map();m.p=p;return m};const look=(s,n)=>{while(s){if(s.has(n))return s.get(n);s=s.p}return null};
const isFn=n=>n&&(n.type==='ArrowFunctionExpression'||n.type==='FunctionExpression');
function mkFn(node,scope,extra){const f={node,params:[],ret:null,scope:newScope(scope),...extra};node.fn=f;node.params.forEach(p=>{let d=null;if(p.type==='AssignmentPattern'){d=p.right;p=p.left}if(p.type!=='Identifier')die('param',p);const s=new Sym(p.name,'param');s.def=d;f.params.push(s);f.scope.set(p.name,s);p.sym=s;if(d)res(d,f.scope,f)});if(node.body.type==='BlockStatement')resB(node.body.body,f.scope,f);else res(node.body,f.scope,f);return f}
function decl(list,sc){list.forEach(n=>{if(n.type==='VariableDeclaration')n.declarations.forEach(d=>{const s=new Sym(d.id.name,n.kind);d.id.sym=s;s.init=d.init;sc.set(d.id.name,s)})})}
function resB(list,sc,f){decl(list,sc);list.forEach(n=>res(n,sc,f))}
function res(n,sc,f){if(!n)return;if(Array.isArray(n)){n.forEach(x=>res(x,sc,f));return}if(typeof n!=='object'||!n.type)return;
 switch(n.type){case'Identifier':{n.sym=look(sc,n.name);return}
 case'MemberExpression':res(n.object,sc,f);if(n.computed)res(n.property,sc,f);return;
 case'Property':res(n.value,sc,f);return;
 case'BlockStatement':{resB(n.body,newScope(sc),f);return}
 case'ForStatement':{const s=newScope(sc);if(n.init&&n.init.type==='VariableDeclaration')decl([n.init],s);res(n.init,s,f);res(n.test,s,f);res(n.update,s,f);res(n.body,s,f);return}
 case'ForOfStatement':{const s=newScope(sc);decl([n.left],s);res(n.right,sc,f);res(n.body,s,f);return}
 case'ForInStatement':{/* only over a literal table: unrolled */const t=look(sc,n.right.name),o=t&&t.init;if(!o||o.type!=='ObjectExpression')die('for in',n);const v=n.left.declarations[0].id.name;n.items=o.properties.map(p=>{const b=JSON.parse(JSON.stringify(n.body,(k,x)=>['sym','fn','ty'].includes(k)?undefined:x));const sw=x=>{if(!x||typeof x!=='object')return;if(Array.isArray(x)){x.forEach(sw);return}if(x.type==='MemberExpression'&&x.computed&&x.property.type==='Identifier'&&x.property.name===v){x.computed=false;x.property={type:'Identifier',name:p.key.name||p.key.value}}for(const k in x)if(x[k]&&typeof x[k]==='object')sw(x[k])};sw(b);res(b,newScope(sc),f);return b});return}
 case'SwitchStatement':res(n.discriminant,sc,f);{const s=newScope(sc);n.cases.forEach(c=>{res(c.test,sc,f);resB(c.consequent,s,f)})}return;
 case'VariableDeclaration':n.declarations.forEach(d=>{if(isFn(d.init)){d.id.sym.fn=mkFn(d.init,sc,{name:d.id.name,cls:f&&f.cls,local:true})}else res(d.init,sc,f)});return;
 case'ArrowFunctionExpression':case'FunctionExpression':mkFn(n,sc,{cls:f&&f.cls,anon:true});return;
 case'AssignmentExpression':res(n.left,sc,f);res(n.right,sc,f);if(n.left.type==='Identifier'&&n.left.sym)n.left.sym.as.push(n);return;
 case'UpdateExpression':res(n.argument,sc,f);if(n.argument.type==='Identifier'&&n.argument.sym)n.argument.sym.as.push(n);return;
 default:for(const k in n)if(k!=='type'&&n[k]&&typeof n[k]==='object')res(n[k],sc,f)}}
const top=ast.body.filter(n=>!((n.type==='ClassDeclaration'||n.type==='FunctionDeclaration')&&SKIP.test(n.id.name)));const procs=[];
top.forEach(n=>{if(n.type==='ClassDeclaration'){classes[n.id.name]={name:n.id.name,node:n,f:{},m:{},ty:{k:'cls',name:n.id.name},par:[],proc:!!n.superClass}}else if(n.type==='FunctionDeclaration')funcs[n.id.name]=n;else if(n.type==='VariableDeclaration')n.declarations.forEach(d=>{const s=new Sym(d.id.name,'global');s.init=d.init;d.id.sym=s;root.set(d.id.name,s);globals.push(d)});
 else if(n.type==='ExpressionStatement'&&n.expression.type==='CallExpression'&&n.expression.callee.name==='registerProcessor'){const[a,b]=n.expression.arguments;if(!SKIP.test(b.name))procs.push([a.value,b.name])}});
for(const k in funcs)funcs[k]=mkFn(funcs[k],root,{name:k});globals.forEach(d=>{if(isFn(d.init)){d.id.sym.fn=mkFn(d.init,root,{name:d.id.name,global:true})}else res(d.init,root,null)});
for(const c in classes){const C=classes[c];C.node.body.body.forEach(m=>{if(m.static)return;if(m.type==='PropertyDefinition')die('field',m);C.m[m.key.name]=mkFn(m.value,root,{name:m.key.name,cls:C})})}
for(const k in KNOWN){const[c,f]=k.split('.');if(classes[c])Object.defineProperty(classes[c].f,'fixed',{value:{...(classes[c].f.fixed||{}),[f]:TT[KNOWN[k]]},configurable:true})}
procs.forEach(([,c])=>{const f=classes[c].m.process,[i,o,p]=f.params;const mk=()=>{const a=newArr(),b=newArr();b.el=TT.F32;a.el=b;return a};if(i)i.ty=mk();if(o)o.ty=mk();if(p)p.ty={k:'par',cls:classes[c]};classes[c].m.constructor.params.forEach(q=>q.ty=ANY)});
/* ---------- inference ---------- */
const MATH1=new Set('sin cos tan tanh sinh cosh exp log log2 log10 log1p expm1 sqrt cbrt floor ceil trunc abs atan asin acos round sign fround'.split(' '));
let F=null;const callFn=(f,args)=>{f.params.forEach((p,i)=>{into(p,'ty',i<args.length?args[i]:p.def?ty(p.def):U)});return f.ret};
function fieldSet(o,k,t){o=fd(o);if(!o)return;if(o.k==='cls')into(classes[o.name].f,k,t);else if(o.k==='obj'){if(!(k in o.f)&&o.lits)t=join(t,U);into(o.f,k,t)}else if(o.k==='any'){for(const c in classes)if(k in classes[c].f)into(classes[c].f,k,t)}}
function ty(n){const t=ty0(n);n.ty=t;return t}
function fnBody(f){const old=F;F=f;f.params.forEach(p=>{if(p.def)into(p,'ty',ty(p.def))});if(f.node.body.type==='BlockStatement')st(f.node.body);else into(f,'ret',ty(f.node.body));F=old}
function cb(fnode,args){const f=fnode.fn;if(!f)die('callback',fnode);f.params.forEach((p,i)=>into(p,'ty',args[i]||null));fnBody(f);return f.ret}
function ty0(n){if(!n)return null;switch(n.type){
 case'Literal':return typeof n.value==='number'?N:typeof n.value==='boolean'?B:typeof n.value==='string'?S:n.value===null?U:die('literal',n);
 case'TemplateLiteral':n.expressions.forEach(ty);return S;
 case'ThisExpression':return F.cls.ty;
 case'Identifier':if(n.sym){if(n.sym.fn)return FN;return n.sym.ty}if(['sampleRate','currentTime','currentFrame','NaN','Infinity'].includes(n.name))return N;if(n.name==='undefined')return U;return die('unknown name '+n.name,n);
 case'ArrayExpression':{const a=n.site||(n.site=newArr());n.elements.forEach(e=>into(fd(a),'el',ty(e)));return fd(a)}
 case'ObjectExpression':{const o=n.site||(n.site=newObj());const r=fd(o);if(!n.cnt){n.cnt=1;r.lits++;n.properties.forEach(p=>{const k=p.key.name||p.key.value;r.seen[k]=(r.seen[k]||0)+1})}n.properties.forEach(p=>{const k=p.key.name||p.key.value;into(fd(o).f,k,ty(p.value))});return fd(o)}
 case'UnaryExpression':ty(n.argument);return n.operator==='!'?B:n.operator==='typeof'?S:n.operator==='void'?U:N;
 case'UpdateExpression':ty(n.argument);asg(n.argument,N);return N;
 case'BinaryExpression':{const a=fd(ty(n.left)),b=fd(ty(n.right));if(['<','>','<=','>=','==','!=','===','!==','in'].includes(n.operator))return B;if(n.operator==='+'){if(!a||!b)return a&&(a.k==='s')?S:null;const q=t=>t.k==='n'||t.k==='b'||t.k==='u';if(q(a)&&q(b))return N;if(a.k==='s'||b.k==='s')return S;return ANY}return N}
 case'LogicalExpression':{let a=fd(ty(n.left));const b=ty(n.right);if(a&&n.operator==='&&'&&['arr','obj','cls','F32','F64','I32','I8','fn'].includes(a.k))a=b?U:null;return join(a&&a.k==='u'&&n.operator==='||'?null:a,b)}
 case'ConditionalExpression':ty(n.test);return join(ty(n.consequent),ty(n.alternate));
 case'SequenceExpression':{let t;n.expressions.forEach(e=>t=ty(e));return t}
 case'AssignmentExpression':{const r=ty(n.right);if(n.operator==='='){if(isFn(n.right)){ty(n.left);if(n.left.type==='MemberExpression'&&n.left.property.name==='onmessage'){n.right.fn.params.forEach(p=>into(p,'ty',EV));fnBody(n.right.fn);return FN}die('stored function',n)}asg(n.left,r);ty(n.left);return r}
   const l=fd(ty(n.left));let t=N;if(n.operator==='+='){const x=fd(r);t=!l||!x?null:(l.k==='s'||x.k==='s')?S:(l.k==='any'||x.k==='any')?ANY:N}if(t)asg(n.left,t);return t}
 case'NewExpression':{const c=n.callee.name,a=n.arguments.map(ty);if(TK[c])return TT[TK[c]];if(classes[c]){callFn(classes[c].m.constructor,a);return cls(c)}if(c==='Array')return fd(n.site||(n.site=newArr()));return die('new '+c,n)}
 case'ArrowFunctionExpression':case'FunctionExpression':return FN;
 case'MemberExpression':{const o=n.object;if(o.type==='Identifier'&&!o.sym&&(o.name==='Math'))return N;const t=fd(ty(o));if(n.computed){ty(n.property);if(!t)return null;if(t.k==='arr')return t.el;if(TT[t.k])return N;if(t.k==='any')return ANY;if(t.k==='s')return S;return die('index of '+t.k,n)}
   const k=n.property.name;if(!t)return null;if(k==='length')return N;if(t.k==='cls'){if(k==='port'&&classes[t.name].proc)return PORT;return k in classes[t.name].f?classes[t.name].f[k]:(classes[t.name].m[k]?FN:null)}if(t.k==='obj')return k in t.f?t.f[k]:null;if(t.k==='par'){if(!t.cls.par.includes(k))t.cls.par.push(k);return TT.F32}if(t.k==='ev')return ANY;if(t.k==='any')return ANY;if(t.k==='port')return FN;if(t.k==='u')return null;return die('.'+k+' of '+t.k,n)}
 case'CallExpression':return call(n);case'Super':return U;
 default:die('expr '+n.type,n)}}
function asg(l,t){if(l.type==='Identifier'){into(l.sym,'ty',t);return}if(l.type==='MemberExpression'){const o=fd(ty(l.object));if(l.computed){ty(l.property);if(o&&o.k==='arr')into(o,'el',t);return}fieldSet(o,l.property.name,t);return}die('assign',l)}
function call(n){const c=n.callee,A=n.arguments;if(c.type==='Super')return U;
 if(c.type==='Identifier'){const f=c.sym?c.sym.fn:funcs[c.name];if(!f)die('call '+c.name,n);return callFn(f,A.map(ty))}
 if(c.type!=='MemberExpression'||c.computed)die('call',n);const o=c.object,m=c.property.name;
 if(o.type==='Identifier'&&!o.sym){if(o.name==='Math'){A.forEach(ty);return N}if(o.name==='Date'||o.name==='performance')return N;if(TK[o.name]){A.forEach(a=>isFn(a)?0:ty(a));if(m!=='from')die('static',n);if(isFn(A[1]))cb(A[1],[U,N]);return TT[TK[o.name]]}if(o.name==='Array'&&m==='from'){const r=n.site||(n.site=newArr());ty(A[0]);const e=A[1]?cb(A[1],[U,N]):null;into(fd(r),'el',e);return fd(r)}if(o.name==='Number'||o.name==='Array'){A.forEach(ty);return B}die('static '+o.name,n)}
 const t=fd(ty(o));if(!t)return A.forEach(a=>isFn(a)?0:ty(a)),null;
 if(t.k==='cls'){const f=classes[t.name].m[m];if(!f)die('no method '+t.name+'.'+m,n);return callFn(f,A.map(ty))}
 if(t.k==='port'){ty(A[0]);return U}if(t.k==='n'&&m==='toFixed'){A.forEach(ty);return S}
 if(t.k==='arr'){const r=()=>fd(n.site||(n.site=newArr()));switch(m){case'push':case'unshift':A.forEach(a=>into(fd(t),'el',ty(a)));return N;case'pop':case'shift':return t.el;case'slice':A.forEach(ty);return t;case'splice':A.forEach(ty);return t;case'concat':return join(t,ty(A[0]));case'fill':into(t,'el',ty(A[0]));return t;case'indexOf':A.forEach(ty);return N;case'includes':A.forEach(ty);return B;
   case'map':{const q=r();into(q,'el',cb(A[0],[t.el,N]));return fd(q)}case'filter':cb(A[0],[t.el,N]);return t;case'some':case'every':cb(A[0],[t.el,N]);return B;case'forEach':cb(A[0],[t.el,N]);return U;case'sort':cb(A[0],[t.el,t.el]);return t;case'join':return S}die('array.'+m,n)}
 if(TT[t.k]){if(m==='sort'){cb(A[0],[N,N]);return t}A.forEach(a=>isFn(a)?0:ty(a));if(['set'].includes(m))return U;if(['fill','slice','subarray'].includes(m))return t;die('typed.'+m,n)}
 if(t.k==='any'){A.forEach(ty);return ANY}die('call .'+m+' on '+t.k,n)}
function st(n){if(!n)return;switch(n.type){
 case'BlockStatement':n.body.forEach(st);return;case'ExpressionStatement':ty(n.expression);return;case'EmptyStatement':case'BreakStatement':case'ContinueStatement':return;
 case'VariableDeclaration':n.declarations.forEach(d=>{if(d.id.sym.fn){fnBody(d.id.sym.fn);return}if(d.init)into(d.id.sym,'ty',ty(d.init))});return;
 case'IfStatement':ty(n.test);st(n.consequent);st(n.alternate);return;case'ReturnStatement':into(F,'ret',n.argument?ty(n.argument):U);return;
 case'ForStatement':if(n.init)n.init.type==='VariableDeclaration'?st(n.init):ty(n.init);if(n.test)ty(n.test);if(n.update)ty(n.update);st(n.body);return;
 case'ForOfStatement':{const t=fd(ty(n.right));into(n.left.declarations[0].id.sym,'ty',!t?null:t.k==='arr'?t.el:TT[t.k]?N:ANY);st(n.body);return}
 case'ForInStatement':n.items.forEach(st);return;case'WhileStatement':case'DoWhileStatement':ty(n.test);st(n.body);return;
 case'SwitchStatement':ty(n.discriminant);n.cases.forEach(c=>{if(c.test)ty(c.test);c.consequent.forEach(st)});return;case'ThrowStatement':return;default:die('stmt '+n.type,n)}}
const pass=()=>{changed=false;globals.forEach(d=>{F=null;if(d.id.sym.fn)fnBody(d.id.sym.fn);else into(d.id.sym,'ty',ty(d.init))});for(const k in funcs)fnBody(funcs[k]);for(const c in classes)for(const m in classes[c].m)fnBody(classes[c].m[m])};
let it=0;do{pass()}while((changed||it<3)&&++it<60);
/* a field that some literals leave out can be undefined */
const objs=new Map();const seenObj=t=>{t=fd(t);if(t&&t.k==='obj'&&!objs.has(t.id)){objs.set(t.id,t);for(const k in t.f)if((t.seen[k]||0)<t.lits){t.f[k]=join(t.f[k],U);changed=true}for(const k in t.f)seenObj(t.f[k])}if(t&&t.k==='arr'&&!t.vis){t.vis=1;seenObj(t.el)}};
const walk=(n,f)=>{if(!n||typeof n!=='object')return;if(Array.isArray(n)){n.forEach(x=>walk(x,f));return}if(!n.type)return;f(n);for(const k in n)if(!['ty','sym','fn','site','up'].includes(k)&&n[k]&&typeof n[k]==='object')walk(n[k],f)};
walk(top,n=>{if(n.type==='ObjectExpression')seenObj(n.site)});it=0;do{pass()}while(changed&&++it<60);
/* ---------- which locals can be plain integers ---------- */
const syms=new Set();walk(top,n=>{if(n.type==='Identifier'&&n.sym)syms.add(n.sym)});[...syms].forEach(s=>s.int=(s.kind==='let'||s.kind==='const')&&fd(s.ty)===N&&!!s.init);
const intE=n=>{switch(n.type){case'Literal':return Number.isInteger(n.value)&&Math.abs(n.value)<2**30;case'Identifier':return!!(n.sym&&n.sym.int);case'UnaryExpression':return n.operator==='~'||(n.operator==='-'&&intE(n.argument));case'BinaryExpression':if(['&','|','^','<<','>>'].includes(n.operator))return true;if(['+','-'].includes(n.operator))return intE(n.left)&&intE(n.right);if(n.operator==='%')return intE(n.left)&&n.right.type==='Literal'&&intE(n.right)&&n.right.value>0;return false;case'ConditionalExpression':return intE(n.consequent)&&intE(n.alternate);case'MemberExpression':return!n.computed&&n.property.name==='length';default:return false}};
for(let ch=true;ch;){ch=false;for(const s of syms){if(!s.int)continue;const ok=intE(s.init)&&s.as.every(a=>a.type==='UpdateExpression'||(a.operator==='='?intE(a.right):['+=','-='].includes(a.operator)?intE(a.right):['&=','|=','^=','<<=','>>='].includes(a.operator)));if(!ok){s.int=false;ch=true}}}
/* ---------- code ---------- */
const kd=t=>{t=fd(t);return!t?'V':t.k==='n'?'d':t.k==='b'?'b':'V'},CT={d:'double',b:'bool',V:'V',i:'int'};const id=n=>n+'J';
const storage=s=>s.int?'i':kd(s.ty);const objN=t=>'Ob'+fd(t).id;
const asD=x=>x.r==='d'?x.c:x.r==='i'?(/^-?\d+$/.test(x.c)?x.c+'.0':'(double)('+x.c+')'):'num('+x.c+')';const asB=x=>x.r==='b'?x.c:'tru('+x.c+')';const asV=x=>x.r==='V'?x.c:'V('+(x.r==='i'?'(double)('+x.c+')':x.c)+')';const asI=x=>x.r==='i'?x.c:'i32('+x.c+')';
const as=(x,r)=>r==='d'?asD(x):r==='b'?asB(x):r==='i'?asI(x):asV(x);
const impure=n=>{let r=false;walk([n],x=>{if(r)return;if(x.type==='AssignmentExpression'||x.type==='UpdateExpression')r=true;if(x.type==='NewExpression'&&classes[x.callee.name])r=true;if(x.type==='CallExpression'){const c=x.callee;if(c.type==='Identifier')r=true;else if(!(c.object.type==='Identifier'&&!c.object.sym))r=true}});return r};
const trivial=n=>n.type==='Literal'||(n.type==='Identifier'&&n.sym&&!n.sym.as.length);
const E=n=>{const t=fd(n.ty);switch(n.type){
 case'Literal':if(typeof n.value==='number')return Number.isInteger(n.value)&&Math.abs(n.value)<2**31?{c:String(n.value),r:'i'}:{c:(s=>/[.e]/i.test(s)?s:s+'.0')(String(n.value)),r:'d'};if(typeof n.value==='boolean')return{c:String(n.value),r:'b'};if(n.value===null)return{c:'V::null()',r:'V'};return{c:'V('+JSON.stringify(n.value)+')',r:'V'};
 case'TemplateLiteral':{let c='std::string('+JSON.stringify(n.quasis[0].value.cooked)+')';n.expressions.forEach((e,i)=>c+='+str('+asV(E(e))+')+'+JSON.stringify(n.quasis[i+1].value.cooked));return{c:'V('+c+')',r:'V'}}
 case'ThisExpression':return{c:'V(K::Obj,self)',r:'V'};
 case'Identifier':if(n.sym)return{c:n.sym.kind==='global'?'g_'+n.name:id(n.name),r:storage(n.sym)};if(n.name==='sampleRate')return{c:'G().sr',r:'d'};if(n.name==='currentTime')return{c:'G().ct',r:'d'};if(n.name==='currentFrame')return{c:'(G().ct*G().sr)',r:'d'};if(n.name==='undefined')return{c:'V()',r:'V'};if(n.name==='Infinity')return{c:'std::numeric_limits<double>::infinity()',r:'d'};return{c:'NaN',r:'d'};
 case'ArrayExpression':return{c:n.elements.length?(n.elements.some(impure)?'arrOf({'+n.elements.map(e=>asV(E(e))).join(',')+'})':'arrOf({'+n.elements.map(e=>asV(E(e))).join(',')+'})'):'mkArr()',r:'V'};
 case'ObjectExpression':{const o=objN(n.site);return{c:'[&]{auto*q_=new '+o+'();V v_(K::Obj,q_);'+n.properties.map(p=>{const k=p.key.name||p.key.value;return'q_->'+id(k)+'='+as(E(p.value),kd(fd(n.site).f[k]))+';'}).join('')+'return v_;}()',r:'V'}}
 case'UnaryExpression':{if(n.operator==='!')return{c:'(!'+asB(BE(n.argument))+')',r:'b'};if(n.operator==='typeof')die('typeof',n);const a=E(n.argument);if(n.operator==='-')return a.r==='i'&&!/^0$/.test(a.c)&&intE(n.argument)?{c:'(-'+a.c+')',r:'i'}:{c:'(-'+asD(a)+')',r:'d'};if(n.operator==='+')return{c:'('+asD(a)+')',r:'d'};if(n.operator==='~')return{c:'(~'+asI(a)+')',r:'i'};die('unary',n)}
 case'BinaryExpression':return bin(n);
 case'LogicalExpression':{const r=kd(t),l=E(n.left),q=E(n.right);if(r==='b')return{c:'('+asB(l)+n.operator+asB(q)+')',r:'b'};return{c:'[&]()->'+CT[r]+'{'+(l.r==='V'?'V':'auto')+' l_='+l.c+';return '+(n.operator==='||'?'tru(l_)?'+as({c:'l_',r:l.r==='i'?'i':l.r},r)+':'+as(q,r):'tru(l_)?'+as(q,r)+':'+as({c:'l_',r:l.r},r))+';}()',r}}
 case'ConditionalExpression':{const a=E(n.consequent),b=E(n.alternate);const r=a.r==='i'&&b.r==='i'?'i':kd(t);return{c:'('+asB(BE(n.test))+'?'+as(a,r)+':'+as(b,r)+')',r}}
 case'SequenceExpression':{const l=n.expressions.map(E);return{c:'('+l.map((x,i)=>i<l.length-1?'(void)('+x.c+')':x.c).join(',')+')',r:l[l.length-1].r}}
 case'UpdateExpression':{const op=n.operator[0];const L=lv(n.argument);if(L.direct&&(L.r==='d'||L.r==='i'))return{c:'('+(n.prefix?n.operator+L.c:L.c+n.operator)+')',r:L.r};return{c:'[&]{'+L.pre+'double o_=num('+L.get+');'+L.set('(o_'+op+'1.0)','d')+';return o_'+(n.prefix?op+'1.0':'')+';}()',r:'d'}}
 case'AssignmentExpression':return assign(n);
 case'NewExpression':{const c=n.callee.name;if(TK[c]){const a=n.arguments.length?E(n.arguments[0]):{c:'0.0',r:'d'};return{c:'mkT<'+CE[TK[c]]+'>('+(a.r==='i'?asD(a):a.c)+')',r:'V'}}if(c==='Array')return{c:'arrN('+(n.arguments[0]?asD(E(n.arguments[0])):'0')+')',r:'V'};return{c:cl('new_'+c,classes[c].m.constructor,n.arguments,null),r:'V'}}
 case'MemberExpression':return mem(n);case'CallExpression':return callE(n);default:die('gen '+n.type,n)}};
const BE=n=>{if(n.type==='LogicalExpression')return{c:'('+asB(BE(n.left))+n.operator+asB(BE(n.right))+')',r:'b'};return E(n)};
const obj=n=>{if(n.type==='ThisExpression')return'self';const t=fd(n.ty),c=E(n).c;return'O<'+(t.k==='cls'?t.name:objN(t))+'>('+c+')'};
function mem(n){const o=n.object;if(o.type==='Identifier'&&!o.sym&&o.name==='Math')return{c:{PI:'3.141592653589793',SQRT2:'1.4142135623730951',E:'2.718281828459045',LN2:'0.6931471805599453'}[n.property.name]||die('Math',n),r:'d'};const t=fd(o.ty);if(!t)die('untyped',n);
 if(n.computed){const i=asI(E(n.property)),a=E(o).c;if(t.k==='arr')return{c:'at('+a+','+i+')',r:'V'};if(TT[t.k])return{c:'tat<'+CE[t.k]+'>('+a+','+i+')',r:'d'};if(t.k==='any')return{c:'atAny('+a+','+i+')',r:'V'};die('idx',n)}
 const k=n.property.name;if(k==='length')return{c:t.k==='arr'?'(int)A('+E(o).c+')->a.size()':TT[t.k]?'T<'+CE[t.k]+'>('+E(o).c+')->n':'len('+E(o).c+')',r:'i'};
 if(t.k==='cls'){const f=classes[t.name].f;if(!(k in f))return{c:'V()',r:'V'};return{c:obj(o)+'->'+id(k),r:kd(f[k])}}if(t.k==='obj'){if(!(k in t.f))return{c:'V()',r:'V'};return{c:obj(o)+'->'+id(k),r:kd(t.f[k])}}
 if(t.k==='par')return{c:'at('+E(o).c+','+t.cls.par.indexOf(k)+')',r:'V'};if(t.k==='ev')return{c:E(o).c,r:'V'};return{c:'dget('+asV(E(o))+','+JSON.stringify(k)+')',r:'V'}}
/* somewhere to write: a name, a field, or an element */
function lv(n){if(n.type==='Identifier'){const r=storage(n.sym),c=n.sym.kind==='global'?'g_'+n.name:id(n.name);return{direct:true,c,r,pre:'',get:c,set:(v,vr)=>c+'='+as({c:v,r:vr},r)}}
 const t=fd(n.object.ty);if(!n.computed){if(t.k!=='cls'&&t.k!=='obj')die('write to '+t.k,n);const f=t.k==='cls'?classes[t.name].f:t.f,r=kd(f[n.property.name]),c=obj(n.object)+'->'+id(n.property.name);return{direct:true,c,r,pre:'',get:c,set:(v,vr)=>c+'='+as({c:v,r:vr},r)}}
 const a=E(n.object).c,i=asI(E(n.property)),pre='const V&a_='+a+';const int i_='+i+';';if(t.k==='arr')return{pre,r:'V',get:'at(a_,i_)',set:(v,vr)=>'slot(a_,i_)='+asV({c:v,r:vr}),one:(v)=>'(slot('+a+','+i+')='+asV(v)+')'};if(TT[t.k])return{pre,r:'d',get:'tat<'+CE[t.k]+'>(a_,i_)',set:(v,vr)=>'tset<'+CE[t.k]+'>(a_,i_,'+asD({c:v,r:vr})+')',one:v=>'tset<'+CE[t.k]+'>('+a+','+i+','+asD(v)+')'};die('write',n)}
function arith(op,l,r){switch(op){case'+':return{c:'('+asD(l)+'+'+asD(r)+')',r:'d'};case'-':return{c:'('+asD(l)+'-'+asD(r)+')',r:'d'};case'*':return{c:'('+asD(l)+'*'+asD(r)+')',r:'d'};case'/':return{c:'('+asD(l)+'/'+asD(r)+')',r:'d'};case'%':return{c:'fmodj('+asD(l)+','+asD(r)+')',r:'d'};case'**':return{c:'powj('+asD(l)+','+asD(r)+')',r:'d'};
 case'&':case'|':case'^':return{c:'('+asI(l)+op+asI(r)+')',r:'i'};case'<<':return{c:'(int32_t)((uint32_t)'+asI(l)+'<<('+asI(r)+'&31))',r:'i'};case'>>':return{c:'('+asI(l)+'>>('+asI(r)+'&31))',r:'i'};case'>>>':return{c:'(double)((uint32_t)'+asI(l)+'>>('+asI(r)+'&31))',r:'d'}}die('op '+op)}
function assign(n){if(isFn(n.right)){const f=n.right.fn,e=f.params[0];return{c:'(self->onmsg=[=]('+(e?'const V&'+id(e.name):'const V&')+')mutable->V'+body(f,'V')+',V())',r:'V'}}
 const R=E(n.right),L=lv(n.left),imp=impure(n.right);if(n.operator==='='){if(L.direct)return{c:'('+L.set(R.c,R.r)+')',r:L.r};if(imp||impure(n.left.property))return{c:'[&]{'+L.pre+'auto r_='+(R.r==='V'?'V('+R.c+')':R.c)+';'+L.set('r_',R.r)+';return r_;}()',r:R.r};return{c:L.one(R),r:L.r==='d'?'d':'V'}}
 const op=n.operator.slice(0,-1);if(L.direct&&(L.r==='d'||(L.r==='i'&&R.r==='i'))&&['+','-','*','/'].includes(op)&&!imp)return{c:'('+L.c+op+'='+(L.r==='i'?R.c:asD(R))+')',r:L.r};
 const o={c:'o_',r:L.r==='V'?'V':L.r},str=L.r==='V'&&op==='+'&&fd(n.ty)!==N;const v=str?{c:'add(o_,'+asV(R)+')',r:'V'}:arith(op,o,R);return{c:'[&]{'+L.pre+'auto o_='+(L.r==='V'?'V('+L.get+')':L.get)+';auto n_='+v.c+';'+L.set('n_',v.r)+';return n_;}()',r:v.r}}
function bin(n){const op=n.operator;let l=E(n.left),r=E(n.right),wrap=null;if((impure(n.left)||impure(n.right))&&!trivial(n.left)&&!trivial(n.right)){wrap='auto l_='+(l.r==='V'?'V('+l.c+')':l.c)+';auto s_='+(r.r==='V'?'V('+r.c+')':r.c)+';';l={c:'l_',r:l.r};r={c:'s_',r:r.r}}let x;
 const isN=y=>{const t=fd(y.ty);return t&&(t.k==='n'||t.k==='b')};
 if(['<','>','<=','>='].includes(op))x={c:'('+(l.r==='i'&&r.r==='i'?l.c+op+r.c:asD(l)+op+asD(r))+')',r:'b'};
 else if(['==','!=','===','!=='].includes(op)){const neg=op[0]==='!',nul=y=>(y.type==='Literal'&&y.value===null)||(y.type==='Identifier'&&!y.sym&&y.name==='undefined');
  if(nul(n.right))x={c:(neg?'(!':'(')+'nil('+asV(l)+'))',r:'b'};else if(isN(n.left)&&isN(n.right))x={c:'('+(l.r==='i'&&r.r==='i'?l.c+(neg?'!=':'==')+r.c:asD(l)+(neg?'!=':'==')+asD(r))+')',r:'b'};else x={c:(neg?'(!':'(')+'seq('+asV(l)+','+asV(r)+'))',r:'b'}}
 else if(op==='+'&&fd(n.ty)!==N)x={c:'add('+asV(l)+','+asV(r)+')',r:'V'};
 else if(intE(n)&&['+','-','%'].includes(op)&&l.r==='i'&&r.r==='i')x={c:'('+l.c+op+r.c+')',r:'i'};
 else x=arith(op,l,r);return wrap?{c:'[&]{'+wrap+'return '+x.c+';}()',r:x.r}:x}
const pk=p=>kd(p.ty);function cl(fn,f,args,self){const list=f.params.map((p,i)=>i<args.length?as(E(args[i]),pk(p)):p.def?as(E(p.def),pk(p)):pk(p)==='d'?'NaN':pk(p)==='b'?'false':'V()');const imp=args.filter(impure).length&&args.length>1;const pre=self?[self]:[];
 if(imp)return'[&]{'+list.map((c,i)=>CT[pk(f.params[i])]+' a'+i+'_='+c+';').join('')+'return '+fn+'('+pre.concat(list.map((c,i)=>pk(f.params[i])==='V'?'std::move(a'+i+'_)':'a'+i+'_')).join(',')+');}()';return fn+'('+pre.concat(list).join(',')+')'}
const rk=f=>{const t=fd(f.ret);return!t||t.k==='u'?'void':kd(t)};
function lam(fnode,n){const f=fnode.fn,r=rk(f);const ps=[];for(let i=0;i<n;i++)ps.push('const auto&p'+i+'_');const init=f.params.map((p,i)=>i<n?CT[pk(p)]+' '+id(p.name)+'='+as({c:'V(p'+i+'_)',r:'V'},pk(p))+';':'').join('');return'[&]('+ps.join(',')+')'+(r==='void'?'':'->'+CT[r])+'{'+init+body(f,r)+'}'}
function callE(n){const c=n.callee,A=n.arguments,t0=fd(n.ty);if(c.type==='Super')return{c:'(void)0',r:'V'};
 if(c.type==='Identifier'){const f=c.sym?c.sym.fn:funcs[c.name],r=rk(f);return{c:cl(c.sym&&c.sym.kind!=='global'?id(c.name):'f_'+c.name,f,A,null),r:r==='void'?'V':r}}
 const o=c.object,m=c.property.name;if(o.type==='Identifier'&&!o.sym){if(o.name==='Math'){const a=A.map(x=>asD(E(x)));if(MATH1.has(m)){const nm={round:'roundj',abs:'std::fabs',sign:'sgnj',fround:'(double)(float)'}[m]||'std::'+m;return{c:nm+'('+a[0]+')',r:'d'}}const q={min:'minj',max:'maxj',pow:'powj',atan2:'std::atan2',hypot:'std::hypot'}[m];if(!q)die('Math.'+m,n);if(a.length===1)return{c:a[0],r:'d'};if(A.some(impure)&&A.length>1)return{c:'[&]{'+a.map((x,i)=>'double a'+i+'_='+x+';').join('')+'return '+q+'('+a.map((x,i)=>'a'+i+'_').join(',')+');}()',r:'d'};return{c:q+'('+a.join(',')+')',r:'d'}}
  if(o.name==='Date'||o.name==='performance')return{c:'nowms()',r:'d'};if(TK[o.name])return{c:'mkT<'+CE[TK[o.name]]+'>('+asV(E(A[0]))+')',r:'V'};if(o.name==='Array'&&m==='from'){const ln=A[0].properties[0].value;return{c:'mapA(arrN('+asD(E(ln))+'),'+lam(A[1],2)+')',r:'V'}}die('static',n)}
 const t=fd(o.ty);if(!t)die('call on nothing',n);
 if(t.k==='cls'){const f=classes[t.name].m[m],r=rk(f);const self=o.type==='ThisExpression'?'self':'O<'+t.name+'>('+E(o).c+')';return{c:cl(t.name+'_'+m,f,A,self),r:r==='void'?'V':r}}
 if(t.k==='port')return{c:'(self->post?self->post('+asV(E(A[0]))+'):(void)0)',r:'V'};if(m==='toFixed')return{c:'V(fixed('+asD(E(o))+','+asI(E(A[0]))+'))',r:'V'};
 const a=E(o).c,ii=A.map(x=>isFn(x)?null:E(x));if(t.k==='arr')switch(m){case'push':return{c:'A('+a+')->a.push_back('+asV(ii[0])+')',r:'V',stm:1};case'pop':case'shift':return{c:m+'('+a+')',r:'V'};case'slice':case'splice':return{c:(m==='slice'?'aslice':'splice')+'('+[a,...ii.slice(0,2).map(asI)].join(',')+')',r:'V'};case'concat':return{c:'aconcat('+a+','+ii[0].c+')',r:'V'};case'fill':return{c:'afill('+a+','+asV(ii[0])+')',r:'V'};case'indexOf':return{c:'indexOf('+a+','+asV(ii[0])+')',r:'d'};case'map':return{c:'mapA('+a+','+lam(A[0],2)+')',r:'V'};case'filter':return{c:'filterA('+a+','+lam(A[0],2)+')',r:'V'};case'forEach':return{c:'eachA('+a+','+lam(A[0],2)+')',r:'V'};case'sort':return{c:'sortA('+a+','+lam(A[0],2)+')',r:'V'}}
 if(TT[t.k]){const e=CE[t.k];switch(m){case'set':return{c:'tcopy<'+e+'>('+a+','+ii[0].c+','+(ii[1]?asI(ii[1]):'0')+')',r:'V'};case'fill':return{c:'tfill<'+e+'>('+[a,asD(ii[0]),...ii.slice(1).map(asI)].join(',')+')',r:'V'};case'slice':case'subarray':return{c:'tslice<'+e+'>('+[a,...ii.map(asI)].join(',')+')',r:'V'};case'sort':return{c:'sortT<'+e+'>('+a+','+lam(A[0],2)+')',r:'V'}}}die('gen call .'+m+' on '+t.k,n)}
/* statements */
function body(f,r){R0.push(r);let c;if(f.node.body.type==='BlockStatement')c='{'+f.node.body.body.map(ST).join('')+(r==='V'?'return V();':r==='d'?'return NaN;':r==='b'?'return false;':'')+'}';else{const x=E(f.node.body);c='{'+(r==='void'?x.c+';':'return '+as(x,r)+';')+'}'}R0.pop();return c}
const R0=[];const blk=n=>n?'{'+(n.type==='BlockStatement'?n.body.map(ST).join('\n'):ST(n))+'}':'{}';
function vd(n){return n.declarations.map(d=>{const s=d.id.sym;if(s.fn){const f=s.fn,r=rk(f);return'auto '+id(s.name)+'=[&]('+f.params.map(p=>CT[pk(p)]+' '+id(p.name)).join(',')+')'+(r==='void'?'':'->'+CT[r])+body(f,r)+';'}const r=storage(s);return CT[r]+' '+id(s.name)+(d.init?'='+as(E(d.init),r):r==='d'?'=NaN':r==='b'?'=false':r==='i'?'=0':'')+';'}).join('')}
function ST(n){if(!n)return'';switch(n.type){case'BlockStatement':return'{'+n.body.map(ST).join('')+'}';case'EmptyStatement':return'';case'BreakStatement':return n.label?die('label',n):'break;';case'ContinueStatement':return'continue;';
 case'ExpressionStatement':{if(n.expression.type==='SequenceExpression')return n.expression.expressions.map(e=>'(void)('+E(e).c+');').join('');const x=E(n.expression);return x.c==='(void)0'?'':(x.stm||/^(\(|\[&\]|tset|tcopy|tfill)/.test(x.c)||1)?x.c+';\n':''}
 case'VariableDeclaration':return vd(n)+'\n';case'IfStatement':return'if('+asB(BE(n.test))+')'+blk(n.consequent)+(n.alternate?'else '+blk(n.alternate):'')+'\n';
 case'ReturnStatement':{const r=R0[R0.length-1];if(r==='void')return n.argument?'{'+E(n.argument).c+';return;}':'return;';if(!n.argument)return'return '+(r==='V'?'V()':r==='d'?'NaN':'false')+';';return'return '+as(E(n.argument),r)+';'}
 case'ForStatement':{const up=n.update?(n.update.type==='SequenceExpression'?n.update.expressions:[n.update]).map(e=>'(void)('+E(e).c+')').join(','):'';return'{'+(n.init?(n.init.type==='VariableDeclaration'?vd(n.init):E(n.init).c+';'):'')+'for(;'+(n.test?asB(BE(n.test)):'')+';'+up+')'+blk(n.body)+'}\n'}
 case'ForOfStatement':{const t=fd(n.right.ty),s=n.left.declarations[0].id.sym,r=storage(s);return'{V z_('+E(n.right).c+');for(int y_=0;y_<len(z_);y_++){'+CT[r]+' '+id(s.name)+'='+as({c:t.k==='arr'?'at(z_,y_)':TT[t.k]?'tat<'+CE[t.k]+'>(z_,y_)':'atAny(z_,y_)',r:TT[t.k]?'d':'V'},r)+';'+blk(n.body)+'}}\n'}
 case'ForInStatement':return n.items.map(b=>'{'+ST(b)+'}').join('');case'WhileStatement':return'while('+asB(BE(n.test))+')'+blk(n.body)+'\n';case'DoWhileStatement':return'do'+blk(n.body)+'while('+asB(BE(n.test))+');\n';
 case'SwitchStatement':{const d=E(n.discriminant),num=n.cases.every(c=>!c.test||(c.test.type==='Literal'&&Number.isInteger(c.test.value)));if(!num)die('switch',n);return'switch('+asI(d)+'){'+n.cases.map(c=>(c.test?'case '+c.test.value+':':'default:')+'{'+c.consequent.map(ST).join('')+'}').join('\n')+'}\n'}}die('stmt',n)}
const dflt=(C,x)=>{const m=C.node.body.body.find(m=>m.static&&m.key.name==='parameterDescriptors');let v=0;if(m)walk([m],n=>{if(n.type==='ObjectExpression'){const g=k=>n.properties.find(p=>(p.key.name||p.key.value)===k);if(g('name')&&g('name').value.value===x&&g('defaultValue')){const d=g('defaultValue').value;v=d.type==='UnaryExpression'?-d.argument.value:d.value}}});return typeof v==='number'?v:0};
/* ---------- write it out ---------- */
objs.clear();const seen2=t=>{t=fd(t);if(!t)return;if(t.k==='obj'&&!objs.has(t.id)){objs.set(t.id,t);for(const k in t.f)seen2(t.f[k])}if(t.k==='arr'&&!t.v2){t.v2=1;seen2(t.el)}};walk(top,n=>{if(n.type==='ObjectExpression')seen2(n.site)});
const isStatic=new Set();const sig=(C,m)=>{const f=C.m[m],r=rk(f);return'static '+(r==='void'?'void':CT[r])+' '+C.name+'_'+m+'('+[C.name+'*self',...f.params.map(p=>CT[pk(p)]+' '+id(p.name))].join(',')+')'};
let o='// Made by native/tools/jsc.mjs from the page\'s own effects. Do not edit: change the page and run the tool again.\n#pragma once\n#include "jsrt.h"\n#if defined(__clang__)\n#pragma clang diagnostic push\n#pragma clang diagnostic ignored "-Wunused-value"\n#endif\nnamespace jsr {\ninline double sgnj(double x){return x>0?1:x<0?-1:x;}\nstruct ProcBase:Obj{std::function<V(const V&)>onmsg;std::function<void(const V&)>post;};\n';
for(const t of objs.values()){const fs_=Object.keys(t.f);o+='struct Ob'+t.id+':Obj{'+fs_.map(k=>{const r=kd(t.f[k]);return CT[r]+' '+id(k)+(r==='d'?'=NaN':r==='b'?'=false':'')+';'}).join('')+'V get(const char*k)override{'+fs_.map(k=>'if(!std::strcmp(k,"'+k+'"))return V('+id(k)+');').join('')+'return V();}void each(const std::function<void(const char*,const V&)>&f)override{'+fs_.map(k=>'f("'+k+'",V('+id(k)+'));').join('')+'}};\n'}
for(const c in classes){const C=classes[c];o+='struct '+c+':'+(C.proc?'ProcBase':'Obj')+'{'+Object.keys(C.f).map(k=>{const r=kd(C.f[k]);return CT[r]+' '+id(k)+(r==='d'?'=0':r==='b'?'=false':'')+';'}).join('')+'};\n'}
for(const c in classes){const C=classes[c];for(const m in C.m)if(m!=='constructor')o+=sig(C,m)+';\n';o+='static V new_'+c+'('+C.m.constructor.params.map(p=>CT[pk(p)]+' '+id(p.name)).join(',')+');\n'}
const gf=(nm,f)=>{const r=rk(f);return'static '+(r==='void'?'void':CT[r])+' f_'+nm+'('+f.params.map(p=>CT[pk(p)]+' '+id(p.name)).join(',')+')'};
for(const k in funcs)o+=gf(k,funcs[k])+';\n';globals.forEach(d=>{const s=d.id.sym;if(s.fn)o+=gf(s.name,s.fn)+';\n'});
globals.forEach(d=>{const s=d.id.sym;if(!s.fn){const r=kd(s.ty);o+=(r==='V'?'static thread_local ':'static const ')+CT[r]+' g_'+s.name+'='+as(E(d.init),r)+';\n'}});
for(const k in funcs)o+=gf(k,funcs[k])+body(funcs[k],rk(funcs[k]))+'\n';globals.forEach(d=>{const s=d.id.sym;if(s.fn)o+=gf(s.name,s.fn)+body(s.fn,rk(s.fn))+'\n'});
for(const c in classes){const C=classes[c],k=C.m.constructor;o+='static V new_'+c+'('+k.params.map(p=>CT[pk(p)]+' '+id(p.name)).join(',')+'){auto*self=new '+c+'();V me_(K::Obj,self);'+body(k,'void')+'return me_;}\n';for(const m in C.m)if(m!=='constructor')o+=sig(C,m)+body(C.m[m],rk(C.m[m]))+'\n'}
o+='struct ParDef{const char*name;double def;};struct ProcDef{const char*name;V(*make)(const V&);void(*run)(Ref*,const V&,const V&,const V&);std::vector<ParDef>par;};\ninline const std::vector<ProcDef>&procDefs(){static const std::vector<ProcDef>d={\n'+procs.map(([n,c])=>{const C=classes[c],np=C.m.process.params.length;return'{"'+n+'",[](const V&a){(void)a;return new_'+c+'('+C.m.constructor.params.map(()=>'a').join(',')+');},[](Ref*s,const V&i,const V&o,const V&p){(void)i;(void)o;(void)p;'+c+'_process(('+c+'*)s'+[',i',',o',',p'].slice(0,np).join('')+');},{'+C.par.map(x=>'{"'+x+'",'+dflt(C,x)+'}').join(',')+'}}'}).join(',\n')+'};return d;}\n}  // namespace jsr\n#if defined(__clang__)\n#pragma clang diagnostic pop\n#endif\n';
fs.writeFileSync(outp,o);const cnt={d:0,b:0,V:0,i:0};syms.forEach(s=>cnt[storage(s)]++);console.log('translated',procs.length,'effects,',o.length,'bytes, passes',it,'locals',JSON.stringify(cnt));
const any=[];for(const c in classes)for(const k in classes[c].f)if(fd(classes[c].f[k])===ANY)any.push(c+'.'+k);console.log('untyped fields:',any.join(' ')||'none');syms.forEach(s=>{if(fd(s.ty)===ANY)process.stdout.write(s.name+' ')});console.log();
