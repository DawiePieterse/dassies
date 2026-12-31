// Renders the 3D dassie (rock hyrax) to raw RGBA frames. Side view, facing right.
// x = forward, y = up, z = towards the viewer. 4 model units = 1 game pixel.
#include "core.h"
struct Hit{float d=1e9;int m=0;void add(float v,int k){if(v<d){d=v;m=k;}}};
enum{FUR,CREAM,EARIN,NOSE,EYEB,GLINT,PAW,BROW};
// w = feet given in world space (true) or relative to the hips; yaw turns the whole animal; ht turns the head on the neck
struct Pose3{float lx[4],ly[4],lz[4];float bob,tilt,ear,hy,ox,yaw,ht;bool w;};
enum{WALK,FALL,DIG,BASH,BUILD,CLIMB,BLOCK};
static Pose3 pose(int anim,int f,int n){Pose3 p{};float t=2*(float)M_PI*f/n;for(int i=0;i<4;i++)p.lz[i]=(i&1)?-5.4f:5.4f;// 0 front near, 1 front far, 2 back near, 3 back far
 auto foot=[&](int i,float x,float y,float z){p.lx[i]=x;p.ly[i]=y;p.lz[i]=z;};
 if(anim==WALK||anim==FALL)for(int i=0;i<4;i++){bool diag=(i==0||i==3);float a=t+(diag?0:(float)M_PI);
  if(anim==WALK){p.lx[i]=cosf(a)*6.2f;p.ly[i]=max(0.f,-sinf(a))*4.2f;}else{p.lx[i]=(i<2?7.5f:-7.f)+sinf(a)*3.5f;p.ly[i]=3.f+cosf(a)*2.4f;}}
 if(anim==WALK){p.bob=fabsf(sinf(t))*1.1f;p.tilt=sinf(2*t)*.02f;p.ear=sinf(2*t)*.5f;p.hy=sinf(2*t+.8f)*.5f;}
 if(anim==FALL){p.bob=1.5f;p.tilt=.10f+sinf(t)*.05f;p.ear=2.2f;p.hy=1.2f;}
 if(anim>=DIG)p.w=true;
 if(anim==DIG){p.tilt=-.42f+sinf(2*t)*.03f;p.bob=.5f+sinf(2*t)*.6f;p.ht=.12f;for(int i=0;i<2;i++){float a=t+i*(float)M_PI;foot(i,12+cosf(a)*6.5f,1.6f+max(0.f,sinf(a))*6,i?-5.f:5.f);}foot(2,-9,1.9f,6);foot(3,-9,1.9f,-6);p.ear=sinf(2*t)*.5f;}
 if(anim==BASH){p.tilt=.30f;p.ht=-.25f;p.bob=1;p.ox=-3+sinf(2*t)*.8f;for(int i=0;i<2;i++){float a=t+i*(float)M_PI;foot(i,21+cosf(a)*7.5f,14+sinf(a)*3,i?-7.f:8.f);}foot(2,-13,1.9f,6);foot(3,-7,1.9f,-6);}
 if(anim==BUILD){p.tilt=.22f+sinf(t)*.05f;p.ht=-.3f;p.bob=.8f;p.ox=-3;for(int i=0;i<2;i++)foot(i,21,10.5f+sinf(t)*2,i?-4.5f:6.f);foot(2,-12,1.9f,6);foot(3,-8,1.9f,-6);}
 if(anim==CLIMB){p.tilt=1.22f;p.ht=-.75f;p.ox=-11;p.bob=4+sinf(2*t)*.5f;for(int i=0;i<4;i++){bool d=(i==0||i==3);float a=t+(d?0:(float)M_PI);foot(i,2.2f-max(0.f,-sinf(a))*2.6f,(i<2?30.f:9.f)+cosf(a)*4.5f,(i&1)?-5.4f:5.4f);}}
 if(anim==BLOCK){p.yaw=-1.02f;p.tilt=1.0f;p.ht=-1.0f;p.ox=-2;p.bob=1.2f+sinf(t)*.35f;for(int i=0;i<2;i++)foot(i,9,20+sinf(t)*1.0f,i?-14.f:14.f);foot(2,3,1.9f,7);foot(3,3,1.9f,-7);p.ear=sinf(t)*.3f;}
 return p;}
