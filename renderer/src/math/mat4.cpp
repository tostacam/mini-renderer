#include "mat4.hpp"

float& Mat4::operator()(int row, int col) {
  return m_[row * 4 + col];
};

const float& Mat4::operator()(int row, int col) const {
  return m_[row * 4 + col];
};

Mat4 Mat4::operator*(const Mat4& other) const {
  Mat4 mat{};

  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 4; ++j) {
      mat(i, j) = 
        m_[i * 4 + 0] * other(0, j) +
        m_[i * 4 + 1] * other(1, j) +
        m_[i * 4 + 2] * other(2, j) +
        m_[i * 4 + 3] * other(3, j);
    }
  }

  return mat;
};

Vec4 Mat4::operator*(const Vec4& vec4) const {
  Vec4 res{0, 0, 0, 0};

  res.x = (*this)(0, 0) * vec4.x + (*this)(0, 1) * vec4.y 
    + (*this)(0, 2) * vec4.z + (*this)(0, 3) * vec4.w;
  res.y = (*this)(1, 0) * vec4.x + (*this)(1, 1) * vec4.y 
    + (*this)(1, 2) * vec4.z + (*this)(1, 3) * vec4.w;
  res.z = (*this)(2, 0) * vec4.x + (*this)(2, 1) * vec4.y 
    + (*this)(2, 2) * vec4.z + (*this)(2, 3) * vec4.w;
  res.w = (*this)(3, 0) * vec4.x + (*this)(3, 1) * vec4.y 
    + (*this)(3, 2) * vec4.z + (*this)(3, 3) * vec4.w;

  return res;
}

Mat4 Mat4::identity() {
  Mat4 mat;

  mat(0, 0) = 1;
  mat(1, 1) = 1;
  mat(2, 2) = 1;
  mat(3, 3) = 1;

  return mat;
}

Mat4 Mat4::translation(float x, float y, float z) {
  Mat4 mat = identity();

  mat(0, 3) = x;
  mat(1, 3) = y;
  mat(2, 3) = z;

  return mat;
}

Mat4 Mat4::scaling(float x, float y, float z) {
  Mat4 mat = identity();

  mat(0, 0) = x;
  mat(1, 1) = y;
  mat(2, 2) = z;

  return mat;
}

Mat4 Mat4::rotation_x(float radians) {
  Mat4 mat = identity();
  float c = std::cos(radians);
  float s = std::sin(radians);

  mat(1, 1) = c;
  mat(1, 2) = -s;
  mat(2, 1) = s;
  mat(2, 2) = c;

  return mat;
}

Mat4 Mat4::rotation_y(float radians) {
  Mat4 mat = identity();

  float c = std::cos(radians);
  float s = std::sin(radians);

  mat(0, 0) = c;
  mat(0, 2) = s;
  mat(2, 0) = -s;
  mat(2, 2) = c;

  return mat;
}

Mat4 Mat4::rotation_z(float radians) {
  Mat4 mat = identity();

  float c = std::cos(radians);
  float s = std::sin(radians);

  mat(0, 0) = c;
  mat(0, 1) = -s;
  mat(1, 0) = s;
  mat(1, 1) = c;

  return mat;
}
