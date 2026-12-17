#pragma once

#ifndef MAT4_HPP
#define MAT4_HPP

#include <iostream>
#include <algorithm>
#include <cmath>
#include "vec3.hpp"
#include "vec4.hpp"

struct Mat4 {
public:
  Mat4() : m_{} {};

  Mat4(
    const Vec4& row0,
    const Vec4& row1,
    const Vec4& row2,
    const Vec4& row3
  ) {
      m_[0] = row0.x; m_[1] = row0.y; m_[2] = row0.z; m_[3] = row0.w;
      m_[4] = row1.x; m_[5] = row1.y; m_[6] = row1.z; m_[7] = row1.w;
      m_[8] = row2.x; m_[9] = row2.y; m_[10] = row2.z; m_[11] = row2.w;
      m_[12] = row3.x; m_[13] = row3.y; m_[14] = row3.z; m_[15] = row3.w;
    };

  // access operators
  float& operator()(int row, int col);
  const float& operator()(int row, int col) const;

  // matrix multiplication
  Mat4 operator*(const Mat4& other) const;
  Vec4 operator*(const Vec4& vec4) const;

  // matrix identity
  static Mat4 identity();

  // translation, scaling, rotation
  static Mat4 translation(float x, float y, float z);
  static Mat4 scaling(float x, float y, float z);
  static Mat4 rotation_x(float radians);
  static Mat4 rotation_y(float radians);
  static Mat4 rotation_z(float radians);
    
  // print
  void print() const {
    std::cout << "Mat4 = {\n"
      << "{" << m_[0] << ", " << m_[1] << ", " << m_[2] << ", " << m_[3] << "},\n"
      << "{" << m_[4] << ", " << m_[5] << ", " << m_[6] << ", " << m_[7] << "},\n"
      << "{" << m_[8] << ", " << m_[9] << ", " << m_[10] << ", " << m_[11] << "},\n"
      << "{" << m_[12] << ", " << m_[13] << ", " << m_[14] << ", " << m_[15] << "}\n"
      <<"}\n";
  }

private:
  float m_[16];
};

#endif
