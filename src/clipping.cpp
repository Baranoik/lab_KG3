#include "clipping.h"


//=================================================
//                                distance_to_plane

double distance_to_plane(Vertex v,int side){
  double coord[]={v.pos.x,v.pos.y,v.pos.z};
  return v.w+(side%2 ? -1:1)*coord[side/2];
}


//=================================================
//                                     intersection

Vertex intersection(Vertex a,Vertex b,double t){
  Vertex out;
  out.pos=a.pos+(b.pos-a.pos)*t;
  out.world=a.world+(b.world-a.world)*t;
  out.uv=a.uv+(b.uv-a.uv)*t;
  out.normal=a.normal+(b.normal-a.normal)*t;
  out.w=a.w+(b.w-a.w)*t;
  return out;
}


//=================================================
//                                    clip_triangle

Mesh clip_triangle(const Triangle& tri){
  std::vector<Vertex> polygon(tri.begin(),tri.end());
  // отрезаем по очереди все что вышло за шесть плоскостей
  for(int side=0;side<6;side++){
    if(polygon.empty()) return {};
    std::vector<Vertex> next;
    Vertex a=polygon.back();
    for(auto b:polygon){
      double da=distance_to_plane(a,side), db=distance_to_plane(b,side);
      if((da>=0)!=(db>=0)) next.push_back(intersection(a,b,da/(da-db)));
      if(db>=0) next.push_back(b);
      a=b;
    }
    polygon=next;
  }
  Mesh result;
  for(size_t i=2;i<polygon.size();i++)
    result.push_back({polygon[0],polygon[i-1],polygon[i]});
  return result;
}
