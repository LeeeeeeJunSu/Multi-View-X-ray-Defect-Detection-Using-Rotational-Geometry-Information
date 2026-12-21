'use strict';
(function(){
const by=id=>document.getElementById(id), X=window.XRAY;
function alertText(s){by('alert').hidden=false;by('alert').textContent=s}
if(!X){alertText('시험 자료를 읽지 못했습니다. ZIP을 모두 푼 뒤 결과 보기 파일을 다시 여세요.');return}
const C=X.cases, names={B1:'기본 M1',B2:'기본 M2',B3:'기본 M3',B4:'기본 M4',S2:'M2 기준 완화',S3:'M3 가중치 이전',I3:'M3 독립 학습',S4:'M4 후보 추가'};
const presets=[
 ['0058',1,'B',0,2,'회전할 때 위치가 바뀌는 같은 기공을 살펴보세요. 네 방법이 모두 이 기공의 중심을 찾았습니다.'],
 ['0006',3,'B',0,1,'가운데 4 mm 기공을 M1만 놓쳤습니다. 주변에 보이는 다른 기공의 정답도 함께 표시했습니다.'],
 ['0058',3,'S',0,1,'M2의 후보 기준을 0.65에서 0.20으로 낮추자 이 기공의 중심을 찾았습니다.'],
 ['0058',0,'I',0,2,'이 시편의 네 기공 중 기본 M3는 한 개, 독립 학습을 거친 M3는 네 개를 모두 찾았습니다.'],
 ['0087',3,'P',0,2,'허용 거리는 1 mm입니다. 가중치를 옮겼을 때는 1.026 mm, 독립 학습에서는 0.990 mm였습니다.'],
 ['0006',0,'I',0,2,'0°에서 겹쳐 보이던 박스가 60°에서는 다른 기공을 따라갑니다. 가운데 기공은 놓쳤습니다.'],
 ['0087',5,'I',0,2,'가장 가까운 중심은 0.540 mm 떨어져 있습니다. 나머지 두 예측은 오검출입니다.'],
 ['0052',3,'I',0,2,'가장 가까운 예측이 허용 거리 1 mm를 벗어났습니다. 미검출과 오검출을 하나씩 셉니다.'],
 ['0093',2,'I',0,2,'예측 중심이 반지름보다 0.210 mm 더 멀어 이 기공과 연결되지 않았습니다.']
];
const options=(id,arr)=>by(id).replaceChildren(...arr.map(([v,n])=>new Option(n,v)));
options('preset',[['','직접 선택'],...presets.map(([v,i],n)=>[n,C[v].gt[i].label])]);
options('sample',Object.keys(C).sort((a,b)=>Number(!!C[b].gt.length)-Number(!!C[a].gt.length)||a.localeCompare(b)).map(v=>[v,C[v].label]));
let angle=0,active=2,loaded='',image,loop=null,serial=0;
const boxes=[];
for(let j=0;j<4;j++){
 const btn=document.createElement('button');btn.type='button';
 btn.innerHTML='<canvas width="640" height="640"></canvas><b></b><strong></strong><span></span>';
 btn.onclick=()=>{active=j;draw()};
 boxes.push(btn);by('crops').append(btn)
}
function codes(){
 const r=by('ref').value,m=by('mode').value;
 const p={B:['B1','B2','B3','B4'],S:['B1','S2','S3','S4'],I:['B1','S2','I3','S4'],P:['B3','S3','I3','S4']};
 return m==='R'?['AB3','GB3','AI3','GI3']:p[m].map(s=>r+s)
}
function name(c){return by('mode').value==='R'?(c[0]==='A'?'각도별 ':'공유 ')+(c[1]==='B'?'기본 M3':'독립 M3'):names[c.slice(1)]}
function trace(ctx,polys,x,y,s,z,dashed){
 ctx.beginPath();
 for(const item of polys)for(const loop of item){
  loop.forEach(([a,b],i)=>{const u=(a-x)*s,v=(b-y)*s;if(!i)ctx.moveTo(u,v);else ctx.lineTo(u,v)});
  ctx.closePath()
 }
 ctx.lineCap='butt';ctx.lineJoin='round';
 ctx.setLineDash(dashed?[z*2.8,z*1.8]:[]);
 ctx.strokeStyle='rgba(8,20,27,.92)';ctx.lineWidth=z*1.62;ctx.stroke();
 ctx.strokeStyle=dashed?'#42f6e0':'#ffda54';ctx.lineWidth=z;ctx.stroke();ctx.setLineDash([])
}
function paint(canvas,v,code,x,y,w,marked){
 const ctx=canvas.getContext('2d'),n=canvas.width,s=n/w,layer=+by('display').value;
 ctx.imageSmoothingEnabled=false;
 ctx.drawImage(image,(angle%6)*256+x,Math.floor(angle/6)*256+y,w,w,0,0,n,n);
 if(layer&1)trace(ctx,v.truth[angle],x,y,s,w===256?5.1:7.2,false);
 if(layer&2)trace(ctx,v.out[code].projected[angle],x,y,s,w===256?5.1:7.2,true);
 if(marked){
  ctx.lineWidth=6;ctx.strokeStyle='#111b';ctx.strokeRect(marked[0]*s,marked[1]*s,40*s,40*s);
  ctx.lineWidth=3;ctx.strokeStyle='white';ctx.strokeRect(marked[0]*s,marked[1]*s,40*s,40*s);
 }
}
function draw(){
 let uid=by('sample').value,v=C[uid],i=+by('pore').value,target=v.gt[i],cc=codes(),sel=cc[active],raw=v.out[sel];
 if(loaded!==uid)return;
 let x=0,y=0,w=256;
 if(target){
  const [x1,y1,x2,y2]=target.bounds[angle],center=(a,b)=>Math.max(0,Math.min(216,Math.floor((a+b-40)/2)));
  x=center(x1,x2);y=center(y1,y2);w=40;
 }
 by('distance').textContent=target?'지름 '+target.mm+' mm의 허용 거리 '+target.mm/2+' mm. 검출은 연결된 예측까지, 미검출은 가장 가까운 예측까지의 3차원 거리입니다.':'정상 시편에는 거리를 잴 정답 기공이 없습니다.';
 by('degree').textContent=angle*20+'°';by('angle').value=angle;
 by('fullMethod').textContent=name(sel);
 by('summary').textContent=v.gt.length?'시편 내 중심 검출 '+raw.centers[0]+'/'+v.gt.length+'개, 오검출 '+raw.centers[1]+'개':(raw.visible?'기공으로 잘못 판정':'정상 판정, 예측 없음');
 by('cropLabel').textContent=target?'같은 위치 확대':'시편 전체 비교';
 paint(by('full'),v,sel,0,0,256,target&&[x,y]);
 let idx=by('preset').value;
 const original=idx!==''&&presets[+idx][2]===by('mode').value&&by('ref').value==='A';
 by('headline').textContent=original?target.label:v.label+(target?'  /  '+target.mm+' mm 기공':'');
 by('why').textContent=original?presets[+idx][5]:target?'시편 전체에서 흰 사각형을 확대한 모습입니다. 확대 영역에 걸친 다른 기공도 함께 표시합니다.':'정상 시편에는 정답 기공이 없습니다. 예측이 하나라도 있으면 불량으로 분류합니다.';
 cc.forEach((c,j)=>{
  const data=v.out[c],box=boxes[j],matched=data.pairs[i],r=box.children;
  const ishit=target?!!matched:!data.visible;
  paint(r[0],v,c,x,y,w,false);r[1].textContent=name(c);
  box.setAttribute('aria-pressed',j===active?'true':'false');
  const hd=target?(matched?'검출':'미검출'):(data.visible?'불량 오판':'정상');
  r[2].textContent=hd;r[2].className=ishit?'':'miss';
  const dists=target?data.objects.map(obj=>Math.hypot(...obj.xyz.map((a,j)=>a-target.xyz[j]))):[];
  const description=matched?'중심 거리 '+matched[1].toFixed(3)+' mm':dists.length?'최단 거리 '+Math.min(...dists).toFixed(3)+' mm':(data.objects.length?'예측 '+data.objects.length+'개':'시편 전체 예측 없음');
  r[3].textContent=description;
  box.setAttribute('aria-label',name(c)+'의 전체 영상 보기. '+hd+'. '+description)
 });
 let kind=by('mode').value;by('ref').disabled=kind==='R';
 by('context').textContent=kind==='R'?'각도마다 정상 기준을 따로 구한 경우와 60° 간격의 여섯 방향씩 묶어 구한 경우를 비교합니다. 모두 18장을 씁니다.':kind==='P'?'M3는 박스, M4는 박스 안에서 추정한 기공 영역을 보여 줍니다. 가중치 이전에는 M4의 분류와 박스 보정 가중치만 사용했습니다.':kind==='B'?'M1은 이상 반응, M2는 분할 확률을 모읍니다. M3와 M4는 영상 특징을 먼저 결합해 각각 박스와 기공 영역을 예측합니다.':'M1은 기본 결과입니다. M2는 같은 확률값에 낮은 후보 기준을 적용하고, M3와 M4는 기본 예측에 작은 후보를 추가했습니다.';
}
function setPore(i=0){
 const g=C[by('sample').value].gt;
 options('pore',g.length?g.map((x,k)=>[k,'기공 '+(k+1)+'  ('+x.mm+' mm)']):[[0,'기공 없음']]);
 by('pore').disabled=!g.length;by('pore').value=i
}
function load(){
 const uid=by('sample').value;
 if(loaded===uid){draw();return}
 const im=new Image(),n=++serial;
 loaded='';by('work').style.opacity='.4';by('alert').hidden=true;
 im.onload=()=>{if(n!==serial)return;loaded=uid;image=im;by('work').style.opacity='1';draw()};
 im.onerror=()=>{if(n===serial){by('work').style.opacity='0';alertText('영상을 찾을 수 없습니다. ZIP을 모두 풀고 같은 폴더에서 다시 여세요.')}};
 im.src='viewer/images/'+uid+'.png'
}
function step(n){angle=(n+18)%18;draw()}
function pause(){clearInterval(loop);loop=null;by('play').textContent='회전 재생';by('play').setAttribute('aria-pressed','false')}
function preset(){
 const key=by('preset').value;if(key===''){draw();return}
 pause();const [v,i,m,a,sel]=presets[+key];by('sample').value=v;by('ref').value='A';by('mode').value=m;
 setPore(i);angle=a;active=sel;load()
}
by('preset').onchange=preset;
by('sample').onchange=()=>{pause();setPore();by('preset').value='';angle=0;load()};
by('pore').onchange=()=>{by('preset').value='';draw()};
by('mode').onchange=by('ref').onchange=()=>{if(by('mode').value==='R')by('ref').value='A';draw()};
by('display').onchange=draw;
by('play').onclick=()=>{if(loop){pause()}else{loop=setInterval(()=>step(angle+1),700);by('play').textContent='일시 정지';by('play').setAttribute('aria-pressed','true')}};
by('prev').onclick=()=>{pause();step(angle-1)};by('next').onclick=()=>{pause();step(angle+1)};
by('zero').onclick=()=>{pause();step(0)};
by('angle').oninput=()=>{pause();step(+by('angle').value)};
document.addEventListener('keydown',e=>{if(by('exam').hidden||e.target.matches('select,input')||e.altKey||e.ctrlKey||e.metaKey)return;
 if(e.key==='ArrowLeft'||e.key==='ArrowRight'){e.preventDefault();pause();step(angle+(e.key==='ArrowRight'?1:-1))}});
function scores(){
 const test=by('split').value==='test',matrix=test?X.scores:X.val,totals=test?[52,18,22,12]:[61,20,27,14],t=by('resultsTable');
 t.replaceChildren();
 const header=t.createTHead().insertRow();
 for(const s of ['정상 기준','방식',test?'시편 정답':'균형 정확도','중심 검출','2 mm','4 mm','6 mm','미검출','오검출','중심 F1','윤곽 F1','박스 F1']){
  const h=document.createElement('th');h.textContent=s;h.scope='col';header.append(h)
 }
 const tb=t.createTBody();
 by('scoreInfo').textContent='기공 '+totals[0]+'개, 정답 투영 '+(totals[0]*18).toLocaleString('ko-KR')+'개. '+(test?'시편 정답 수와 기공 중심 검출 수는 별개입니다.':'균형 정확도는 정상과 불량 각각의 정답률을 평균한 값입니다.');
 for(const c of Object.keys(X.scores)){
  const r=matrix[c],box=c[2]==='3',tr=tb.insertRow(),f=r.proj_f1.toFixed(3);if(c==='GB1')tr.className='group';
  const cells=[c[0]==='A'?'각도별':'60° 간격 공유',names[c.slice(1)],test?r.correct+'/20':(r.volume_ba*100).toFixed(0)+'%',r.center[0]+'/'+totals[0],...r.by_mm.map((n,i)=>n+'/'+totals[i+1]),r.center[2],r.center[1],r.center_f1.toFixed(3),box?'—':f,box?f:'—'];
  cells.forEach((a,i)=>{const cell=tr.insertCell();cell.textContent=a;if(c==='AI3'&&i===9||c==='AB2'&&i===10)cell.className='pick'})
 }
}
function switchpage(results){pause();by('exam').hidden=results;by('results').hidden=!results;by('showCases').setAttribute('aria-pressed',String(!results));by('showScores').setAttribute('aria-pressed',String(results));if(results)scores()}
by('showScores').onclick=()=>switchpage(true);by('showCases').onclick=()=>switchpage(false);by('split').onchange=scores;
document.addEventListener('visibilitychange',()=>{if(document.hidden)pause()});
by('preset').value='3';preset();
})();