// Renders the 3D dassie (rock hyrax) to raw RGBA frames. Side view, facing right.
// x = forward, y = up, z = towards the viewer. 4 model units = 1 game pixel.
#include "core.h"
struct Hit{float d=1e9;int m=0;void add(float v,int k){if(v<d){d=v;m=k;}}};
enum{FUR,CREAM,EARIN,NOSE,EYEB,GLINT,PAW,BROW};
struct Pose3{float lx[4],ly[4];float bob,tilt,ear,hy;};
static Pose3 pose(int anim,int f,int n){Pose3 p{};float t=2*(float)M_PI*f/n;
 for(int i=0;i<4;i++){bool diag=(i==0||i==3);float a=t+(diag?0:(float)M_PI);// 0 front near, 1 front far, 2 back near, 3 back far
  if(anim==0){p.lx[i]=cosf(a)*6.2f;p.ly[i]=max(0.f,-sinf(a))*4.2f;}
  else{p.lx[i]=(i<2?7.5f:-7.f)+sinf(a)*3.5f;p.ly[i]=3.f+cosf(a)*2.4f;}}
 if(anim==0){p.bob=fabsf(sinf(t))*1.1f;p.tilt=sinf(2*t)*.02f;p.ear=sinf(2*t)*.5f;p.hy=sinf(2*t+.8f)*.5f;}
 else{p.bob=1.5f;p.tilt=.10f+sinf(t)*.05f;p.ear=2.2f;p.hy=1.2f;}
 return p;}
static Pose3 G3;
static V tiltz(V p,V c,float a){V q=p-c;float s=sinf(a),k=cosf(a);return{q.x*k+q.y*s+c.x,-q.x*s+q.y*k+c.y,p.z};}
static Hit scene(V p){Hit h;const Pose3&P=G3;V q=tiltz(p-V{0,P.bob,0},{0,15,0},P.tilt);
 float b=elp(q,{-5,14.8f,0},{13.5f,10.6f,10.6f});b=smin(b,elp(q,{5,14.6f,0},{10,9.4f,9.2f}),6);b=smin(b,sph(q,{-13,12.5f,0},7.2f),5);
 V H={15,19.5f+P.hy,0};b=smin(b,elp(q,H,{9.6f,8.6f,8.8f}),4.5f);b=smin(b,elp(q,H+V{8.2f,-2.6f,0},{5.6f,4.6f,5.4f}),3.5f);
 for(int s=-1;s<=1;s+=2)b=smin(b,sph(q,H+V{4.8f,-3.4f,s*5.2f},3.6f),2.5f);// cheeks
 for(int i=0;i<4;i++){bool f=i<2;float z=(i&1)?-5.4f:5.4f;V hip={f?7.f:-9.5f,11,z},ft={hip.x+P.lx[i]+(f?.5f:0),1.9f+P.ly[i],z};V k=(hip+ft)*.5f+V{f?-1.2f:1.8f,0,0};
  float l=min(cone(q,hip,k,f?4.f:5.4f,3.1f),cone(q,k,{ft.x,ft.y+P.bob*-.0f,ft.z},3.1f,2.3f));b=smin(b,l,2.2f);
  h.add(elp(q,ft+V{1.3f,-.1f,0},{3.4f,1.9f,2.6f}),PAW);}
 h.add(b,FUR);
 for(int s=-1;s<=1;s+=2){V e=H+V{-3.8f,8.f+P.ear*.4f,s*5.4f};V n=norm({.62f,.1f,s*.55f});h.add(disc(q,e,n,3.1f,.55f),FUR);h.add(disc(q,e+n*.75f,n,2.f,.25f),EARIN);
  V y=H+V{4.9f,1.7f,s*7.05f};h.add(sph(q,y,2.25f),EYEB);h.add(sph(q,y+V{.75f,1.05f,s*1.75f},.72f),GLINT);h.add(elp(q,H+V{3.4f,5.0f,s*5.9f},{2.2f,.95f,1.5f}),BROW);}
 h.add(elp(q,H+V{13.4f,-1.2f,0},{1.5f,1.35f,2.1f}),NOSE);
 for(int s=-1;s<=1;s+=2)h.add(cap(q,H+V{12.2f,-4.6f,s*1.2f},H+V{8.6f,-5.2f,s*4.6f},.42f),NOSE);
 return h;}
