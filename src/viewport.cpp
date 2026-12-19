#include "viewport.h"


//=================================================
//                               perspective_divide

Triangle perspective_divide(Triangle tri){
  for(auto& v:tri) v.pos=v.pos*(1/v.w);
  return tri;
}


//=================================================
//                                         viewport

Triangle viewport(Triangle tri,int width,int height){
  for(auto& v:tri){
    v.pos.x=(1+v.pos.x)*width/2;
    v.pos.y=(1-v.pos.y)*height/2;
    v.pos.z=(1+v.pos.z)/2;
  }
  return tri;
}
