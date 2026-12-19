#include "obj.h"
#include "clipping.h"
#include "rasterizer.h"
#include "z_buffer.h"
#include "interpolation.h"
#include "viewport.h"
#include <cassert>
#include <iostream>

int main(){
  assert(!load_obj("models/vase.obj").empty());
  Triangle tri{};
  tri[1].pos={10,0,0};
  tri[2].pos={0,10,0};
  Vec k;
  assert(!barycentric(tri,8,8,k));
  assert(barycentric(tri,3,2,k));
  assert(std::abs(k.x-0.5)<1e-8 && std::abs(k.y-0.3)<1e-8);
  double depth=1;
  assert(depth_test(tri,k,depth));
  assert(!depth_test(tri,k,depth));
  tri[0].w=2;
  tri[0].uv.x=1;
  assert(std::abs(interpolate(tri,k).uv.x-1.0/3)<1e-8);
  tri[0].w=1;
  for(const auto& part:clip_triangle(tri))
    for(auto v:part) assert(v.pos.x<=1.00001 && v.pos.y<=1.00001);
  assert(clip_triangle(tri).size()==2);
  assert(viewport(tri,960,720)[0].pos.x==480);
  assert(!barycentric(Triangle{},0,0,k));
  std::cout<<"OK\n";
}
