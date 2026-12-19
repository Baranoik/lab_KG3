#include "obj.h"
#include "camera.h"
#include "vertex_shader.h"
#include "clipping.h"
#include "viewport.h"
#include "rasterizer.h"
#include "z_buffer.h"
#include "interpolation.h"
#include "texture.h"
#include "pixel_shader.h"
#include "output.h"
#include <iostream>
#include <cstdlib>
#ifdef WINDOW
#include <SFML/Graphics.hpp>
#endif

//=================================================
//                                           render

Image render(const Mesh& mesh,const Image& texture,double angle){
  int width=960,height=720;
  Image frame(width,height);
  for(auto& color:frame.pixels) color={0.018,0.03,0.055};
  std::vector<double> depth(width*height,1.0);

  Camera camera;
  Matrix model=model_matrix(mesh,angle);
  Matrix view=camera.view();
  Matrix projection=camera.projection(double(width)/height);

  for(const Triangle& triangle:mesh){
    Triangle clip=vertex_shader(triangle,model,view,projection);
    for(const Triangle& part:clip_triangle(clip)){
      Triangle ndc=perspective_divide(part);
      Triangle screen=viewport(ndc,width,height);

      Bounds box=bounding_box(screen,width,height);
      for(int y=box.top;y<=box.bottom;y++){
        for(int x=box.left;x<=box.right;x++){
          // проверяем центр пикселя
          Vec weights;
          if(!barycentric(screen,x+0.5,y+0.5,weights)) continue;
          if(!depth_test(screen,weights,depth[y*width+x])) continue;

          Vertex point=interpolate(screen,weights);
          Vec color=sample_texture(texture,point.uv);
          frame.at(x,y)=pixel_shader(point,color,camera.eye);
        }
      }
    }
  }
  return frame;
}

//=================================================
//                                             main

int main(int argc,char** argv){
  try {
    Mesh mesh=load_obj(argc>1 ? argv[1] : "models/vase.obj");
    Image texture=make_texture();
    double angle=argc>2 ? std::atof(argv[2]) : 0;
    Image frame=render(mesh,texture,angle);
    save_bmp(frame,"frame.bmp");
    std::cout<<mesh.size()<<" triangles -> frame.bmp\n";
#ifdef WINDOW
    // SFML 2 только выводит готовую картинку
    sf::RenderWindow window(sf::VideoMode(frame.width,frame.height),"KG3");
    window.setFramerateLimit(60);
    sf::Texture screen;
    if(!screen.loadFromFile("frame.bmp")) return 1;
    sf::Sprite sprite(screen);
    while(window.isOpen()){
      sf::Event event;
      while(window.pollEvent(event)){
        if(event.type==sf::Event::Closed) window.close();
      }
      if(!window.isOpen()) break;
      window.clear();
      window.draw(sprite);
      window.display();
    }
#endif
  } catch(const std::exception& e){
    std::cerr<<e.what()<<"\n";
    return 1;
  }
}
