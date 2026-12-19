#pragma once
#include "types.h"
Bounds bounding_box(const Triangle& tri,int w,int h);
bool barycentric(const Triangle& tri,double x,double y,Vec& weights);
