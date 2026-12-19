#include "z_buffer.h"


//=================================================
//                                       depth_test

bool depth_test(const Triangle& tri,Vec weights,double& previous){
  // z уже поделили на w
  double depth=tri[0].pos.z*weights.x+tri[1].pos.z*weights.y+tri[2].pos.z*weights.z;
  if(depth>=previous) return false;
  previous=depth;
  return true;
}