static Pose3 G3;
static V tiltz(V p,V c,float a){V q=p-c;float s=sinf(a),k=cosf(a);return{q.x*k+q.y*s+c.x,-q.x*s+q.y*k+c.y,p.z};}
static V body(V p){V q=G3.yaw!=0?rotY(p,G3.yaw):p;return tiltz(q-V{G3.ox,G3.bob,0},{0,15,0},G3.tilt);}
static V headq(V q){return G3.ht!=0?tiltz(q,{9,17,0},G3.ht):q;}
static Hit scene(V p){Hit h;const Pose3&P=G3;V q=body(p),k0=headq(q);
 float b=elp(q,{-5,14.8f,0},{13.5f,10.6f,10.6f});b=smin(b,elp(q,{5,14.6f,0},{10,9.4f,9.2f}),6);b=smin(b,sph(q,{-13,12.5f,0},7.2f),5);
 V H={15,19.5f+P.hy,0};b=smin(b,elp(k0,H,{9.6f,8.6f,8.8f}),4.5f);b=smin(b,elp(k0,H+V{8.2f,-2.6f,0},{5.6f,4.6f,5.4f}),3.5f);
 for(int s=-1;s<=1;s+=2)b=smin(b,sph(k0,H+V{4.8f,-3.4f,s*5.2f},3.6f),2.5f);// cheeks
 for(int i=0;i<4;i++){bool f=i<2;float z=(i&1)?-5.4f:5.4f;V hip={f?7.f:-9.5f,11,z},ft={hip.x+P.lx[i]+(f?.5f:0),1.9f+P.ly[i],z};if(P.w)ft=tiltz(V{P.lx[i],P.ly[i],P.lz[i]}-V{P.ox,P.bob,0},{0,15,0},P.tilt);V k=(hip+ft)*.5f+V{f?-1.2f:1.8f,0,0};
  float l=min(cone(q,hip,k,f?4.f:5.4f,3.1f),cone(q,k,{ft.x,ft.y+P.bob*-.0f,ft.z},3.1f,2.3f));b=smin(b,l,2.2f);
  h.add(elp(q,ft+V{1.3f,-.1f,0},{3.4f,1.9f,2.6f}),PAW);}
 h.add(b,FUR);
 for(int s=-1;s<=1;s+=2){V e=H+V{-3.8f,8.f+P.ear*.4f,s*5.4f};V n=norm({.62f,.1f,s*.55f});h.add(disc(k0,e,n,3.1f,.55f),FUR);h.add(disc(k0,e+n*.75f,n,2.f,.25f),EARIN);
  V y=H+V{4.9f,1.7f,s*7.05f};h.add(sph(k0,y,2.25f),EYEB);h.add(sph(k0,y+V{.75f,1.05f,s*1.75f},.72f),GLINT);h.add(elp(k0,H+V{3.4f,5.0f,s*5.9f},{2.2f,.95f,1.5f}),BROW);}
 h.add(elp(k0,H+V{13.4f,-1.2f,0},{1.5f,1.35f,2.1f}),NOSE);
 for(int s=-1;s<=1;s+=2)h.add(cap(k0,H+V{12.2f,-4.6f,s*1.2f},H+V{8.6f,-5.2f,s*4.6f},.42f),NOSE);
 return h;}
static V hx(int c){auto f=[](int v){return powf(v/255.f,2.2f);};return{f((c>>16)&255),f((c>>8)&255),f(c&255)};}
static V alb(int m,V p,V n){switch(m){
 case FUR:{float g=ns({p.x*.55f,p.y*1.5f,p.z*1.5f}),a=ns(p*.22f);V k=mix(hx(0x67452a),hx(0xa3754a),g*.6f+a*.4f);
  k=mix(k,hx(0x4a301d),ss(17,26,p.y)*(p.x<8?.55f:.15f));                     // darker back
  float belly=ss(.0f,-.65f,n.y)*ss(14,9,p.y)*ss(3.5f,6,p.y)*(p.x<14?1:0);k=mix(k,hx(0xecd9b6),belly*.9f);
  float mz=ss(21,25.5f,p.x)*ss(19.5f,16.5f,p.y)*ss(6.2f,4.6f,fabsf(p.z));return mix(k,hx(0xe6cfa8),mz*.85f);}
 case CREAM:case BROW:return hx(0xd9bd92);case EARIN:return hx(0xc98a78);case NOSE:return hx(0x2a1812);case EYEB:return hx(0x120a07);case GLINT:return{1.6f,1.6f,1.6f};case PAW:return hx(0x4a3222);}return{1,0,1};}
