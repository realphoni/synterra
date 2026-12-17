import fs from 'node:fs';
const SR=44100,D=60,N=SR*D,L=new Float32Array(N),R=new Float32Array(N),tau=2*Math.PI;
let seed=3015;function noise(){seed^=seed<<13;seed^=seed>>>17;seed^=seed<<5;return (seed>>>0)/2147483648-1;}
const hz=n=>440*2**((n-69)/12), beat=.625;
function add(start,dur,pan,amp,sample){let offset=Math.round(start*SR),len=Math.min(Math.round(dur*SR),N-offset);let gl=Math.sqrt((1-pan)*.5)*amp,gr=Math.sqrt((1+pan)*.5)*amp;for(let i=0;i<len;i++){let s=sample(i/SR,i);let j=offset+i;if(j>=0){L[j]+=s*gl;R[j]+=s*gr;}}}
function bell(start,note,amp=.15,pan=0){let f=hz(note);add(start,2.4,pan,amp,t=>{let env=(1-Math.exp(-t*350))*Math.exp(-t*3.2);return env*(Math.sin(tau*f*t+1.1*Math.sin(tau*f*2*t)*Math.exp(-t*5))+.18*Math.sin(tau*f*3*t)*Math.exp(-t*5));});}
function bass(start,note,dur=.44){let f=hz(note);add(start,dur,0,.17,t=>{let env=(1-Math.exp(-t*110))*Math.exp(-t*3)*Math.min(1,(dur-t)*35);return env*(Math.sin(tau*f*t)+.21*Math.sin(tau*f*2*t));});}
function kick(start,a=1){add(start,.42,0,.26*a,t=>(Math.sin(tau*(44*t+4.6*(1-Math.exp(-t*29))))*Math.exp(-t*12)+noise()*.17*Math.exp(-t*250))*(1-Math.exp(-t*1200)));}
function snare(start,a=1){let last=0;add(start,.24,.08,.105*a,t=>{let n=noise(),hi=n-last;last=n;return (hi*.65*Math.exp(-t*28)+Math.sin(tau*177*t)*Math.exp(-t*35))*(1-Math.exp(-t*2000));});}
function hat(start,a=1,open=false){let prev=0;add(start,open?.2:.07,-.2,.032*a,t=>{let n=noise(),h=n-prev;prev=n;return h*Math.exp(-t*(open?24:80));});}
function violin(start,note,dur,amp=.065,pan=0){
  const f=hz(note),vibrato=5.35,depth=f*(2**(7/1200)-1)/vibrato;
  add(start,dur+.22,pan,amp,t=>{
    const attack=1-Math.exp(-t*19),release=Math.min(1,Math.max(0,(dur+.22-t)/.3));
    const vibratoIn=Math.min(1,t/.42),phase=tau*f*t+depth*Math.sin(tau*vibrato*t)*vibratoIn;
    let s=0;
    for(let n=1;n<=12;n++){
      const body=1+.8*Math.exp(-(((f*n-2700)/1100)**2));
      s+=Math.sin(n*phase+.05*n)*body*Math.exp(-f*n/7400)/n**1.05;
    }
    return (s*.52+noise()*.016)*attack*release*(.88+.12*Math.sin(Math.PI*Math.min(1,t/dur)));
  });
}
// Original progression and motif. No recordings, samples or borrowed melody.
const chords=[[54,61,66,69,73],[57,64,68,71,76],[50,57,62,66,69],[52,59,64,68,73]];
for(let bar=0;bar<24;bar++){
  let start=bar*4*beat, notes=chords[Math.floor(bar/2)%4];
  if(bar===23)notes=[54,61,66,69,73];
  for(let k=0;k<notes.length;k++){
    let f=hz(notes[k]),dur=3.5,pan=(k-2)*.28;
    add(start,dur,pan,.035,t=>{let env=Math.min(t/.7,1)*Math.min(1,(dur-t)/1.3);let s=Math.sin(tau*f*t+.22*Math.sin(tau*.3*t))+ .24*Math.sin(tau*f*1.003*t)+.12*Math.sin(tau*f*2*t);return s*env;});
  }
  const active=bar>=2&&bar<22;
  if(active){for(let b=0;b<4;b++){kick(start+b*beat,b%2===0?.85:.44);if(b%2===1)snare(start+b*beat,.75);hat(start+b*beat+.3125,.8,b===3);hat(start+b*beat,.45);}
    if(bar%2===1)kick(start+3.5*beat,.4);
    bass(start,notes[0]-12);bass(start+1.5*beat,notes[0]-12);bass(start+2.5*beat,notes[0]-5,.34);
  }
  const pattern=bar%2?[0,2,4,3,1,3,2,4]:[0,3,2,4,1,2,4,3];
  for(let step=0;step<8;step++){
    if(bar<2 && step%2)continue;if(bar>=22 && step%3)continue;
    let note=notes[pattern[step]]+12+(step===7&&bar%4===3?12:0);
    let gain=(step%2?.071:.10)*(bar<2?.65:bar>21?.7:1);
    bell(start+step*.5*beat,note,gain,Math.sin(step*1.4+bar)*.68);
  }
}
// A distinct rising, breathy transition resolves into the four reveal.
add(41.8,3.8,0,.028,t=>noise()*Math.sin(Math.PI*t/3.8)**2*(.55+.45*Math.sin(tau*(130+t*220)*t)));
for(const [i,n] of [66,73,78,81,85].entries())bell(45+i*.07,n,.12,(i-2)*.2);
// Original eight-bar string theme: repeatable, singable and resolved at reveal.
const hook=[
 [[66,1.5],[69,.5],[68,1],[66,1]],[[73,1.5],[71,.5],[69,1],[64,1]],
 [[64,1],[68,1],[71,1.5],[69,.5]],[[68,2],[64,1],[61,1]],
 [[62,1],[66,1],[69,1.5],[66,.5]],[[64,1],[62,.5],[61,.5],[57,2]],
 [[64,1.5],[68,.5],[71,1],[69,1]],[[68,1],[64,1],[66,2]]
].flat();
for(const origin of [5,25]){let cursor=origin;for(const [note,length]of hook){
  violin(cursor,note,beat*length,.074,-.13);
  violin(cursor+.013,note+.035,beat*length,.030,.35);
  cursor+=beat*length;
}}
for(let bar=10;bar<23;bar++){
  const notes=chords[Math.floor(bar/2)%4],growth=.014+.023*Math.min(1,(bar-10)/8);
  violin(bar*4*beat,notes[2],2.65,growth,-.6);
  violin(bar*4*beat+.025,notes[3],2.65,growth,.62);
}
let finale=45;
for(const[note,length]of [[78,2],[73,1],[69,1],[74,2],[73,2],[71,2],[69,2],[66,6]]){
  violin(finale,note,length*beat,.084,-.06);violin(finale+.018,note+.04,length*beat,.038,.4);finale+=length*beat;
}
// Cross-channel musical echoes, then a soft stereo reverb tail.
for(const [delay,gain] of [[.3125,.16],[.625,.10],[.9375,.065]]){let n=Math.round(delay*SR);for(let i=N-1;i>=n;i--){L[i]+=R[i-n]*gain;R[i]+=L[i-n]*gain;}}
for(const [delay,gain] of [[.071,.10],[.113,.09],[.179,.07]]){let n=Math.round(delay*SR);for(let i=n;i<N;i++){L[i]+=L[i-n]*gain;R[i]+=R[i-n]*gain;}}
let peak=0;for(let i=0;i<N;i++){let t=i/SR,fade=Math.min(1,t/1.2)*Math.min(1,(60-t)/2.8);L[i]=Math.tanh(L[i]*1.3)*fade;R[i]=Math.tanh(R[i]*1.3)*fade;peak=Math.max(peak,Math.abs(L[i]),Math.abs(R[i]));}
let gain=.88/peak;const out=Buffer.alloc(44+N*4);out.write('RIFF');out.writeUInt32LE(out.length-8,4);out.write('WAVEfmt ',8);out.writeUInt32LE(16,16);out.writeUInt16LE(1,20);out.writeUInt16LE(2,22);out.writeUInt32LE(SR,24);out.writeUInt32LE(SR*4,28);out.writeUInt16LE(4,32);out.writeUInt16LE(16,34);out.write('data',36);out.writeUInt32LE(N*4,40);for(let i=0;i<N;i++){out.writeInt16LE(Math.round(L[i]*gain*32767),44+i*4);out.writeInt16LE(Math.round(R[i]*gain*32767),46+i*4);}
fs.writeFileSync(new URL('./amethyst-original.wav',import.meta.url),out);console.log(JSON.stringify({duration:D,sampleRate:SR,channels:2,peakBeforeMaster:peak,title:'Amethyst / First Light — Strings',bpm:96,original:true}));
