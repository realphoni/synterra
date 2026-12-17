export const duration = 60;
export const greetings = [
  ['Welcome', 'English', 2, 'Segoe UI'],
  ['Willkommen', 'Deutsch', 5.1, 'Segoe UI'],
  ['Bienvenue', 'Français', 8.2, 'Segoe UI'],
  ['Benvenuto', 'Italiano', 11.3, 'Segoe UI'],
  ['Bem-vindo', 'Português', 14.4, 'Segoe UI'],
  ['Welkom', 'Nederlands', 17.5, 'Segoe UI'],
  ['Välkommen', 'Svenska', 20.6, 'Segoe UI'],
  ['ようこそ', '日本語', 23.7, 'Yu Gothic'],
  ['환영합니다', '한국어', 26.8, 'Malgun Gothic'],
  ['欢迎', '中文', 29.9, 'Microsoft YaHei'],
  ['أهلاً وسهلاً', 'العربية', 33, 'Segoe UI'],
  ['Добро пожаловать', 'Русский', 36.1, 'Segoe UI'],
  ['Bienvenido', 'Español', 39.2, 'Segoe UI'],
];
const W=1280,H=720, tau=Math.PI*2;
const clamp=(v,a=0,b=1)=>Math.max(a,Math.min(b,v));
const ease=v=>{v=clamp(v);return v*v*(3-2*v);};
function glow(c,x,y,r,color){let g=c.createRadialGradient(x,y,0,x,y,r);g.addColorStop(0,color);g.addColorStop(1,'rgba(0,0,0,0)');c.fillStyle=g;c.fillRect(x-r,y-r,r*2,r*2);}
function bg(c,t,purple=false){
  let g=c.createLinearGradient(0,0,W,H);
  g.addColorStop(0,purple?'#1b082d':'#031728');g.addColorStop(.52,purple?'#160a35':'#0a142a');g.addColorStop(1,purple?'#2d0952':'#180e32');c.fillStyle=g;c.fillRect(0,0,W,H);
  const drift=Math.sin(t*.13);
  glow(c,800+drift*120,300,740,purple?'rgba(130,44,255,.62)':'rgba(57,92,183,.40)');
  glow(c,130,650+Math.cos(t*.17)*100,530,purple?'rgba(167,45,230,.32)':'rgba(21,167,184,.24)');
  glow(c,1040,80,440,purple?'rgba(214,137,255,.19)':'rgba(122,103,238,.28)');
  // Wide translucent sheets drift independently, with narrow specular edges.
  for(let i=0;i<5;i++){
    let d=Math.sin(t*.11+i*.9)*70, y=480+i*32;
    c.beginPath();c.moveTo(-180,y+d);c.bezierCurveTo(340,740-i*70,650,-160+i*95,1440,40+i*90+d);c.lineTo(1440,220+i*70+d);c.bezierCurveTo(650,-40+i*95,330,860-i*70,-180,y+145+d);c.closePath();
    let f=c.createLinearGradient(120,700,1100,0);f.addColorStop(0,purple?'rgba(128,54,232,.015)':'rgba(22,164,203,.015)');f.addColorStop(.5,purple?'rgba(172,113,255,.10)':'rgba(118,186,255,.075)');f.addColorStop(1,'rgba(217,222,255,.015)');c.fillStyle=f;c.fill();
    c.beginPath();c.moveTo(-180,y+d);c.bezierCurveTo(340,740-i*70,650,-160+i*95,1440,40+i*90+d);
    let edge=c.createLinearGradient(100,700,1100,0);edge.addColorStop(0,'rgba(189,211,255,0)');edge.addColorStop(.5,purple?'rgba(214,179,255,.26)':'rgba(147,217,255,.22)');edge.addColorStop(1,'rgba(243,239,255,.02)');c.strokeStyle=edge;c.lineWidth=.85;c.stroke();
  }
  for(let i=0;i<22;i++){
    const x=(i*173.7+t*(3+i%3)*.65)%1500-110, y=70+((i*97.3)%590)+Math.sin(t*.2+i)*20;
    const a=(.16+.1*Math.sin(t*.7+i))*ease(t/3);
    c.fillStyle=`rgba(213,226,255,${a})`;c.beginPath();c.arc(x,y,i%6===0?1.6:.7,0,tau);c.fill();
  }
  let vignette=c.createRadialGradient(W/2,H/2,120,W/2,H/2,800);vignette.addColorStop(0,'rgba(0,0,0,0)');vignette.addColorStop(1,'rgba(0,0,0,.64)');c.fillStyle=vignette;c.fillRect(0,0,W,H);
}
function spaced(c,text,x,y,spacing){let widths=[...text].map(ch=>c.measureText(ch).width),total=widths.reduce((a,b)=>a+b,0)+spacing*(widths.length-1);let cursor=x-total/2;c.textAlign='left';for(let i=0;i<widths.length;i++){c.fillText([...text][i],cursor,y);cursor+=widths[i]+spacing;}c.textAlign='center';}
function welcome(c,t){
  bg(c,t,false);
  let found=greetings.findLast(g=>t>=g[2]-.65);
  if(found){
    const [word,,start,font]=found, local=t-start;
    let enter=ease((local+.65)/.95), fly=ease((local-1.10)/1.20);
    if(word==='Bienvenido')fly=ease((local-2.25)/1.45);
    const alpha=enter*(1-ease((fly-.65)/.35));
    const distance=1900-1000*enter-850*fly;
    const yaw=.32*(1-fly)+Math.sin(start)*.07;
    const perspective=900/Math.max(70,distance);
    let size=word.length>15?61:word.length>10?74:88;
    const family=/[\u0600-\u06ff]/.test(word)?'Segoe UI':font==='Segoe UI'?'Amethyst Welcome':font;
    c.save();c.globalAlpha=alpha;
    c.font=`500 ${size}px "${family}", sans-serif`;c.textAlign='center';c.textBaseline='middle';
    // Project successive font cross sections along the Z axis. Each section
    // is a scaled/sheared plane, revealing actual depth as the text approaches.
    const depth=22;
    for(let d=depth;d>=0;d-=1.4){
      const z=distance+d, scale=900/Math.max(70,z);
      c.save();c.translate(W/2+Math.sin(yaw)*d*scale,H*.48+d*.20*scale);
      c.transform(scale*Math.cos(yaw),-.025*scale,Math.sin(yaw)*scale*.09,scale,0,0);
      c.fillStyle=d>3?'#293254':'#9eabd5';c.fillText(word,0,0);c.restore();
    }
    c.translate(W/2,H*.48);c.transform(perspective*Math.cos(yaw),-.025*perspective,Math.sin(yaw)*perspective*.09,perspective,0,0);
    let ink=c.createLinearGradient(0,-size*.6,0,size*.55);ink.addColorStop(0,'#ffffff');ink.addColorStop(.48,'#ecf3ff');ink.addColorStop(.52,'#b3c4ed');ink.addColorStop(1,'#f3ebff');
    c.fillStyle=ink;c.shadowColor='rgba(135,172,255,.48)';c.shadowBlur=10;c.fillText(word,0,0);c.shadowBlur=0;
    c.lineWidth=.6;c.strokeStyle='rgba(239,246,255,.7)';c.strokeText(word,0,0);c.restore();
  }
  c.save();c.globalAlpha=.5*ease((t-.8)/2)*(1-ease((t-41)/2));c.fillStyle='#b9cced';c.font='500 11px "Amethyst Welcome"';spaced(c,'SYNTERRA',W/2,92,5);c.restore();
}
function numeral(c){
  c.beginPath();
  for(const [i,p]of [[248,0],[380,0],[315,320],[392,320],[370,428],[292,428],[267,550],[129,550],[155,428],[-20,428],[0,320]].entries())i?c.lineTo(...p):c.moveTo(...p);
  c.closePath();c.moveTo(126,320);c.lineTo(182,320);c.lineTo(217,190);c.closePath();
}
function reveal(c,t){
  bg(c,t,true);
  const local=t-43.5, arrive=ease((local+1.6)/1.8);
  let cx=640,cy=315;
  c.save();c.translate(cx,cy);c.rotate(-.16+Math.sin(t*.11)*.02);
  for(let i=0;i<3;i++){
    c.save();c.scale(1,.79+i*.06);c.beginPath();c.ellipse(0,0,460+i*44,280+i*20,0,0,tau);
    c.lineWidth=1+i*.7;c.strokeStyle=`rgba(186,119,255,${(.10-i*.025)*arrive})`;c.shadowColor='#9b44ff';c.shadowBlur=22;c.stroke();c.restore();
  }c.restore();
  glow(c,cx+70,cy+100,350,`rgba(156,58,255,${.22*arrive})`);
  c.save();c.globalAlpha=arrive;c.translate(cx,cy-7);let s=.83+(1-arrive)*.06;c.scale(s,s);c.rotate(-.015+Math.sin(t*.1)*.006);c.translate(-186,-275);
  // One continuous silhouette: no intersecting font component outlines.
  for(let d=22;d>0;d-=1.4){c.save();c.translate(d,d*.6);numeral(c);c.fillStyle=d>10?'#16062b':'#673491';c.fill('evenodd');c.restore();}
  numeral(c);let f=c.createLinearGradient(0,0,390,550);f.addColorStop(0,'#f7eaff');f.addColorStop(.19,'#b89aff');f.addColorStop(.43,'#6b35a9');f.addColorStop(.5,'#c2a8ff');f.addColorStop(.54,'#5e258c');f.addColorStop(1,'#241036');c.fillStyle=f;c.shadowColor='rgba(179,107,255,.7)';c.shadowBlur=28;c.fill('evenodd');c.shadowBlur=0;c.lineJoin='round';c.lineWidth=3.1;c.strokeStyle='#e2d4ff';c.stroke();
  c.save();numeral(c);c.clip('evenodd');let sweep=Math.sin(local*.8)*430;let shine=c.createLinearGradient(-80+sweep,0,460+sweep,550);shine.addColorStop(0,'rgba(255,255,255,0)');shine.addColorStop(.43,'rgba(255,255,255,0)');shine.addColorStop(.5,'rgba(255,255,255,.45)');shine.addColorStop(.57,'rgba(255,255,255,0)');shine.addColorStop(1,'rgba(255,255,255,0)');c.fillStyle=shine;c.fillRect(-60,-40,540,650);c.restore();c.restore();
  c.save();c.globalAlpha=ease((local-3.4)/1.7);c.fillStyle='#f0e8ff';c.font='500 28px "Amethyst Welcome"';spaced(c,'Synterra',640,590,4);c.globalAlpha*=.68;c.font='500 11px "Amethyst Welcome"';spaced(c,'AMETHYST',640,626,5);c.restore();
}
let frontSurface,topSurface;
export function setSurfaces(factory){frontSurface=factory(W,H);topSurface=factory(W,H);}
function boxFace(c,image,kind,angle,zoom){
  const project=(x,v)=>{
    const y=kind==='front'?(v-.5)*H:-H/2,z=kind==='front'?H/2:(v-.5)*H;
    const ry=y*Math.cos(angle)+z*Math.sin(angle),rz=-y*Math.sin(angle)+z*Math.cos(angle);
    const p=(1300-H/2)/(1300-rz)*zoom;return [W/2+x*p,H/2+ry*p];
  };
  for(let i=0;i<100;i++){
    const v0=i/100,v1=(i+1)/100,mid=(v0+v1)/2;
    const a=project(-W/2,v0),b=project(-W/2,v1),left=project(-W/2,mid),right=project(W/2,mid);
    if(b[1]-a[1]<.02)continue;
    c.drawImage(image,0,v0*H,W,(v1-v0)*H,left[0],a[1]-.35,right[0]-left[0],b[1]-a[1]+.7);
  }
  c.beginPath();for(const [i,[x,v]]of [[-W/2,0],[W/2,0],[W/2,1],[-W/2,1]].entries()){const p=project(x,v);i?c.lineTo(...p):c.moveTo(...p);}c.closePath();c.strokeStyle='rgba(202,180,255,.42)';c.lineWidth=1.1;c.stroke();
}
export function draw(c,t){
  c.clearRect(0,0,W,H);c.fillStyle='#000';c.fillRect(0,0,W,H);
  const slide=ease((t-42.6)/2.6);
  if(slide<=0)welcome(c,t);
  else if(slide>=1)reveal(c,t);
  else {
    if(!frontSurface)throw Error('Transition surfaces have not been initialized.');
    welcome(frontSurface.getContext('2d'),t);reveal(topSurface.getContext('2d'),t);
    bg(c,t,true);c.fillStyle='rgba(0,0,0,.62)';c.fillRect(0,0,W,H);
    const zoom=1-.21*Math.sin(Math.PI*slide);
    boxFace(c,frontSurface,'front',slide*Math.PI/2,zoom);
    boxFace(c,topSurface,'top',slide*Math.PI/2,zoom);
  }
  const fadeIn=ease(t/1.6),fadeOut=1-ease((t-57.5)/2.5),opacity=fadeIn*fadeOut;
  if(opacity<1){c.fillStyle=`rgba(0,0,0,${1-opacity})`;c.fillRect(0,0,W,H);}
}