int main(){const int S=8,W=15*S,H=14*S,OX=7*S,OY=12*S,AA=4;const float YAW=.42f,PIT=.17f,SC=S/4.f;
 V fw=norm({-sinf(YAW)*cosf(PIT),-sinf(PIT),-cosf(YAW)*cosf(PIT)});V rt=norm(cross(fw,{0,1,0}));V up=cross(rt,fw);
 V L1=norm(rt*.12f+up*1.f-fw*.75f);FILE*o=fopen("dassie.raw","wb");
 struct{int a,n;}A[7]={{WALK,8},{FALL,6},{DIG,6},{BASH,6},{BUILD,4},{CLIMB,6},{BLOCK,4}};int base=0;
 for(auto&an:A){for(int f=0;f<an.n;f++){G3=pose(an.a,f,an.n);std::vector<unsigned char>px(W*H*4,0);
  #pragma omp parallel for schedule(dynamic,2)
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){V c={0,0,0};int al=0;for(int i=0;i<AA*AA;i++){float sx=(x+(i%AA+.5f)/AA-OX)/SC,sy=(OY-(y+(i/AA+.5f)/AA))/SC;
    V r0=rt*sx+up*sy-fw*70.f;float t=20;int m=-1;for(int k=0;k<120&&t<130;k++){Hit h=scene(r0+fw*t);if(h.d<.03f){m=h.m;break;}t+=max(h.d*.85f,.03f);}if(m<0)continue;
    V p=r0+fw*t;const float e=.06f;auto D=[&](V q){return scene(q).d;};V n=norm({D(p+V{e,0,0})-D(p-V{e,0,0}),D(p+V{0,e,0})-D(p-V{0,e,0}),D(p+V{0,0,e})-D(p-V{0,0,e})});
    if(m==FUR){auto B=[&](V q){return ns({q.x*.7f,q.y*1.9f,q.z*1.9f});};float b0=B(p),g=.2f;V gr={(B(p+V{g,0,0})-b0)/g,(B(p+V{0,g,0})-b0)/g,(B(p+V{0,0,g})-b0)/g};n=norm(n-gr*.22f);}
    float sh=1,st=.8f;for(int k=0;k<26&&st<45;k++){float d=scene(p+n*.3f+L1*st).d;if(d<.02f){sh=.25f;break;}sh=min(sh,6*d/st);st+=cl(d,.5f,5);}sh=max(sh,.25f);
    float ao=1;for(int k=1;k<=3;k++)ao-=max(0.f,k*1.4f-scene(p+n*(k*1.4f)).d)*.13f/k;ao=cl(ao,.35f,1);
    float dl=max(0.f,dot(n,L1)*.85f+.15f);float rim=powf(1-cl(-dot(n,fw)),3)*max(0.f,n.y);
    V lq=body(p),ln=norm(body(p+n)-lq);if(len(headq(lq)-V{17,18.5f,0})<11){V z=headq(lq);ln=norm(headq(body(p+n))-z);lq=z;}V a=alb(m,lq,ln);V li=V{1.f,.94f,.82f}*(dl*sh*1.75f)+V{.62f,.70f,.85f}*((.5f+.5f*n.y)*ao*.62f)+V{.75f,.55f,.38f}*((.5f-.5f*n.y)*ao*.42f)+V{1,.95f,.85f}*(rim*.7f);
    if(m==GLINT)li={1,1,1};V q=a*li;if(m==NOSE||m==EYEB){float s=powf(max(0.f,dot(n,norm(L1-fw))),40);q=q+V{s,s,s}*.7f;}
    auto tm=[](float v){return powf(cl(v*(1+v*.1f)/(1+v*.35f)*1.12f),1/2.2f);};c=c+V{tm(q.x),tm(q.y),tm(q.z)};al++;}
   if(al){unsigned char*q=&px[(y*W+x)*4];c=c*(1.f/al);q[0]=cl(c.x)*255;q[1]=cl(c.y)*255;q[2]=cl(c.z)*255;q[3]=al*255/(AA*AA);}}
  fwrite(px.data(),1,px.size(),o);
  if(f==0){float a=-G3.tilt-G3.ht;V c=tiltz(V{11.5f,28.2f,0},{9,17,0},-G3.ht);c=tiltz(c,{0,15,0},-G3.tilt)+V{G3.ox,G3.bob,0};if(G3.yaw!=0)c=rotY(c,-G3.yaw);printf("frames %d-%d  hat at %.1f, %.1f px, turned %.2f\n",base,base+an.n-1,dot(c,rt)/4,-dot(c,up)/4,a);}}
  base+=an.n;}
 fclose(o);}
