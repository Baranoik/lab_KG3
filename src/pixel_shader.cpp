#include "pixel_shader.h"
#include <algorithm>


//=================================================
//                                     pixel_shader

Vec pixel_shader(Vertex p,Vec color,Vec eye){
  Vec n=p.normal;
  Vec l=unit(Vec{-3,4,4}-p.world);
  Vec v=unit(eye-p.world);
  Vec r=n*(2*dot(n,l))-l;

  double ambient=0.19;
  double diffuse=std::max(0.0,dot(n,l));
  double specular=0;
  if(diffuse>0) specular=std::pow(std::max(0.0,dot(r,v)),48);
  return color*(ambient+0.87*diffuse)+Vec{1,1,1}*(0.6*specular);
}
