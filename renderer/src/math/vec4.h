#ifndef VEC4_H
#define VEC4_H

#include <algorithm>
#include <cmath>

struct Vec4 {
  float x, y, z, w;
  
  Vec4(float x = 0, float y = 0, float z = 0, float w = 0) 
    : x(x), y(y), z(z), w(w) {}

  // arithmetic
  Vec4 operator+(const Vec4& other) const;
  Vec4 operator-(const Vec4& other) const;
  Vec4 operator*(float scalar) const;
  Vec4 operator/(float scalar) const;

  // vector ops
  float dot(const Vec4& other) const;

  // magnitude
  float lengt() const;
  Vec4 normalized() const;
};

#endif
