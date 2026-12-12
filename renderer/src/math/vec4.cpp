#include "vec4.h"

Vec4 Vec4::operator+(const Vec4& other) const {
  return {
    x + other.x,
    y + other.y,
    z + other.z,
    w + other.w
  };
}
