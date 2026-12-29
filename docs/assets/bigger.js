// A button that makes a picture and the text beside it fill the screen, and back. Esc makes it small again.
// box: the part that grows. after: called when it has changed size. step(-1 or 1), if given: adds Previous and Next buttons.
function bigger(box,after,step){
  if(!document.getElementById('bigcss')){const s=document.createElement('style');s.id='bigcss';s.textContent=`
.bigb{position:absolute;right:6px;top:6px;z-index:2;background:none;color:var(--soft);padding:8px;line-height:0;border:0;border-radius:8px;cursor:pointer}.bigb:hover{color:var(--ink)}.bigb svg{width:18px!important;height:18px!important;max-width:none;fill:none;stroke:currentColor;stroke-width:1.8;stroke-linecap:round;stroke-linejoin:round}.find .pic,.find>.bigb{grid-area:1/1}.find>.bigb{position:relative;right:auto;top:auto;justify-self:end;align-self:start;margin:6px}
.isbig{position:fixed!important;inset:0;z-index:60;height:100dvh!important;min-height:0!important;margin:0!important;padding:22px 28px!important;border:0!important;background:var(--bg)!important}
.find.isbig{grid-template-columns:minmax(0,1fr) minmax(220px,340px);grid-template-rows:minmax(0,1fr)}.find.isbig .pic{width:100%;height:100%;aspect-ratio:auto;min-height:0}
.bigs{display:flex;gap:8px;margin-top:18px}.bigs button{font:inherit;font-weight:600;border:0;border-radius:9px;padding:9px 16px;background:var(--two);color:var(--twoi);cursor:pointer}.by{color:var(--soft);font-size:15px}.by a{color:inherit}
@media(max-width:760px){.isbig{padding:16px!important}.find:not(.isbig) .pic{align-self:start}.find:not(.isbig)>.bigb{margin:2px}.bigs{margin-top:10px}.bigs button{font-size:14px;padding:7px 12px}.by{font-size:13px}.isbig .by{font-size:15px}}
@media(max-width:760px) and (orientation:portrait){.find.isbig{grid-template-columns:minmax(0,1fr);grid-template-rows:minmax(0,1fr) auto;gap:14px}}`;document.head.append(s)}
  const b=document.createElement('button');b.type='button';b.className='bigb';let on=false;
  const set=v=>{on=v;box.classList.toggle('isbig',v);document.documentElement.style.overflow=v?'hidden':'';b.title=v?'Smaller':'Bigger';b.setAttribute('aria-label',v?'Make it small again':'Make it fill the screen');b.innerHTML=`<svg viewBox="0 0 16 16" aria-hidden="true"><path d="${v?'M14 2 9.5 6.5M9.5 2.8v3.7h3.7M2 14l4.5-4.5M6.5 13.2V9.5H2.8':'M9.5 6.5 14 2M10 2h4v4M6.5 9.5 2 14M6 14H2v-4'}"/></svg>`;if(after)after(v)};
  b.onclick=()=>set(!on);addEventListener('keydown',e=>{if(on&&e.key==='Escape'){set(false);b.focus()}});(box.querySelector('#box')||box).append(b);
  if(step){const d=document.createElement('div');d.className='bigs';for(const [t,n] of [['Previous',-1],['Next',1]]){const x=document.createElement('button');x.type='button';x.textContent=t;x.onclick=()=>step(n);d.append(x)}(box.querySelector('.pic')?box.children[1]:box.firstElementChild).append(d)}
  set(false);return()=>on}
// Every section under the picture can be hidden: a Hide button next to its title. Pages that draw on canvases listen for "shown".
function folds(){document.querySelectorAll('.pt').forEach((s,i)=>{const h=s.querySelector('h2'),w=document.createElement('div'),b=document.createElement('button');w.id='part'+i;while(h.nextSibling)w.append(h.nextSibling);s.append(w);
  b.type='button';b.className='fold';b.textContent='Hide';b.setAttribute('aria-expanded',true);b.setAttribute('aria-controls',w.id);b.setAttribute('aria-label','Hide: '+h.textContent);const t=h.textContent;h.append(' ',b);
  b.onclick=()=>{w.hidden=!w.hidden;b.textContent=w.hidden?'Show':'Hide';b.setAttribute('aria-expanded',!w.hidden);b.setAttribute('aria-label',b.textContent+': '+t);if(!w.hidden)document.dispatchEvent(new Event('shown'))}})}
