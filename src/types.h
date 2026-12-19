#pragma once
#include <array>
#include <vector>
#include <cmath>

struct Vec {
  double x=0, y=0, z=0;
  Vec operator+(Vec b) const {return {x+b.x,y+b.y,z+b.z};}
  Vec operator-(Vec b) const {return {x-b.x,y-b.y,z-b.z};}
  Vec operator*(double k) const {return {x*k,y*k,z*k};}
};

inline double dot(Vec a, Vec b){
  return a.x*b.x+a.y*b.y+a.z*b.z;
}

inline Vec cross(Vec a, Vec b){
  return {a.y*b.z-a.z*b.y, a.z*b.x-a.x*b.z, a.x*b.y-a.y*b.x};
}

inline Vec unit(Vec a){
  double len=std::sqrt(dot(a,a));
  return len>0 ? a*(1/len) : Vec{};
}

struct Matrix {
  double m[4][4]={};
};

struct Vertex {
  Vec pos, normal, uv;
  double w=1;
  Vec world;
};

using Triangle = std::array<Vertex,3>;
using Mesh = std::vector<Triangle>;

struct Bounds {
  int left, right, top, bottom;
};

struct Image {
  int width, height;
  std::vector<Vec> pixels;
  Image(int w,int h):width(w),height(h),pixels(w*h){}
  Vec& at(int x,int y){return pixels[y*width+x];}
};
