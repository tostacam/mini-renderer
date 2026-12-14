#ifndef PROJECTION_H
#define PROJECTION_H

#include <algorithm>
#include <cmath>
#include "mat4.h"
#include "vec4.h"

Mat4 perspective_projection(float fov, float aspect, float near, float far) {
  // PI = std::acos(-1) 
  float f = 1.0f / std::tan((fov * std::acos(-1) / 180.0f) / 2.0f);

  return {
    Vec4{ (1.0f / aspect) * f, 0, 0, 0},
    Vec4{ 0, f, 0, 0},
    Vec4{ 0, 0, -(far + near)/(far - near), -(2 * far * near)/(far - near)},
    Vec4{ 0, 0, -1, 0 }
  };
}
  
Vec4 ndc(Vec4 p_clip) {
  return {
    p_clip.x / p_clip.w,
    p_clip.y / p_clip.w,
    p_clip.z / p_clip.w,
    1.0f
  };
};

#endif
