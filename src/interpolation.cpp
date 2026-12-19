#include "interpolation.h"


//=================================================
//                                      interpolate

Vertex interpolate(const Triangle& tri,Vec weights){
  const Vertex &a=tri[0], &b=tri[1], &c=tri[2];
  Vec k={weights.x/a.w,weights.y/b.w,weights.z/c.w};
  k=k*(1/(k.x+k.y+k.z));
  Vertex p;
  p.world=a.world*k.x+b.world*k.y+c.world*k.z;
  p.uv=a.uv*k.x+b.uv*k.y+c.uv*k.z;
  p.normal=unit(a.normal*k.x+b.normal*k.y+c.normal*k.z);
  return p;
}