static V hx(int c){auto f=[](int v){return powf(v/255.f,2.2f);};return{f((c>>16)&255),f((c>>8)&255),f(c&255)};}
static V alb(int m,V p,V n){switch(m){
 case FUR:{float g=ns({p.x*.55f,p.y*1.5f,p.z*1.5f}),a=ns(p*.22f);V k=mix(hx(0x67452a),hx(0xa3754a),g*.6f+a*.4f);
  k=mix(k,hx(0x4a301d),ss(17,26,p.y)*(p.x<8?.55f:.15f));                     // darker back
  float belly=ss(.0f,-.65f,n.y)*ss(14,9,p.y)*ss(3.5f,6,p.y)*(p.x<14?1:0);k=mix(k,hx(0xecd9b6),belly*.9f);
  float mz=ss(21,25.5f,p.x)*ss(19.5f,16.5f,p.y);return mix(k,hx(0xe6cfa8),mz*.85f);}
 case CREAM:case BROW:return hx(0xd9bd92);case EARIN:return hx(0xc98a78);case NOSE:return hx(0x2a1812);case EYEB:return hx(0x120a07);case GLINT:return{1.6f,1.6f,1.6f};case PAW:return hx(0x4a3222);}return{1,0,1};}
int main(){const int S=8,W=15*S,H=13*S,OX=7*S,OY=11*S,AA=4;const float YAW=.42f,PIT=.17f,SC=S/4.f;
 V fw=norm({-sinf(YAW)*cosf(PIT),-sinf(PIT),-cosf(YAW)*cosf(PIT)});V rt=norm(cross(fw,{0,1,0}));V up=cross(rt,fw);
 V L1=norm(rt*.12f+up*1.f-fw*.75f);FILE*o=fopen("dassie.raw","wb");
 struct{int a,n;}A[2]={{0,8},{1,6}};
 for(auto&an:A)for(int f=0;f<an.n;f++){G3=pose(an.a,f,an.n);std::vector<unsigned char>px(W*H*4,0);
  #pragma omp parallel for schedule(dynamic,2)
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){V c={0,0,0};int al=0;for(int i=0;i<AA*AA;i++){float sx=(x+(i%AA+.5f)/AA-OX)/SC,sy=(OY-(y+(i/AA+.5f)/AA))/SC;
    V r0=rt*sx+up*sy-fw*70.f;float t=20;int m=-1;for(int k=0;k<120&&t<130;k++){Hit h=scene(r0+fw*t);if(h.d<.03f){m=h.m;break;}t+=max(h.d*.85f,.03f);}if(m<0)continue;
    V p=r0+fw*t;const float e=.06f;auto D=[&](V q){return scene(q).d;};V n=norm({D(p+V{e,0,0})-D(p-V{e,0,0}),D(p+V{0,e,0})-D(p-V{0,e,0}),D(p+V{0,0,e})-D(p-V{0,0,e})});
    if(m==FUR){auto B=[&](V q){return ns({q.x*.7f,q.y*1.9f,q.z*1.9f});};float b0=B(p),g=.2f;V gr={(B(p+V{g,0,0})-b0)/g,(B(p+V{0,g,0})-b0)/g,(B(p+V{0,0,g})-b0)/g};n=norm(n-gr*.22f);}
    float sh=1,st=.8f;for(int k=0;k<26&&st<45;k++){float d=scene(p+n*.3f+L1*st).d;if(d<.02f){sh=.25f;break;}sh=min(sh,6*d/st);st+=cl(d,.5f,5);}sh=max(sh,.25f);
    float ao=1;for(int k=1;k<=3;k++)ao-=max(0.f,k*1.4f-scene(p+n*(k*1.4f)).d)*.13f/k;ao=cl(ao,.35f,1);
    float dl=max(0.f,dot(n,L1)*.85f+.15f);float rim=powf(1-cl(-dot(n,fw)),3)*max(0.f,n.y);
    V a=alb(m,p-V{0,G3.bob,0},n);V li=V{1.f,.94f,.82f}*(dl*sh*1.75f)+V{.62f,.70f,.85f}*((.5f+.5f*n.y)*ao*.62f)+V{.75f,.55f,.38f}*((.5f-.5f*n.y)*ao*.42f)+V{1,.95f,.85f}*(rim*.7f);
    if(m==GLINT)li={1,1,1};V q=a*li;if(m==NOSE||m==EYEB){float s=powf(max(0.f,dot(n,norm(L1-fw))),40);q=q+V{s,s,s}*.7f;}
    auto tm=[](float v){return powf(cl(v*(1+v*.1f)/(1+v*.35f)*1.12f),1/2.2f);};c=c+V{tm(q.x),tm(q.y),tm(q.z)};al++;}
   if(al){unsigned char*q=&px[(y*W+x)*4];c=c*(1.f/al);q[0]=cl(c.x)*255;q[1]=cl(c.y)*255;q[2]=cl(c.z)*255;q[3]=al*255/(AA*AA);}}
  fwrite(px.data(),1,px.size(),o);}
 fclose(o);auto pj=[&](V p){return V{dot(p,rt)/4,dot(p,up)/4,0};};V hat=pj({11.5f,28.5f,0});printf("frame %d %d origin %d %d; crown at %.2f, %.2f game px\n",W,H,OX,OY,hat.x,hat.y);}
