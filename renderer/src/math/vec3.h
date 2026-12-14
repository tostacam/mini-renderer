#ifndef VEC3_H
#define VEC3_H

#include <algorithm>
#include <cmath>

struct Vec3 {
  float x, y, z;

  Vec3(float x = 0, float y = 0, float z = 0)
    : x(x), y(y), z(z) {}

  // arithmetic
  Vec3 operator+(const Vec3& other) const;
  Vec3 operator-(const Vec3& other) const;
  Vec3 operator-() const;
  Vec3 operator*(float scalar) const;
  Vec3 operator/(float scalar) const;

  // vector ops
  float dot(const Vec3& other) const;
  Vec3 cross(const Vec3& other) const;

  // magnitude
  float length() const;
  Vec3 normalized() const;
};

#endif
