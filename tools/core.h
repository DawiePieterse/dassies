// Koninkryk sprite renderer: tiny signed-distance-field ray marcher.
#pragma once
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <string>
#include <vector>
#include <algorithm>
using std::max; using std::min;
struct V{float x,y,z;};
static inline V operator+(V a,V b){return{a.x+b.x,a.y+b.y,a.z+b.z};}
static inline V operator-(V a,V b){return{a.x-b.x,a.y-b.y,a.z-b.z};}
static inline V operator*(V a,float s){return{a.x*s,a.y*s,a.z*s};}
static inline V operator*(V a,V b){return{a.x*b.x,a.y*b.y,a.z*b.z};}
static inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline float len(V a){return sqrtf(dot(a,a));}
static inline V norm(V a){return a*(1.f/(len(a)+1e-9f));}
static inline V cross(V a,V b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
static inline V mix(V a,V b,float t){return a+(b-a)*t;}
static inline float mix(float a,float b,float t){return a+(b-a)*t;}
static inline float cl(float v,float a=0,float b=1){return v<a?a:v>b?b:v;}
static inline float ss(float a,float b,float x){float t=cl((x-a)/(b-a));return t*t*(3-2*t);}
static inline float fr(float x){return x-floorf(x);}
static inline float h1(int n){unsigned u=(unsigned)n*2654435761u;u^=u>>15;u*=2246822519u;u^=u>>13;return (u&0xffffff)/16777216.f;}
static inline float h3(int x,int y,int z){return h1(x*73856093^y*19349663^z*83492791);}
static inline float ns(V p){int ix=(int)floorf(p.x),iy=(int)floorf(p.y),iz=(int)floorf(p.z);float fx=p.x-ix,fy=p.y-iy,fz=p.z-iz;
 fx=fx*fx*(3-2*fx);fy=fy*fy*(3-2*fy);fz=fz*fz*(3-2*fz);
 auto L=[&](int dz){float a=h3(ix,iy,iz+dz),b=h3(ix+1,iy,iz+dz),c=h3(ix,iy+1,iz+dz),d=h3(ix+1,iy+1,iz+dz);return mix(mix(a,b,fx),mix(c,d,fx),fy);};
 return mix(L(0),L(1),fz);}
static inline float fbm(V p){return ns(p)*.55f+ns(p*2.1f)*.28f+ns(p*4.3f)*.17f;}
// primitives
static inline float sph(V p,V c,float r){return len(p-c)-r;}
static inline float elp(V p,V c,V r){V q=p-c;V a={q.x/r.x,q.y/r.y,q.z/r.z},b={a.x/r.x,a.y/r.y,a.z/r.z};float k0=len(a),k1=len(b);return k0<1e-4f?-min(r.x,min(r.y,r.z)):k0*(k0-1)/k1;}
static inline float bx(V p,V c,V h,float r=.3f){V q={fabsf(p.x-c.x)-h.x+r,fabsf(p.y-c.y)-h.y+r,fabsf(p.z-c.z)-h.z+r};V m={max(q.x,0.f),max(q.y,0.f),max(q.z,0.f)};return len(m)+min(max(q.x,max(q.y,q.z)),0.f)-r;}
static inline float cap(V p,V a,V b,float r){V pa=p-a,ba=b-a;float h=cl(dot(pa,ba)/(dot(ba,ba)+1e-9f));return len(pa-ba*h)-r;}
static inline float cone(V p,V a,V b,float r1,float r2){V pa=p-a,ba=b-a;float h=cl(dot(pa,ba)/(dot(ba,ba)+1e-9f));return (len(pa-ba*h)-mix(r1,r2,h))*.92f;}
static inline float cyl(V p,V c,float r,float h,float rd=.3f){float dx=sqrtf((p.x-c.x)*(p.x-c.x)+(p.z-c.z)*(p.z-c.z))-r+rd,dy=fabsf(p.y-c.y)-h+rd;return min(max(dx,dy),0.f)+sqrtf(max(dx,0.f)*max(dx,0.f)+max(dy,0.f)*max(dy,0.f))-rd;}
// disc with axis n
static inline float disc(V p,V c,V n,float r,float h){V q=p-c;float y=dot(q,n);V w=q-n*y;float dx=len(w)-r,dy=fabsf(y)-h;return min(max(dx,dy),0.f)+sqrtf(max(dx,0.f)*max(dx,0.f)+max(dy,0.f)*max(dy,0.f))-.25f;}
static inline float ring(V p,V c,V n,float R,float r){V q=p-c;float y=dot(q,n);float w=len(q-n*y)-R;return sqrtf(w*w+y*y)-r;}
static inline float smin(float a,float b,float k){float h=max(k-fabsf(a-b),0.f)/k;return min(a,b)-h*h*k*.25f;}
// roofs: eaves at y0, ridge at y1
static inline float gable(V p,float L,float W,float y0,float y1,float t){float H=y1-y0,l=sqrtf(H*H+W*W);float pl=(fabsf(p.z)*H+(p.y-y1)*W)/l;return max(max(pl,-(pl+t)),max(y0-1.5f-p.y,fabsf(p.x)-L));}
static inline float hip(V p,float L,float W,float y0,float y1,float in){float H=y1-y0,l=sqrtf(H*H+W*W);float a=(fabsf(p.z)*H+(p.y-y1)*W)/l;float l2=sqrtf(H*H+in*in);float b=((fabsf(p.x)-(L-in))*H+(p.y-y1)*in)/l2;return max(max(a,b),y0-p.y);}
static inline float croof(V p,V c,float R,float y0,float y1){float r=sqrtf((p.x-c.x)*(p.x-c.x)+(p.z-c.z)*(p.z-c.z)),H=y1-y0,l=sqrtf(H*H+R*R);return max((r*H+(p.y-y1)*R)/l,y0-p.y);}
static inline V rotY(V p,float a){float c=cosf(a),s=sinf(a);return{p.x*c-p.z*s,p.y,p.x*s+p.z*c};}
enum M{SKIN,HAIR,TEAM,TEAMD,CLOTH,LEATHER,WOOD,WOODD,THATCH,THATCHC,TILE,TILEC,SLATE,SLATEC,MUD,PLASTER,STONE,STONED,METAL,GOLD,ROCK,ROCKG,LEAFA,LEAFB,LEAFC,LEAFD,BARK,BARKB,BERRY,STRAW,DARK,GLOW,SOIL,CROP,CROPY,IMPALA,ZEBRA,WART,ELE,LION,MANE,HYENA,HORSE,EYE,BONE,HOOF,MEAT,FAT,GRASS,FLOWR,FLOWY,FLOWW,LILY,REED,CLAY,WHITE,NM};
struct Par{int sc=0,age=1,var=0,dir=0,anim=0,fr=0,n=1;float th=0;};
struct C{float d=1e9;int m=0;V lp{0,0,0};const Par*P;
 inline void add(float dd,int mm){if(dd<d){d=dd;m=mm;}}};
