import {BotEngine} from '../src/engine/engine.ts';
import {EXPRESSIONS} from '../src/engine/expressions.ts';
import {SHAPES} from '../src/engine/skins.ts';
import {writeFileSync} from 'node:fs';
const NS=SHAPES.length,NE=EXPRESSIONS.length, NX=13,NY=11;
const all=[],rests=[];
function tuple(f,expr){
 if(f.eyes.length!==2)throw new Error('Unexpected invisible eye at gaze limit '+expr.id);
 return f.eyes.map((e,i)=>[...e.matrix.match(/-?\d+(?:\.\d+)?/g).map(Number),e.alpha,expr.eyes[i].w*50,expr.eyes[i].h*50]);
}
for(let si=0;si<NS;si++){
 const shape=SHAPES[si],g=[],r=[];
 for(const e of EXPRESSIONS){
  const eng=new BotEngine(100,'idle',shape.radii,e);
  r.push(tuple(eng.sample(.8),e));const list=[];
  for(let y=0;y<NY;y++)for(let x=0;x<NX;x++){
   eng.setLook({yaw:(x-6)*8,pitch:(5-y)*7,mix:1,wander:0,spin:0},-1,.15);
   list.push(tuple(eng.sample(.8),e));
  }
  g.push(list);
 }
 all.push(g);rests.push(r);
 console.log('sampled',shape.id)
}
function literal(v){return Array.isArray(v)?'{'+v.map(literal).join(',')+'}':v.toFixed(4)+'f';}
writeFileSync('moods.h','static const float moodGrid[8][16][143][2][9]='+literal(all)+';\nstatic const float moodRest[8][16][2][9]='+literal(rests)+';\n');
