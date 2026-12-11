#ifndef RASTERIZER_H
#define RASTERIZER_H

#include <cstdint>
#include "point.h"
#include "vertex.h"

struct BoundingBox {
  int min_x;
  int max_x;
  int min_y;
  int max_y;
};

struct EdgeValues {
  int64_t ab;
  int64_t bc;
  int64_t ca;
};

struct BarycentricCoordinates {
  float alpha;
  float beta;
  float gamma;
};

struct Rasterizer {
public:
  Rasterizer(FrameBuffer& framebuffer) : framebuffer_(framebuffer) {}

  void draw_triangle();

  void bounding_box();

  void clip_bounding_box();

  void edge_function();

  bool is_inside_triangle();

  int calculate_barycentric_coordinates();

  int interpolate_color();

private:
  FrameBuffer& framebuffer_;
}

#endif
