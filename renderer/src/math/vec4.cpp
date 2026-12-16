#include "vec4.h"

Vec4 Vec4::operator+(const Vec4& other) const {
  return {
    x + other.x,
    y + other.y,
    z + other.z,
    w + other.w
  };
}

Vec4 Vec4::operator-(const Vec4& other) const {
  return {
    x - other.x,
    y - other.y,
    z - other.z,
    w - other.w
  };
}

Vec4 Vec4::operator-() const {
  return {
    -x,
    -y,
    -z,
    -w
  };
}

Vec4 Vec4::operator*(float scalar) const {
  return {
    x * scalar,
    y * scalar,
    z * scalar,
    w * scalar,
  };
}

Vec4 Vec4::operator/(float scalar) const {
  return {
    x / scalar,
    y / scalar,
    z / scalar,
    w / scalar,
  };
}

float Vec4::dot(const Vec4& other) const {
  return(
    x * other.x +
    y * other.y +
    z * other.z +
    w * other.w);
}

float Vec4::length() const {
  return sqrt(x*x + y*y + z*z + w*w);
}

Vec4 Vec4::normalized() const {
  float maxv = std::max({
    std::abs(x),
    std::abs(y),
    std::abs(z),
    std::abs(w)});

  return {
    x / maxv,
    y / maxv,
    y / maxv,    
    w / maxv
  };
}
