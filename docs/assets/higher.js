// Blocks in four dimensions and up, drawn as 3D blocks: the last three sides make each one, and the sides before them say where it stands. Needs block.js.
// A 7x3x2x2 block is seven 3x2x2 blocks in a row. In 5D they make a grid, and in 6D and 7D a grid of grids.
const Higher=(()=>{
const C=Chomp3D,still=matchMedia('(prefers-reduced-motion:reduce)').matches;
function lay(box,opt,D,bites,aim,H){const o=D.slice(0,-3),B=D.slice(-3),m=Math.max(B[0],B[1]),h=C.full(...B,m);
    const X=o.filter((_,i)=>o.length%2?i%2===0:i%2===1),Y=o.filter((_,i)=>o.length%2?i%2===1:i%2===0);   // which outer sides run across and which run down
    let cols=X.reduce((a,b)=>a*b,1),rows=Y.reduce((a,b)=>a*b,1);const n=cols*rows,[W,T]=opt.room?opt.room():[box.clientWidth,1e9],k=.62+.2*B[2]/m+(B[2]>m?.15:0),size=(c,r)=>Math.min((W-(c-1)*6)/c,(T-r*(opt.bare?4:26))/r/k,opt.max||190);
    if(o.length===1){let best=cols;if(size(n,1)<(opt.bare?30:W<500?64:96))for(let c=1;c<=n;c++)if(size(c,Math.ceil(n/c))>size(best,Math.ceil(n/best))*(best===n?1.35:1))best=c;cols=best}   // one row, or folded into several when that's bigger
    const z=Math.max(opt.min||24,Math.floor(size(cols,o.length===1?Math.ceil(n/cols):rows)));box.style.gridTemplateColumns=`repeat(${cols},${z}px)`;if(opt.bare)box.style.gap='3px 2px';const all=[],F=[];
    const at=(a,i)=>{const r=[];for(let j=a.length;j--;){r[j]=i%a[j]+1;i=Math.floor(i/a[j])}return r};
    for(let i=0;i<n;i++){const wide=X.reduce((a,b)=>a*b,1),x=at(X,i%wide),y=at(Y,Math.floor(i/wide)),p=o.map((_,j)=>(o.length%2?j%2===0:j%2===1)?x[j>>1]:y[j>>1]);
      const f=document.createElement('figure'),c=document.createElement('canvas'),q=document.createElement('figcaption');c.style.height=Math.round(z*k)+'px';q.textContent=p.join(',');f.append(c);if(!opt.bare)f.append(q);F.push(f);
      if(i%wide&&X.length>1&&i%X[X.length-1]===0)f.classList.add('gapx');const d=Math.floor(i/wide);if(d&&Y.length>1&&d%Y[Y.length-1]===0)f.classList.add('gapy');
      const full=p.reduce((t,v,j)=>t*o[j]+v-1,0),s={h:H?Uint8Array.from(H[full],Number):h,dims:B,back:opt.back,safe:full?1:0};if(H&&!opt.bare)s.box='fit';if(opt.bare)s.max=60;if(aim){if(p.every((v,j)=>v>=aim[j]))s.aim=aim.slice(-3).map(v=>v-1)}else{s.marks=bites.filter(b=>p.every((v,j)=>v===b[j])).map(b=>b.slice(-3).map(v=>v-1));s.through=true}
      all.push([c,s])}
    box.setAttribute('aria-label',`${D.join(' by ')}, drawn as ${n} 3D blocks, with ${aim?'a winning bite':'the winning bites'} in yellow. Drag or use the arrow keys to turn them.`);box.replaceChildren(...F);return all}
// a small still picture of a position, without numbers
function still1(box,opt,D,bites,H){box.classList.add('hb');const all=lay(box,{...opt,bare:true,min:10},D,bites||[],null,H),go=()=>{for(const [c,s] of all)C.paint(c,s,{a:Math.PI/4,e:.6155})};go();return go}
// box: where to draw. opt.back: the color behind it. opt.room(): [width, height] it may use. Returns show(sides, bites, aim, heights): aim is one bite to cut out, otherwise every bite shows through. heights: for a partly eaten block, the heights in each 3D block, as strings of digits.
function view(box,opt={}){
  const ang={a:.72,e:.56};let all=[],raf=0,spin=!still&&!!opt.spin,seen=false,last=0,held=null,now=null;
  box.classList.add('hb');box.tabIndex=0;box.setAttribute('role','img');
  const draw=()=>{for(const [c,s] of all)C.paint(c,s,ang)},soon=()=>{if(!raf)raf=requestAnimationFrame(()=>{raf=0;draw()})};
  function show(...q){now=q;all=lay(box,opt,...q);draw()}
  const tilt=v=>Math.max(.1,Math.min(1.35,v));
  box.addEventListener('pointerdown',e=>{held=[e.clientX,e.clientY,ang.a,ang.e];spin=false;box.setPointerCapture(e.pointerId)});
  box.addEventListener('pointermove',e=>{if(!held)return;ang.a=held[2]-(e.clientX-held[0])*.01;ang.e=tilt(held[3]+(e.clientY-held[1])*.008);soon()});
  box.addEventListener('pointerup',()=>held=null);box.addEventListener('pointercancel',()=>held=null);
  box.addEventListener('keydown',e=>{const m={ArrowLeft:[.15,0],ArrowRight:[-.15,0],ArrowUp:[0,-.1],ArrowDown:[0,.1]}[e.key];if(!m)return;e.preventDefault();e.stopPropagation();spin=false;ang.a+=m[0];ang.e=tilt(ang.e+m[1]);soon()});
  new IntersectionObserver(x=>{seen=x[0].isIntersecting}).observe(box);matchMedia('(prefers-color-scheme:dark)').addEventListener('change',soon);
  const tick=t=>{const d=Math.min(50,t-last);last=t;if(!spin)return;if(seen&&all.length){ang.a+=d*.00022;draw()}requestAnimationFrame(tick)};requestAnimationFrame(tick);
  return {show,again:()=>{if(now)show(...now)}}}
const css=document.createElement('style');css.textContent=`.hb{display:grid;justify-content:center;gap:8px 6px;cursor:grab;touch-action:pan-y}.hb:active{cursor:grabbing}.hb figure{margin:0;min-width:0}.hb canvas{display:block!important;width:100%!important;margin:0!important;position:static!important;cursor:inherit!important}.hb figcaption{text-align:center;color:var(--soft);font-weight:400;font-size:12px;line-height:18px;margin:0}.hb .gapx{margin-left:0;border-left:1px solid var(--line)}.hb .gapy{border-top:1px solid var(--line);padding-top:6px}`;document.head.append(css);
return {view,still:still1}})();
