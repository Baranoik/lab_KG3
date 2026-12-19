#pragma once
#include "types.h"
Image make_texture();
Vec sample_texture(const Image& texture,Vec uv);
