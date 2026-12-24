import { BotEngine } from '../src/engine/engine.ts';
import { STATES } from '../src/engine/states.ts';
import { SHAPES } from '../src/engine/skins.ts';
import { NOTIF_BLUE } from '../src/engine/decor.ts';
import { createWriteStream, writeFileSync } from 'node:fs';
const W=144, VB=158, R=100, ink='#111a27', paper='#f4f8ff';
const rows=createWriteStream('frames.ndjson');
let index=0;
function svg(f){
 const dots=f.dots.map(d=>d.d?`<path d="${d.d}" fill="${d.color??ink}" opacity="${d.opacity}" transform="translate(${d.x} ${d.y}) rotate(${d.rot??0}) scale(${R})"/>`:`<circle cx="${d.x}" cy="${d.y}" r="${d.r}" fill="${d.color??ink}" opacity="${d.opacity}"/>`).join('');
 const arcs=f.arcs;
 const arc=(a,key,i)=>`<path d="${a[key]}" fill="none" stroke-linecap="round" stroke="url(#a${i})" stroke-width="${a.width}" opacity="${a.opacity}"/>`;
 const defs=arcs.map((a,i)=>`<linearGradient id="a${i}" gradientUnits="userSpaceOnUse" x1="${a.grad.x1}" y1="${a.grad.y1}" x2="${a.grad.x2}" y2="${a.grad.y2}">${a.grad.stops.map((s,j)=>`<stop offset="${j/(a.grad.stops.length-1)}" stop-color="${s}"/>`).join('')}</linearGradient>`).join('');
 const eyes=f.eyes.map(e=>`<path d="${e.d}" transform="${e.matrix}" fill="${paper}" opacity="${e.alpha}"/>`).join('');
 const notch=f.notch?`<circle cx="${f.notch.x}" cy="${f.notch.y}" r="${f.notch.r}" fill="#000"/>`:'';
 const notif=f.notif?`<circle cx="${f.notif.x}" cy="${f.notif.y}" r="${f.notif.r}" fill="${NOTIF_BLUE}"/>`:'';
 const notchMask=f.notch?`<mask id="cut" maskUnits="userSpaceOnUse" x="-158" y="-158" width="316" height="316"><rect x="-158" y="-158" width="316" height="316" fill="#fff"/>${notch}</mask>`:'';
 return `<svg xmlns="http://www.w3.org/2000/svg" width="${W}" height="${W}" viewBox="-158 -158 316 316"><defs><clipPath id="bodyClip"><path d="${f.bodyPath}"/></clipPath>${notchMask}${defs}</defs>${arcs.map((a,i)=>arc(a,'back',i)).join('')}${f.dotsBehind?dots:''}<g opacity="${f.bodyAlpha}" ${f.notch?'mask="url(#cut)"':''}><path d="${f.bodyPath}" fill="${ink}"/><g clip-path="url(#bodyClip)">${eyes}</g></g>${!f.dotsBehind?dots:''}${notif}${arcs.map((a,i)=>arc(a,'front',i)).join('')}</svg>`;
}
function add(frame,tag){rows.write(JSON.stringify({i:index++,tag,svg:svg(frame)})+'\n');}
const dims={w:W,cols:13,rows:11,blink:3};
const matrices=[];
for(let y=0;y<dims.rows;y++) for(let x=0;x<dims.cols;x++){
 const engine=new BotEngine(R,'idle');
 engine.setLook({yaw:(x-6)*8,pitch:(5-y)*7,mix:1,spin:0,wander:0},-1,0.15);
 const f=engine.sample(.8);
 if(f.eyes.length!==2)throw new Error("missing gaze eye");
 matrices.push(f.eyes.map(e=>[...e.matrix.match(/-?\d+(?:\.\d+)?/g).map(Number),e.alpha]));
}
writeFileSync('gaze.json',JSON.stringify(matrices));
writeFileSync('gaze.h','static const float gaze[143][2][7]={'+matrices.map(pair=>'{'+pair.map(e=>'{'+e.map(n=>Number(n).toFixed(5)+'f').join(',')+'}').join(',')+'}').join(',')+'};\n');
const base=new BotEngine(R,'idle').sample(.8);base.eyes=[];add(base,'base-body');
const reactions=[];
for(const state of STATES.filter(s=>s.id!=='idle'&&s.id!=='swirl')){
 const e=new BotEngine(R,'idle'), start=index, hold=Math.max(state.duration,state.minDuration??0);
 const fr=60;const total=hold+0.58;
 e.setState(state.id,0);
 for(let k=0;k<Math.ceil(total*fr);k++){
  const t=k/fr;if(k===Math.ceil(hold*fr))e.setState('idle',t);
  add(e.sample(t),state.id);
 }
 reactions.push({name:state.id,start,count:index-start});
}
const shapes=[];
for(let i=0;i<SHAPES.length;i++){const e=new BotEngine(R,'idle',SHAPES[i].radii);const start=index;const f=e.sample(.8);f.eyes=[];add(f,SHAPES[i].id);shapes.push({name:SHAPES[i].id,start,count:1});}
const transitions=[];
for(let i=0;i<SHAPES.length;i++){const row=[];for(let j=0;j<SHAPES.length;j++){
 if(i===j){row.push(shapes[i].start);continue;}
 const e=new BotEngine(R,'idle',SHAPES[i].radii);const start=index;e.setShape(SHAPES[j].radii,0);for(let k=0;k<=27;k++){const f=e.sample(k/60);f.eyes=[];add(f,SHAPES[i].id+'-to-'+SHAPES[j].id);}
 row.push(start);
}transitions.push(row);}
rows.end();writeFileSync('meta.json',JSON.stringify({...dims,frames:index,reactions,shapes,transitions},null,2));console.log(index,'frames generated from upstream engine',reactions.length,'reactions');
