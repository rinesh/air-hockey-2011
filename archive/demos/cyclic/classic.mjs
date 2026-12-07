import {reset,step,COLORS,POWER} from './classic-sim.mjs';
const $=id=>document.getElementById(id),canvas=$('canvas'),ctx=canvas.getContext('2d');
const screen=$('screen'),pause=$('pause'),play=$('play'),panel=$('panel'),sound=$('sound'),music=$('music');
const reduced=matchMedia('(prefers-reduced-motion: reduce)'), root='assets/';
const files=['Default','gamebg','bg_overlay','circle','cube','tri','life','life_locked','power','powerActive','stars','numbers'];
const sprites=Object.fromEntries(files.map(name=>{const a=new Image();a.src=root+name+'.png';return [name,a]}));
const ready=a=>a.complete&&a.naturalWidth>0;
function colored(a,color){
 const layer=document.createElement('canvas');layer.width=a.naturalWidth;layer.height=a.naturalHeight;
 const c=layer.getContext('2d');c.drawImage(a,0,0);c.globalCompositeOperation='source-in';c.fillStyle=color;c.fillRect(0,0,layer.width,layer.height);return layer;
}
const tinted={cubes:new Map(),stars:new Map()};
await Promise.allSettled(files.map(name=>sprites[name].decode()));
if(ready(sprites.tri))tinted.tri=colored(sprites.tri,'#00e921');
if(ready(sprites.numbers))tinted.numbers=colored(sprites.numbers,'#2522a3');
for(const color of COLORS){if(ready(sprites.cube))tinted.cubes.set(color,colored(sprites.cube,color));if(ready(sprites.stars))tinted.stars.set(color,colored(sprites.stars,color));}
const digits=[[426,0,23,34,1,7],[117,43,15,34,3,7],[487,77,24,33,0,8],[94,43,23,34,1,7],[70,43,24,34,0,7],[47,43,23,34,1,7],[23,43,24,34,0,7],[0,43,23,34,1,7],[472,0,23,34,1,7],[449,0,23,34,1,7]];
const read=(k,d)=>{try{return localStorage.getItem('cyclic.classic.'+k)??d}catch{return d}};
const save=(k,v)=>{try{localStorage.setItem('cyclic.classic.'+k,v)}catch{}};
let best=Math.max(0,Number(read('best',0))||0),muted=read('sound','on')==='off';
const audioFiles={pop:'cubepop',miss:'looselife',over:'GameOver',button:'button_click',power:'powerup'};
let audioClock=0, other=new Map();
music.volume=.65;
function effect(kind){
 if(muted||!audioFiles[kind])return;
 const now=performance.now();
 if(kind==='pop'&&now-audioClock<75)return;
 if(kind==='pop')audioClock=now;
 if(!other.has(kind)){const a=new Audio(root+audioFiles[kind]+'.mp3');a.volume=.74;other.set(kind,a);}
 const a=other.get(kind);a.currentTime=0;a.play().catch(()=>{});
}
let mode='ready',state=reset(),pointer=null,key=false,trail=[],burst=[],acc=0,clock=0,last=0;
let dpr=2,seen='';
function syncMusic(){
 if(mode!=='playing'||muted||document.hidden)music.pause();
 else music.play().catch(()=>{});
}
function labelSound(){
 sound.setAttribute('aria-pressed',String(!muted));sound.setAttribute('aria-label',muted?'Enable sound':'Mute sound');
 sound.querySelector('img').src=root+(muted?'soundOff':'soundOn')+'.png';
}
function change(next){
 mode=next;pointer=null;key=false;
 panel.hidden=next==='playing';pause.hidden=next!=='playing';panel.classList.toggle('card',next==='paused'||next==='over');
 $('panelTitle').classList.toggle('sr',next==='ready');$('panelBody').hidden=next==='ready';
 if(next==='paused'){$('panelTitle').textContent='Paused';$('panelBody').textContent='Your orbit is right here.';play.textContent='Resume'}
 if(next==='over'){$('panelTitle').textContent='Game over';$('panelBody').textContent='Score '+state.score+' • Best '+best;play.textContent='Play again'}
 syncMusic();
}
function start(){
 state=reset();trail=[];burst=[];acc=0;clock=0;music.currentTime=0;change('playing');effect('button');hud();
}
play.addEventListener('click',()=>{if(mode==='paused'){change('playing');effect('button')}else start();play.blur();});
pause.addEventListener('click',()=>{change('paused');effect('button');play.focus()});
sound.addEventListener('click',()=>{muted=!muted;save('sound',muted?'off':'on');labelSound();syncMusic();if(muted)other.forEach(a=>a.pause());});
screen.addEventListener('pointerdown',e=>{
 if(e.target.closest('button,.panel')||pointer!==null||(e.pointerType==='mouse'&&e.button!==0))return;
 if(mode==='ready')start();
 if(mode!=='playing')return;
 e.preventDefault();pointer=e.pointerId;screen.setPointerCapture(e.pointerId);
});
for(const event of ['pointerup','pointercancel','lostpointercapture'])screen.addEventListener(event,e=>{if(e.pointerId===pointer)pointer=null;});
window.addEventListener('keydown',e=>{
 if(e.code==='Space'&&!(e.target instanceof HTMLElement&&e.target.closest('button,a'))){
  e.preventDefault();if(e.repeat)return;
  if(mode==='ready'||mode==='over')start();
  if(mode==='playing')key=true;
 }
 if((e.code==='KeyP'||e.code==='Escape')&&!e.repeat&&(mode==='playing'||mode==='paused')){
  e.preventDefault();change(mode==='playing'?'paused':'playing');
 }
});
window.addEventListener('keyup',e=>{if(e.code==='Space')key=false});
function suspend(){pointer=null;key=false;if(mode==='playing')change('paused');}
window.addEventListener('blur',suspend);
document.addEventListener('visibilitychange',()=>{if(document.hidden)suspend()});
new ResizeObserver(()=>{const w=canvas.clientWidth;const ratio=Math.min(window.devicePixelRatio||1,2);dpr=Math.min(3,w*ratio/320)||1;canvas.width=Math.round(dpr*320);canvas.height=Math.round(dpr*480);}).observe(screen);
function sprite(a,x,y,w,h=w,angle=0){
 if(!a||!(a instanceof HTMLCanvasElement)&&!ready(a))return;
 if(angle===0){ctx.drawImage(a,x-w/2,y-h/2,w,h);return}
 ctx.save();ctx.translate(x,y);ctx.rotate(angle);ctx.drawImage(a,-w/2,-h/2,w,h);ctx.restore();
}
function number(n,x,y,scale=1){
 const str=String(n), s=scale*.5;let left=x-str.length*25*s/2;
 if(!tinted.numbers){ctx.fillStyle='#2822b8';ctx.font=(17*scale)+'px monospace';ctx.textAlign='center';ctx.fillText(str,x,y+6);return;}
 for(const ch of str){const [u,v,w,h,ox,oy]=digits[+ch];ctx.drawImage(tinted.numbers,u,v,w,h,left+ox*s,y+(oy-24)*s,w*s,h*s);left+=25*s;}
}
function draw(){
 ctx.setTransform(dpr,0,0,dpr,0,0);
 ctx.fillStyle='#a7fbff';ctx.fillRect(0,0,320,480);
 if(mode==='ready'){sprite(sprites.Default,160,240,320,480);return;}
 sprite(sprites.gamebg,160,240,320,480);
 const x=160,y=230;
 for(const c of state.cubes){
  const dx=Math.cos(c.a)*c.d,dy=Math.sin(c.a)*c.d;
  if(Math.abs(dx)<174&&Math.abs(dy)<250)sprite(tinted.cubes.get(c.color),x+dx,y+dy,10,10,c.spin);
 }
 if(state.pickup){const p=state.pickup;sprite(sprites.power,x+p.x,y+p.y,20,20);}
 sprite(tinted.tri,x+Math.cos(state.angle)*5,y+Math.sin(state.angle)*5,32,32,state.angle);
 if(!reduced.matches){
  for(let i=0;i<trail.length;i++){const p=trail[i];ctx.globalAlpha=(i+1)/trail.length*.45;sprite(sprites.circle,x+p.x,y+p.y,32);}
  ctx.globalAlpha=1;
  for(const p of burst){
   ctx.globalAlpha=Math.max(0,p.ttl/.65);
   if(p.kind==='pop'){sprite(tinted.stars.get(p.color),x+p.x,y+p.y,22+(1-p.ttl)*14);number(p.points,x+p.x,y+p.y-25*(1-p.ttl),.72);}
   if(p.kind==='power')sprite(sprites.powerActive,x+p.x,y+p.y,38);
   ctx.globalAlpha=1;
  }
 }
 sprite(sprites.circle,x+Math.cos(state.angle)*state.radius,y+Math.sin(state.angle)*state.radius,32);
 sprite(sprites.bg_overlay,160,240,320,480);
 for(let i=0;i<10;i++){
  let a=i<5?sprites.life_locked:sprites.life;
  if(i>=5&&i-5>=state.lives)ctx.globalAlpha=.16;
  sprite(a,16+i*32,20,32);ctx.globalAlpha=1;
 }
 number(state.score,160,48);
 if(state.power>=0){
  sprite(sprites.powerActive,100,50,20);
  ctx.font='700 11px monospace';ctx.textAlign='center';ctx.fillStyle='#281e96';ctx.fillText(POWER[state.power],160,72);
 }
}
function hud(){
 const words=[state.score,best,state.lives].join('|');if(words===seen)return;seen=words;
 $('score').textContent='Score '+state.score;$('best').textContent='Best '+best;$('lives').textContent=state.lives+' lives';
}
function frame(now){
 if(!last)last=now;
 const elapsed=Math.min(.06,(now-last)/1000);last=now;
 if(mode==='playing'){
  acc+=elapsed;
  while(acc>=1/120){
   const dt=1/120;acc-=dt;
   const events=step(state,dt,pointer!==null||key);
   clock+=dt;
   if(clock>.018){clock=0;trail.push({x:Math.cos(state.angle)*state.radius,y:Math.sin(state.angle)*state.radius});if(trail.length>16)trail.shift();}
   for(const e of events){if(!reduced.matches)burst.push({...e,ttl:.65});effect(e.kind);}
   burst=burst.filter(p=>(p.ttl-=dt)>0);
   if(state.score>best){best=state.score;save('best',best)}
   if(state.lives===0){change('over');effect('over');acc=0;break;}
  }
 }
 hud();draw();requestAnimationFrame(frame);
}
labelSound();change('ready');play.disabled=false;requestAnimationFrame(frame);
