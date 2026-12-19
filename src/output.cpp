#include "output.h"
#include <algorithm>
#include <fstream>
#include <stdexcept>


//=================================================
//                                         save_bmp

void save_bmp(const Image& frame,const char* path){
  std::ofstream out(path,std::ios::binary);
  auto write=[&](unsigned value,int bytes){
    for(int i=0;i<bytes;i++) out.put(char(value>>(8*i)));
  };
  auto channel=[](double x){
    return int(255*std::sqrt(std::min(1.0,std::max(0.0,x)))+0.5);
  };
  // BMP, 32 бита на пиксель
  out<<"BM";
  write(54+4*frame.width*frame.height,4);
  write(0,4); write(54,4); write(40,4);
  write(frame.width,4); write(frame.height,4);
  write(1,2); write(32,2);
  for(int i=0;i<24;i++) out.put(0);
  for(int y=frame.height-1;y>=0;y--){
    for(int x=0;x<frame.width;x++){
      Vec c=frame.pixels[y*frame.width+x];
      out.put(channel(c.z)); out.put(channel(c.y)); out.put(channel(c.x)); out.put(255);
    }
  }
  out.close();
  if(!out) throw std::runtime_error("Cannot write BMP");
}
