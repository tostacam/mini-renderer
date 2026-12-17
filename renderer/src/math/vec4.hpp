#pragma once

#ifndef VEC4_HPP
#define VEC4_HPP

#include <iostream>
#include <algorithm>
#include <cmath>
#include "vec3.hpp"

struct Vec4 {
  float x, y, z, w;
  
  Vec4(float x = 0, float y = 0, float z = 0, float w = 0) 
    : x(x), y(y), z(z), w(w) {}

  Vec4(const Vec3& vec, float w)
    : x(vec.x), y(vec.y), z(vec.z), w(w) {}

  // arithmetic
  Vec4 operator+(const Vec4& other) const;
  Vec4 operator-(const Vec4& other) const;
  Vec4 operator-() const;
  Vec4 operator*(float scalar) const;
  Vec4 operator/(float scalar) const;

  // vector ops
  float dot(const Vec4& other) const;

  // magnitude
  float length() const;
  Vec4 normalized() const;

  // print
  void print() {
    std::cout << "vec4{" 
      << x << ", "
      << y << ", "
      << z << ", "
      << w << "}\n";
  }
};

#endif
