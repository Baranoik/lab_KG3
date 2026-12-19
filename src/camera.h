#pragma once
#include "types.h"
class Camera {
public:
  Vec eye={0,1.35,5};
  Vec target={0,0,0};
  Matrix view() const;
  Matrix projection(double aspect) const;
};
