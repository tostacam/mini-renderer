#include "vec4.hpp"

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
  float magnitude = std::sqrt(x*x + y*y + z*z + w*w);

  return {
    x / magnitude,
    y / magnitude,
    y / magnitude,    
    w / magnitude
  };
}
