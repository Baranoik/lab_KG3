#include "vertex_shader.h"
#include <algorithm>
#include <stdexcept>


//=================================================
//                                     model_matrix

Matrix model_matrix(const Mesh& mesh,double angle){
  Vec low=mesh[0][0].pos, high=low;
  for(const auto& tri:mesh) for(auto& v:tri){
    low={std::min(low.x,v.pos.x),std::min(low.y,v.pos.y),std::min(low.z,v.pos.z)};
    high={std::max(high.x,v.pos.x),std::max(high.y,v.pos.y),std::max(high.z,v.pos.z)};
  }
  Vec center=(low+high)*0.5;
  Vec size=high-low;
  double length=std::max({size.x,size.y,size.z});
  if(length==0) throw std::runtime_error("Zero size");
  // ставим модель по центру и крутим вокруг Y
  double k=3.0/length, c=k*std::cos(angle), s=k*std::sin(angle);
  return Matrix{{{c,0,s,-c*center.x-s*center.z},
                 {0,k,0,-k*center.y},
                 {-s,0,c,s*center.x-c*center.z},{0,0,0,1}}};
}


//=================================================
//                                        transform

Vec transform(const Matrix& matrix,Vec p,double w){
  const auto& m=matrix.m;
  return {m[0][0]*p.x+m[0][1]*p.y+m[0][2]*p.z+m[0][3]*w,
          m[1][0]*p.x+m[1][1]*p.y+m[1][2]*p.z+m[1][3]*w,
          m[2][0]*p.x+m[2][1]*p.y+m[2][2]*p.z+m[2][3]*w};
}


//=================================================
//                                    vertex_shader

Triangle vertex_shader(Triangle tri,const Matrix& model,const Matrix& view,const Matrix& projection){
  for(auto& v:tri){
    v.world=transform(model,v.pos,1);
    // масштаб одинаковый по всем осям
    v.normal=unit(transform(model,v.normal,0));
    Vec camera=transform(view,v.world,1);
    v.pos=transform(projection,camera,1);
    v.w=-camera.z;
  }
  return tri;
}
