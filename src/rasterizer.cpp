#include "rasterizer.h"
#include <algorithm>


//=================================================
//                                     bounding_box

Bounds bounding_box(const Triangle& tri,int w,int h){
  Vec a=tri[0].pos,b=tri[1].pos,c=tri[2].pos;
  return {std::max(0,int(std::min({a.x,b.x,c.x}))),
          std::min(w-1,int(std::max({a.x,b.x,c.x}))),
          std::max(0,int(std::min({a.y,b.y,c.y}))),
          std::min(h-1,int(std::max({a.y,b.y,c.y})))};
}


//=================================================
//                                             area

double area(Vec a,Vec b,Vec c){
  // оставляем знак, делить на два тоже нет смысла
  return (b.x-a.x)*(c.y-a.y)-(b.y-a.y)*(c.x-a.x);
}


//=================================================
//                                      barycentric

bool barycentric(const Triangle& tri,double x,double y,Vec& weights){
  Vec a=tri[0].pos,b=tri[1].pos,c=tri[2].pos,p={x,y,0};
  double s=area(a,b,c);
  if(std::abs(s)<1e-10) return false;
  weights={area(p,b,c)/s,area(a,p,c)/s,area(a,b,p)/s};
  return weights.x>=-1e-10 && weights.y>=-1e-10 && weights.z>=-1e-10;
}
