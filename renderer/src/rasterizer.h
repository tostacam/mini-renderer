#ifndef RASTERIZER_H
#define RASTERIZER_H

#include <cstdint>
#include "color.h"
#include "framebuffer.h"

struct Point {
  int x;
  int y;
};

struct Vertex {
  Point position;
  Color color;
};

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

  BoundingBox calculate_bounding_box(Vertex a, Vertex b, Vertex c) {
    BoundingBox bbox;
    bbox.min_x = std::min({a.position.x, b.position.x, c.position.x});
    bbox.max_x = std::max({a.position.x, b.position.x, c.position.x});
    bbox.min_y = std::min({a.position.y, b.position.y, c.position.y});
    bbox.max_y = std::max({a.position.y, b.position.y, c.position.y});
    return bbox;
  };

  BoundingBox clip_bounding_box(BoundingBox bbox) {
    bbox.min_x = std::max(0, bbox.min_x);
    bbox.max_x = std::min(bbox.max_x, framebuffer.width());
    bbox.min_y = std::max(0, bbox.min_y);
    bbox.max_y = std::min(bbox.max_y, framebuffer.height());
    return bbox;      
  }

  void edge_function();

  bool is_inside_triangle();

  int calculate_barycentric_coordinates();

  int interpolate_color();

private:
  FrameBuffer& framebuffer_;
};

#endif
