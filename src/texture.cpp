#include "texture.h"


//=================================================
//                                     make_texture

Image make_texture(){
  Image texture(512,512);
  for(int y=0;y<512;y++){
    for(int x=0;x<512;x++){
      Vec color={0.025,0.31,0.37};
      if(y<48 || y>460) color={0.04,0.115,0.18};
      if(y>145 && y<350){
        color={0.89,0.79,0.59};
        int dx=std::abs(x%64-32), dy=std::abs(y%64-32);
        if(dx+dy<28) color={0.78,0.22,0.085};
        if(dx+dy<16) color={0.025,0.16,0.20};
      }
      if(y%100<5 || y==145 || y==350) color={0.96,0.6,0.09};
      texture.at(x,y)=color;
    }
  }
  return texture;
}


//=================================================
//                                   sample_texture

Vec sample_texture(const Image& texture,Vec uv){
  int x=int((uv.x-std::floor(uv.x))*texture.width)%texture.width;
  int y=int((uv.y-std::floor(uv.y))*texture.height)%texture.height;
  return texture.pixels[y*texture.width+x];
}
