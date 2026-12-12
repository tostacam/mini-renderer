#ifndef MAT4_H
#define MAT4_H

#include <algorithm>
#include <cmath>

struct Mat4 {
public:
  Mat4() : m_{} {};

  float& operator()(int row, int col) {
    return m_[row * 4 + col];
  };

  const float& operator()(int row, int col) const {
    return m_[row * 4 + col];
  };

  static Mat4 identity() {
    Mat4 mat;

    mat(0, 0) = 1;
    mat(1, 1) = 1;
    mat(2, 2) = 1;
    mat(3, 3) = 1;

    return mat;
  }

private:
  float m_[16];
};

#endif
