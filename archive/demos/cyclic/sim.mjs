export const TAU=Math.PI*2, MIN=40, MAX=140, BALL=9, CUBE=7;
const clamp=(x,lo,hi)=>Math.min(hi,Math.max(lo,x));
export function reset(random=Math.random){
 const s={angle:-Math.PI/2,radius:42,lives:5,score:0,time:0,cubes:[],random,hue:random()*360,spawnAngle:random()*TAU,centerHue:143};
 for(let i=0;i<20;i++) s.cubes.push(newCube(s,i));
 return s;
}
function newCube(s,i,c){
 const a=c?(s.spawnAngle=(s.spawnAngle+TAU/20)%TAU):i*TAU/20+(s.random()-.5)*.22;
 const d=c?190+s.random()*75: (i===0?83:105+s.random()*155);
 s.hue=(s.hue+222.492)%360;
 return {a,d,hue:s.hue,spin:s.random()*TAU,speed:c?Math.min(40,c.speed+1+s.random()*2):11+s.random()*11};
}
export function step(s,dt,held,playing=true){
 s.angle=(s.angle+Math.PI/180*100*dt)%TAU;
 s.radius=clamp(s.radius+(held?300:-200)*dt,MIN,MAX);
 if(!playing||s.lives===0)return [];
 s.time+=dt;
 const x=Math.cos(s.angle)*s.radius,y=Math.sin(s.angle)*s.radius, hits=[];
 for(let i=0;i<s.cubes.length;i++){
  const c=s.cubes[i];
  c.d=Math.max(0,c.d-(c.speed+Math.min(10,s.time/28))*dt);
  c.spin+=dt*(1.7+c.speed/30);
  const cx=Math.cos(c.a)*c.d,cy=Math.sin(c.a)*c.d;
  const pop=(x-cx)**2+(y-cy)**2<=(BALL+CUBE)**2;
  if(pop||c.d<=11){
   if(pop)s.score++;else {s.lives--;s.centerHue=c.hue}
   hits.push({x:cx,y:cy,hue:c.hue,pop});
   s.cubes[i]=newCube(s,i,c);
   if(s.lives===0)break;
  }
 }
 return hits;
}

