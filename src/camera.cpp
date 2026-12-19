#include "camera.h"

Matrix Camera::view() const {
  Vec z=unit(eye-target);
  Vec x=unit(cross({0,1,0},z));
  Vec y=cross(z,x);
  return Matrix{{{x.x,x.y,x.z,-dot(x,eye)},
                 {y.x,y.y,y.z,-dot(y,eye)},
                 {z.x,z.y,z.z,-dot(z,eye)},
                 {0,0,0,1}}};
}

//=================================================
//                                       projection
Matrix Camera::projection(double aspect) const {
  double near_plane=0.1, far_plane=100;
  double f=1/std::tan(45*3.14159265/360);
  double a=(far_plane+near_plane)/(near_plane-far_plane);
  double b=2*far_plane*near_plane/(near_plane-far_plane);
  return Matrix{{{f/aspect,0,0,0},{0,f,0,0},{0,0,a,b},{0,0,-1,0}}};
}
