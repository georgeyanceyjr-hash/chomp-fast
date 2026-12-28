// 3D Chomp, shared by the 3D page and the game: drawing a block, and looking positions up.
// A position is 25 heights (36 if the block is up to 6 wide): h[x*5+y] is how many cubes are stacked at (x,y). The violet cube is at (0,0,0).
const Chomp3D=(()=>{
const css=x=>getComputedStyle(document.documentElement).getPropertyValue(x).trim();
const full=(a,b,c,w=5)=>Uint8Array.from({length:w*w},(_,i)=>(i/w|0)<a&&i%w<b?c:0),count=h=>h.reduce((p,q)=>p+q,0);
const bite=(h,[x,y,z])=>h.map((n,i)=>(i/5|0)>=x&&i%5>=y?Math.min(n,z):n);
const bites=h=>{const o=[];for(let i=0;i<25;i++)for(let z=0;z<h[i];z++)if(i||z)o.push([i/5|0,i%5,z]);return o};

// ---- every P-position up to 5x5x5, each kept once however it is turned ----
// A position is five layers, each a staircase that fits on the one before. Its number is its place in the list of all 267,227,532.
let T=null,book=null;
function tables(){if(T)return T;const S=[];(function f(r){if(r.length===5){S.push(r);return}for(let x=0;x<=(r.length?r[r.length-1]:5);x++)f([...r,x])})([]);
  const sum=r=>r.reduce((p,q)=>p+q,0),code=r=>(((r[0]*6+r[1])*6+r[2])*6+r[3])*6+r[4];S.sort((p,q)=>sum(p)-sum(q)||code(p)-code(q));
  const id=new Uint8Array(7776),n=252,off=[];S.forEach((r,i)=>id[code(r)]=i);let c=new Float64Array(n).fill(1);
  for(let l=1;l<6;l++){const o=new Float64Array(n*n),d=new Float64Array(n);for(let p=0;p<n;p++){let s=0;for(let q=0;q<n;q++)if(S[q].every((v,i)=>v<=S[p][i])){o[p*n+q]=s;s+=c[q]}d[p]=s}off[l]=o;c=d}
  return T={id,off}}
const rank=h=>{const {id,off}=T;let k=0,p=251;for(let i=0;i<25;i+=5){const q=id[(((h[i]*6+h[i+1])*6+h[i+2])*6+h[i+3])*6+h[i+4]];k+=off[5-i/5][p*252+q];p=q}return k};
const swapXY=h=>{const o=new Uint8Array(25);for(let i=0;i<25;i++)o[i%5*5+(i/5|0)]=h[i];return o},swapYZ=h=>{const o=new Uint8Array(25);for(let i=0;i<25;i++)for(let z=0;z<h[i];z++)o[(i/5|0)*5+z]++;return o};
function turns(h){const a=swapXY(h),b=swapYZ(h),c=swapYZ(a),d=swapXY(b),e=swapXY(c);return [h,a,b,c,d,e]}
const load=()=>book||(book=fetch('play/3d.bin?v=60b974d9').then(r=>{if(!r.ok)throw 0;return new Response(r.body.pipeThrough(new DecompressionStream('gzip'))).arrayBuffer()}).then(b=>{tables();const u=new Uint8Array(b),n=new DataView(b).getUint32(0,true),k=new Uint32Array(n);let p=4,v=0;
  for(let i=0;i<n;i++){let g=0,m=1,x;do{x=u[p++];g+=(x&127)*m;m*=128}while(x>127);k[i]=v+=g}return k}).catch(e=>{book=null;throw e}));
const has=(k,h)=>{const r=Math.min(...turns(h).map(rank));let l=0,e=k.length;while(l<e){const m=l+e>>1;if(k[m]<r)l=m+1;else e=m}return k[l]===r};   // is it a P-position?
// the position at a place in the list
function nth(k,i){const {id,off}=T,S=[];id.forEach((v,c)=>{const r=[c/1296|0,(c/216|0)%6,(c/36|0)%6,(c/6|0)%6,c%6];if(r.every((x,j)=>!j||x<=r[j-1]))S[v]=r});let r=k[i],p=251;const o=[];
  for(let l=5;l;l--){let q=0;for(let j=0;j<252;j++)if(S[j].every((v,t)=>v<=S[p][t])&&off[l][p*252+j]<=r)q=j;r-=off[l][p*252+q];p=q;o.push(...S[q])}return Uint8Array.from(o)}

// ---- drawing ----
const F=[];for(let d=0;d<3;d++)for(const s of [-1,1]){const u=(d+1)%3,v=(d+2)%3,n=[0,0,0];n[d]=s;F.push([n,[[0,0],[1,0],[1,1],[0,1]].map(([m,w])=>{const p=[0,0,0];p[d]=s>0?1:0;p[u]=m;p[v]=w;return p})])}
const shade=(h,k)=>'rgb('+[1,3,5].map(i=>parseInt(h.slice(i,i+2),16)).map(v=>Math.round(k>1?v+(255-v)*(k-1):v*k)).join(',')+')';
// s: {h, dims:[a,b,c], aim: the bite to show, marks: bites to show in yellow, plain: outline the aim instead of coloring it, ghost: how solid the bitten part is}
function paint(c,s,view){const t=c.getContext('2d'),k=devicePixelRatio||1,W=c.clientWidth,H=c.clientHeight;if(!W||!H)return [];
  if(c.width!==Math.round(W*k)||c.height!==Math.round(H*k)){c.width=Math.round(W*k);c.height=Math.round(H*k)}t.setTransform(k,0,0,k,0,0);t.clearRect(0,0,W,H);
  const [A,B,D]=s.dims,R=Math.sqrt(s.h.length),{a,e}=view,ca=Math.cos(a),sa=Math.sin(a),ce=Math.cos(e),se=Math.sin(e),g=Math.hypot(A,B),z=Math.min(W/(g+.3),H/(D*.94+g*.62+.3),s.max||90);
  const at=(x,y,h)=>{x-=A/2;y-=B/2;h-=D/2;const X=x*ca-y*sa,Y=x*sa+y*ca;return [W/2+X*z,H/2-(h*ce-Y*se)*z]};
  const C={g:css('--board'),p:css('--two'),b:css('--hit'),l:css(s.back||'--bg'),s:css('--soft')},is=(x,y,h)=>x>=0&&y>=0&&h>=0&&x<A&&y<B&&h<(s.h[x*R+y]||0);
  const m=s.aim,go=(x,y,h)=>m&&x>=m[0]&&y>=m[1]&&h>=m[2],own=(x,y,h)=>m&&x===m[0]&&y===m[1]&&h===m[2],yel=(x,y,h)=>(m&&!s.plain&&x===m[0]&&y===m[1]&&h===m[2])||(s.marks||[]).some(q=>q[0]===x&&q[1]===y&&q[2]===h),solid=(x,y,h)=>is(x,y,h)&&(!go(x,y,h)||own(x,y,h)&&s.ghost===undefined);
  // the outline of the block it fits in, behind the cubes: only the edges where a side you can see meets one you can't
  if(s.box==='fit'){const M=[A,B,D],look=[sa*ce,ca*ce,se],see=(i,u)=>(u?1:-1)*look[i]>0;t.strokeStyle=C.s;t.globalAlpha=.6;t.lineWidth=1;t.setLineDash([3,4]);
    for(const [d,i,j] of [[0,1,2],[1,0,2],[2,0,1]])for(const u of [0,1])for(const w of [0,1])if(see(i,u)!==see(j,w)){const p=[0,0,0];p[i]=u*M[i];p[j]=w*M[j];const q=[...p];q[d]=M[d];const [X,Y]=at(...p),[U,V]=at(...q);t.beginPath();t.moveTo(X,Y);t.lineTo(U,V);t.stroke()}t.setLineDash([]);t.globalAlpha=1}
  const run=(n,v)=>Array.from({length:n},(_,i)=>v>0?i:n-1-i),P=[],mine=[];t.lineJoin='round';
  for(const h of run(D,se))for(const y of run(B,ca))for(const x of run(A,sa)){if(!is(x,y,h))continue;const so=solid(x,y,h),f=yel(x,y,h)?C.b:x+y+h?C.g:C.p;
    for(const [n,q] of F){if(n[0]*sa*ce+n[1]*ca*ce+n[2]*se<=1e-6)continue;const o=[x+n[0],y+n[1],h+n[2]];if(so?solid(...o):is(...o))continue;
      const v=q.map(p=>at(x+p[0],y+p[1],h+p[2]));t.beginPath();v.forEach(([X,Y],i)=>i?t.lineTo(X,Y):t.moveTo(X,Y));t.closePath();P.push([v,[x,y,h]]);
      if(so){t.fillStyle=shade(f,n[2]?1.16:.6+.38*Math.abs(n[0]*sa+n[1]*ca));t.fill();t.strokeStyle=C.l;t.lineWidth=Math.min(Math.max(1,z*.045),z*.1);t.stroke();if(s.plain&&own(x,y,h))mine.push(v)}
      else if(s.ghost!==undefined){t.globalAlpha=s.ghost;t.fillStyle=shade(f,n[2]?1.16:.6+.38*Math.abs(n[0]*sa+n[1]*ca));t.fill();t.globalAlpha=1}
      else{t.globalAlpha=.13;t.fillStyle=C.g;t.fill();t.globalAlpha=.55;t.strokeStyle=C.s;t.lineWidth=1;t.stroke();t.globalAlpha=1}}}
  t.strokeStyle=css('--ink');t.lineWidth=Math.max(2,z*.05);for(const v of mine){t.beginPath();v.forEach(([X,Y],i)=>i?t.lineTo(X,Y):t.moveTo(X,Y));t.closePath();t.stroke()}
  // the second copy of a half: the outside faces of the empty part, see-through violet
  if(s.other){const M=[A,B,D],col=C.p;for(const [n,q] of F){if(n[0]*sa*ce+n[1]*ca*ce+n[2]*se<=1e-6)continue;const i=n.findIndex(v=>v),j=i?0:1,k=i>1?1:2,o=[0,0,0];o[i]=n[i]>0?M[i]-1:0;
    for(o[j]=0;o[j]<M[j];o[j]++)for(o[k]=0;o[k]<M[k];o[k]++){if(is(...o))continue;const v=q.map(p=>at(o[0]+p[0],o[1]+p[1],o[2]+p[2]));t.beginPath();v.forEach(([X,Y],i)=>i?t.lineTo(X,Y):t.moveTo(X,Y));t.closePath();t.globalAlpha=n[2]?.16:.24;t.fillStyle=t.strokeStyle=col;t.fill()}}t.globalAlpha=1}
  // marks that can't be seen from here are drawn through the block, dashed
  if(s.through){P.inside=0;const mid=(p,q,f)=>p+(q-p)*f,top=(x,y)=>{for(let i=P.length;i--;)if(inside(P[i][0],x,y))return P[i][1];return null};
    for(const m of s.marks||[]){const V=[];for(const [n,q] of F)if(n[0]*sa*ce+n[1]*ca*ce+n[2]*se>1e-6)V.push(q.map(p=>at(m[0]+p[0],m[1]+p[1],m[2]+p[2])));
      if(V.some(v=>[.2,.5,.8].some(i=>[.2,.5,.8].some(j=>{const g=[0,1].map(d=>mid(mid(v[0][d],v[1][d],i),mid(v[3][d],v[2][d],i),j)),o=top(...g);return o&&o.every((c,d)=>c===m[d])}))))continue;
      P.inside++;t.lineWidth=Math.max(1,z*.035);t.setLineDash([z*.13,z*.09]);t.strokeStyle=t.fillStyle=C.b;for(const v of V){t.beginPath();v.forEach(([X,Y],i)=>i?t.lineTo(X,Y):t.moveTo(X,Y));t.closePath();t.globalAlpha=.28;t.fill();t.globalAlpha=1;t.stroke()}t.setLineDash([])}}
  if(s.box===1){t.strokeStyle=C.s;t.globalAlpha=.6;t.lineWidth=1;t.setLineDash([3,4]);const E=[[0,1,0,A],[1,0,0,B],[2,0,1,D]];for(const u of [0,1])for(const w of [0,1]){for(const [p,q] of [[[0,u*B,w*D],[A,u*B,w*D]],[[u*A,0,w*D],[u*A,B,w*D]],[[u*A,w*B,0],[u*A,w*B,D]]]){
      const mid=p.map((v,i)=>(v+q[i])/2),hid=mid.map((v,i)=>Math.max(0,Math.min([A,B,D][i]-1,Math.floor(v-1e-3))));if(is(...hid))continue;const [X,Y]=at(...p),[U,V]=at(...q);t.beginPath();t.moveTo(X,Y);t.lineTo(U,V);t.stroke()}}t.setLineDash([]);t.globalAlpha=1}
  return P}
const inside=(v,x,y)=>{let o=false;for(let i=0,j=v.length-1;i<v.length;j=i++){const [a,b]=v[i],[c,d]=v[j];if((b>y)!==(d>y)&&x<(c-a)*(y-b)/(d-b)+a)o=!o}return o};
// a canvas you can turn. on.move(cube or null) follows the pointer and on.tap(cube, kind of pointer) is a click that wasn't a drag
function view(c,get,on={}){const v={a:.72,e:.56};let P=[],held=null,q=0,spin=!!on.spin&&!matchMedia('(prefers-reduced-motion:reduce)').matches,last=0,seen=true;
  const now=()=>{P=paint(c,get(),v);if(on.paint)on.paint(P)},soon=()=>{if(!q)q=requestAnimationFrame(()=>{q=0;now()})},find=e=>{const r=c.getBoundingClientRect(),x=e.clientX-r.left,y=e.clientY-r.top;for(let i=P.length;i--;)if(inside(P[i][0],x,y))return P[i][1];return null};
  const turn=(da,de)=>{spin=false;v.a+=da;v.e=Math.max(.1,Math.min(1.35,v.e+de));soon()};
  c.addEventListener('pointerdown',e=>{held=[e.clientX,e.clientY,v.a,v.e,false];c.setPointerCapture(e.pointerId)});
  c.addEventListener('pointermove',e=>{if(held){const x=e.clientX-held[0],y=e.clientY-held[1];if(!held[4]&&Math.hypot(x,y)<6)return;held[4]=true;spin=false;v.a=held[2]-x*.01;v.e=Math.max(.1,Math.min(1.35,held[3]+y*.008));if(on.move)on.move(null);soon()}else if(on.move&&e.pointerType==='mouse')on.move(find(e))});
  c.addEventListener('pointerup',e=>{const h=held;held=null;if(h&&!h[4]&&on.tap)on.tap(find(e),e.pointerType)});c.addEventListener('pointercancel',()=>{held=null});c.addEventListener('pointerleave',e=>{if(!held&&on.move&&e.pointerType==='mouse')on.move(null)});
  c.addEventListener('keydown',e=>{const m={ArrowLeft:[.15,0],ArrowRight:[-.15,0],ArrowUp:[0,-.1],ArrowDown:[0,.1]}[e.key];if(m){e.preventDefault();turn(...m)}});
  new ResizeObserver(now).observe(c);matchMedia('(prefers-color-scheme:dark)').addEventListener('change',soon);
  if(spin){new IntersectionObserver(x=>{seen=x[0].isIntersecting}).observe(c);const f=n=>{const d=Math.min(50,n-last);last=n;if(!spin)return;if(seen&&!held){v.a+=d*.00022;now()}requestAnimationFrame(f)};requestAnimationFrame(f)}
  now();return{draw:soon,angle:v}}
return{full,count,bite,bites,load,has,nth,paint,view,css}})();
