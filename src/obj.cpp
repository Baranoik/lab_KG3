#include "obj.h"
#include <sstream>
#include <fstream>
#include <stdexcept>


//=================================================
//                                        get_value

Vec get_value(const std::vector<Vec>& values, int index){
  if(index<0) index+=int(values.size())+1;
  return values.at(index-1);
}


//=================================================
//                                         load_obj

Mesh load_obj(const std::string& path){
  std::ifstream file(path);
  if(!file) throw std::runtime_error("Cannot open "+path);
  std::vector<Vec> positions, textures, normals;
  Mesh mesh;
  std::string line;
  while(std::getline(file,line)){
    std::istringstream row(line);
    std::string type;
    row>>type;
    Vec v;
    if(type=="v" || type=="vn" || type=="vt"){
      if(!(row>>v.x>>v.y)) throw std::runtime_error("Bad coordinates");
      if(type=="vt") textures.push_back(v);
      else {
        if(!(row>>v.z)) throw std::runtime_error("Missing z");
        if(type=="v") positions.push_back(v);
        else normals.push_back(v);
      }
    }
    if(type!="f") continue;
    std::vector<Vertex> face;
    std::string word;
    while(row>>word && word[0]!='#'){
      // позиция / текстура / нормаль
      std::istringstream part(word);
      std::string p,t,n;
      std::getline(part,p,'/');
      std::getline(part,t,'/');
      std::getline(part,n,'/');
      Vertex point;
      point.pos=get_value(positions,std::stoi(p));
      if(!t.empty()) point.uv=get_value(textures,std::stoi(t));
      if(!n.empty()) point.normal=get_value(normals,std::stoi(n));
      face.push_back(point);
    }
    if(face.size()<3) throw std::runtime_error("Bad face");
    for(size_t i=2;i<face.size();i++){
      Triangle tri={face[0],face[i-1],face[i]};
      Vec normal=unit(cross(tri[1].pos-tri[0].pos,tri[2].pos-tri[0].pos));
      for(auto& point:tri)
        if(dot(point.normal,point.normal)==0) point.normal=normal;
      mesh.push_back(tri);
    }
  }
  if(mesh.empty()) throw std::runtime_error("Empty mesh");
  return mesh;
}
