#pragma once
#include "types.h"
Matrix model_matrix(const Mesh& mesh,double angle);
Triangle vertex_shader(Triangle tri,const Matrix& model,const Matrix& view,const Matrix& projection);
