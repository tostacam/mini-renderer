#ifndef VIEWPORT_H
#define VIEWPORT_H

#include <cmath>
#include "math/vec4.h"

struct ScreenPoint {
  int x;
  int y;
  float z; // depth
};

ScreenPoint ndc_to_screen(const Vec4& ndc, int width, int height) {
  return {
    static_cast<int>(std::round(((ndc.x + 1.0f) / 2.0f) * (width - 1))),
    static_cast<int>(std::round(((1.0f - ndc.y) / 2.0f) * (height - 1))),
    ndc.z
  };
}

#endif
