import {reset,step,TAU,MIN,MAX,BALL,CUBE} from './sim.mjs';
const $=id=>document.getElementById(id);
const canvas=$('canvas'),screen=$('screen'),ctx=canvas.getContext('2d');
const play=$('play'),pause=$('pause'),sound=$('sound'),panel=$('panel');
const read=(k,d)=>{try{return localStorage.getItem('cyclic.web.'+k)??d}catch{return d}};
const save=(k,v)=>{try{localStorage.setItem('cyclic.web.'+k,v)}catch{}};
const reduced=matchMedia('(prefers-reduced-motion: reduce)');
let best=Math.max(0,Number(read('best',0))||0), muted=read('sound','off')!=='on', audio=null;
let mode='ready', state=reset(), pointer=null, key=false, trail=[], spark=[], flash=0;
let w=320,h=365,dpr=1,t=0,acc=0,trailClock=0,shownScore=-1,shownLives=-1,shownBest=-1;
const DT=1/120;
function tone(pop){
 if(muted||!audio||audio.state!=='running')return;
 const a=audio.currentTime,o=audio.createOscillator(),g=audio.createGain();
 o.type=pop?'sine':'triangle';o.frequency.setValueAtTime(pop?550+((state.score%7)*65):156,a);
 o.frequency.exponentialRampToValueAtTime(pop?980:72,a+.12);
 g.gain.setValueAtTime(.0001,a);g.gain.exponentialRampToValueAtTime(pop?.12:.09,a+.012);g.gain.exponentialRampToValueAtTime(.0001,a+.17);
 o.connect(g).connect(audio.destination);o.start(a);o.stop(a+.18);
}
function unlockAudio(){
 if(muted)return;
 try{const A=window.AudioContext||window.webkitAudioContext;if(!A)return;audio??=new A();if(audio.state==='suspended')audio.resume().catch(()=>{});}catch{}
}
function audioLabel(){sound.textContent=muted?'Sound off':'Sound on';sound.setAttribute('aria-pressed',String(!muted))}
function clearInput(){pointer=null;key=false}
function setMode(next){
 mode=next;clearInput();
 panel.hidden=mode==='playing';pause.disabled=mode!=='playing'&&mode!=='paused';
 pause.textContent=mode==='paused'?'Resume':'Pause';pause.setAttribute('aria-label',pause.textContent);
 if(mode==='ready')return;
 if(mode==='paused'){
  $('stamp').textContent='TAKE A BREATHER';
  $('panelTitle').textContent='Paused';
  $('panelBody').textContent='Your orbit will be right here.';
  play.textContent='Resume';
 }else if(mode==='over'){
  $('stamp').textContent='RUN COMPLETE';
  $('panelTitle').textContent='Score: '+state.score;
  $('panelBody').textContent='Best: '+best+'. Ready for another orbit?';
  play.textContent='Play again';
 }
}
function begin(){
 state=reset();trail=[];spark=[];flash=0;acc=0;trailClock=0;setMode('playing');hud();
}
play.addEventListener('click',()=>{
 unlockAudio();
 if(mode==='paused')setMode('playing');else begin();
 play.blur();
});
pause.addEventListener('click',()=>setMode(mode==='paused'?'playing':'paused'));
sound.addEventListener('click',()=>{muted=!muted;save('sound',muted?'off':'on');audioLabel();unlockAudio();tone(true)});
screen.addEventListener('pointerdown',e=>{
 if(e.target.closest('.panel')||pointer!==null||(e.pointerType==='mouse'&&e.button!==0))return;
 if(mode==='ready')begin();
 if(mode!=='playing')return;
 unlockAudio();e.preventDefault();pointer=e.pointerId;screen.setPointerCapture(e.pointerId);
});
function release(e){if(e.pointerId===pointer)pointer=null}
for(const event of ['pointerup','pointercancel','lostpointercapture'])screen.addEventListener(event,release);
window.addEventListener('keydown',e=>{
 if(e.code==='Space'){
  if(e.target instanceof HTMLElement&&e.target.closest('button,a'))return;
  e.preventDefault();if(e.repeat)return;
  unlockAudio();if(mode==='ready'||mode==='over')begin();
  if(mode==='playing')key=true;
 }
 if((e.code==='Escape'||e.code==='KeyP')&&!e.repeat&&(mode==='playing'||mode==='paused')){
  e.preventDefault();setMode(mode==='playing'?'paused':'playing');
 }
});
window.addEventListener('keyup',e=>{if(e.code==='Space')key=false});
function suspend(){clearInput();if(mode==='playing')setMode('paused')}
window.addEventListener('blur',suspend);
document.addEventListener('visibilitychange',()=>{if(document.hidden)suspend()});
new ResizeObserver(()=>{
 const r=canvas.getBoundingClientRect();
 w=Math.max(1,r.width);h=Math.max(1,r.height);dpr=Math.min(window.devicePixelRatio||1,2);
 canvas.width=Math.max(1,Math.round(w*dpr));canvas.height=Math.max(1,Math.round(h*dpr));
}).observe(screen);
function disk(x,y,r,color){ctx.fillStyle=color;ctx.beginPath();ctx.arc(x,y,r,0,TAU);ctx.fill()}
function ring(r,color,dash=[]){ctx.strokeStyle=color;ctx.lineWidth=.85;ctx.setLineDash(dash);ctx.beginPath();ctx.arc(0,0,r,0,TAU);ctx.stroke();ctx.setLineDash([])}
function draw(){
 ctx.setTransform(dpr,0,0,dpr,0,0);ctx.fillStyle='#dce6be';ctx.fillRect(0,0,w,h);
 const g=Math.min(w/320,h/330);
 ctx.translate(w/2,h/2);ctx.scale(g,g);
 ctx.strokeStyle='#84946c38';ctx.lineWidth=.6;ctx.beginPath();
 ctx.moveTo(-w/g/2,0);ctx.lineTo(w/g/2,0);ctx.moveTo(0,-h/g/2);ctx.lineTo(0,h/g/2);ctx.stroke();
 for(const radius of [MIN,90,MAX])ring(radius,radius===90?'#78875761':'#60714d83',radius===90?[2,7]:[]);
 if(!reduced.matches&&flash>0)disk(0,0,32,'rgba(207,54,47,'+Math.min(flash,.30)+')');
 for(const c of state.cubes){
  const x=Math.cos(c.a)*c.d,y=Math.sin(c.a)*c.d;
  const xx=Math.min(155,w/g/2-7),yy=Math.min(175,h/g/2-7);
  if(Math.abs(x)>xx||Math.abs(y)>yy){
   if(c.d<190){const k=Math.min(xx/Math.abs(x),yy/Math.abs(y));disk(x*k,y*k,2.25,'hsl('+c.hue+' 44% 36%)')}
   continue;
  }
  ctx.save();ctx.translate(x,y);ctx.rotate(c.spin);
  ctx.fillStyle='hsl('+c.hue+' 54% 34%)';ctx.fillRect(-CUBE,-CUBE,CUBE*2,CUBE*2);
  ctx.strokeStyle='#1e2e2270';ctx.lineWidth=.8;ctx.strokeRect(-CUBE,-CUBE,CUBE*2,CUBE*2);
  ctx.fillStyle='#fff8dc58';ctx.fillRect(-3,-3,6,6);ctx.restore();
 }
 if(!reduced.matches){
  trail.forEach((p,i)=>disk(p.x,p.y,Math.max(.6,i*.55),'rgba(186,52,42,'+i*.025+')'));
  for(const p of spark)disk(p.x,p.y,1.8,'hsla('+p.hue+' 56% 36% / '+Math.max(0,p.ttl/.36)+')');
 }
 const x=Math.cos(state.angle)*state.radius,y=Math.sin(state.angle)*state.radius;
 ctx.save();ctx.rotate(state.angle);ctx.fillStyle='hsl('+state.centerHue+' 28% 20%)';ctx.beginPath();
 ctx.moveTo(16,0);ctx.lineTo(-9,-12);ctx.lineTo(-9,12);ctx.closePath();ctx.fill();ctx.restore();
 disk(x,y,BALL+2,'#79352b');disk(x,y,BALL,'#e25c4a');disk(x-2.5,y-2.6,2.2,'#ffd9ad');
}
function hud(){
 if(shownScore!==state.score){shownScore=state.score;$('score').textContent=String(shownScore)}
 if(shownBest!==best){shownBest=best;$('best').textContent=String(best);}
 if(shownLives!==state.lives){shownLives=state.lives;$('lives').textContent='◆'.repeat(shownLives)+'◇'.repeat(5-shownLives);$('lives').setAttribute('aria-label',shownLives+' lives')}
}
function frame(now){
 if(!t)t=now;const elapsed=Math.min(.1,(now-t)/1000);t=now;
 if(mode==='playing'||(mode==='ready'&&!reduced.matches)){
  acc+=elapsed;
  while(acc>=DT){
   acc-=DT;
   const hits=step(state,DT,pointer!==null||key,mode==='playing');
   if(hits.length){
    for(const e of hits){
     if(!e.pop)flash=.32;
     tone(e.pop);
     if(!reduced.matches)for(let i=0;i<7;i++){const a=i*TAU/7;spark.push({...e,vx:Math.cos(a)*66,vy:Math.sin(a)*66,ttl:.36})}
    }
    if(state.score>best){best=state.score;save('best',best)}
   }
   if(state.lives===0){setMode('over');acc=0;break}
   trailClock+=DT;
   if(trailClock>.025){trailClock=0;trail.push({x:Math.cos(state.angle)*state.radius,y:Math.sin(state.angle)*state.radius});if(trail.length>12)trail.shift()}
   flash=Math.max(0,flash-DT);
   spark=spark.filter(p=>(p.ttl-=DT)>0);
   for(const p of spark){p.x+=p.vx*DT;p.y+=p.vy*DT}
  }
 }
 hud();draw();requestAnimationFrame(frame);
}
audioLabel();setMode('ready');requestAnimationFrame(frame);

