export const TAU=Math.PI*2, MIN=40, MAX=140, BALL=16, CUBE=5, COUNT=27;
export const COLORS=['#f80c12','#ee1100','#ff3311','#ff4422','#ff6644','#ff9933','#feae2d','#ccbb33','#d0c310','#aacc22','#69d025','#22ccaa','#12bdb9','#11aabb','#4444dd','#3311bb','#3b0cbd','#442299'];
export const POWER=['Double points','Slow cubes','Reverse cubes'];
const clamp=(x,lo,hi)=>Math.min(hi,Math.max(lo,x));
export function reset(random=Math.random){
 const s={angle:0,radius:42,lives:5,score:0,time:0,cubes:[],random,color:0,spawnAngle:random()*TAU,pickup:null,power:-1,powerTime:0,nextPower:10};
 for(let i=0;i<COUNT;i++)s.cubes.push(cube(s,i));
 return s;
}
function cube(s,i,c){
 const a=c?(s.spawnAngle=(s.spawnAngle+TAU/COUNT)%TAU):i*TAU/COUNT;
 return {a,d:c?220+s.random()*125:150+s.random()*150,color:COLORS[s.color++%COLORS.length],spin:s.random()*TAU,speed:c?Math.min(31,c.speed+1+s.random()):10};
}
export function step(s,dt,held,playing=true){
 s.angle=(s.angle+Math.PI/180*100*dt)%TAU;
 s.radius=clamp(s.radius+(held?300:-200)*dt,MIN,MAX);
 if(!playing||s.lives===0)return [];
 s.time+=dt;
 const hits=[],x=Math.cos(s.angle)*s.radius,y=Math.sin(s.angle)*s.radius;
 if(s.powerTime>0&&(s.powerTime-=dt)<=0)s.power=-1;
 if(s.pickup?.until<s.time)s.pickup=null;
 if(s.time>=s.nextPower){
   s.nextPower=s.time+(s.score<3000?5:10);
   if(s.score>=3000&&!s.pickup){const a=s.random()*TAU,d=65+s.random()*65;s.pickup={x:Math.cos(a)*d,y:Math.sin(a)*d,type:Math.floor(s.random()*3),until:s.time+10}}
 }
 if(s.pickup&&(x-s.pickup.x)**2+(y-s.pickup.y)**2<=24**2){
   const p=s.pickup;s.power=p.type;s.powerTime=s.power===2?5:10;s.pickup=null;hits.push({...p,kind:'power'});
 }
 for(let i=0;i<s.cubes.length;i++){
  const c=s.cubes[i];const v=s.power===1?8:s.power===2?-18:c.speed;
  c.d=Math.max(0,c.d-v*dt);c.spin+=dt*(2.4+c.speed/20);
  const cx=Math.cos(c.a)*c.d,cy=Math.sin(c.a)*c.d;
  const pop=(x-cx)**2+(y-cy)**2<=(BALL+CUBE)**2;
  if(pop||c.d<=11){
   const points=pop?clamp(Math.floor((c.d-40)/10)*10,10,100)*(s.power===0?2:1):0;
   if(pop)s.score+=points;else s.lives--;
   hits.push({x:cx,y:cy,color:c.color,points,kind:pop?'pop':'miss'});
   s.cubes[i]=cube(s,i,c);
   if(s.lives===0)break;
  }
 }
 return hits;
}
