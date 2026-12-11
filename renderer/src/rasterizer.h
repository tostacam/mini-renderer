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
  int64_t abc;
};

struct BarycentricCoords {
  float alpha;
  float beta;
  float gamma;
};

struct Rasterizer {
public:
  Rasterizer(FrameBuffer& framebuffer) : framebuffer_(framebuffer) {}

  void draw_triangle(Vertex a, Vertex b, Vertex c) {
    BoundingBox bbox; 
    
    bbox = calculate_bounding_box(a, b, c);
    bbox = clip_bounding_box(bbox);
  }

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
    bbox.max_x = std::min(bbox.max_x, framebuffer_.width());
    bbox.min_y = std::max(0, bbox.min_y);
    bbox.max_y = std::min(bbox.max_y, framebuffer_.height());
    return bbox;      
  }

  // E(A, B, P) = (Bx - Ax)(Py - Ay) - (By - Ay)(Px - Ax)
  EdgeValues edge_function(Vertex a, Vertex b, Vertex c, Point p) {
    EdgeValues ev;

    ev.ab = (b.position.x - a.position.x) * (p.y - a.position.y)
      - (b.position.y - a.position.y) * (p.x - a.position.y);
    ev.bc = (c.position.x - b.position.x) * (p.y - b.position.y)
      - (b.position.y - a.position.y) * (p.x - b.position.y);
    ev.ca = (b.position.x - a.position.x) * (p.y - a.position.y)
      - (b.position.y - a.position.y) * (p.x - a.position.y);
    ev.abc = (b.position.x - a.position.x) * (c.position.y - a.position.y)
      - (b.position.y - a.position.y) * (c.position.x - a.position.y);

    return ev;
  }

  bool is_inside_triangle(BarycentricCoords bcoords) {
    if (bcoords.alpha >= 0 && bcoords.beta >= 0 && bcoords.gamma >= 0) {
      return true;
    }

    if (std::abs(bcoords.alpha + bcoords.beta + bcoords.gamma - 1) <= 1e-4) {
      return true;
    }

    return false;
  }

  BarycentricCoords calculate_barycentric_coords(EdgeValues ev) {
    BarycentricCoords bcoords;

    bcoords.alpha = ev.bc / ev.abc;
    bcoords.beta  = ev.ca / ev.abc;
    bcoords.gamma = ev.ab / ev.abc;

    return bcoords;
  };

  Color interpolate_color(BarycentricCoords bcoords, Vertex a, Vertex b, Vertex c) {
    Color p{ 
      static_cast<uint8_t>(bcoords.alpha * a.color.r() + bcoords.beta * b.color.r() + bcoords.gamma * c.color.r()),
      static_cast<uint8_t>(bcoords.alpha * a.color.g() + bcoords.beta * b.color.g() + bcoords.gamma * c.color.g()),
      static_cast<uint8_t>(bcoords.alpha * a.color.b() + bcoords.beta * b.color.b() + bcoords.gamma * c.color.b())
    };
    return p;
  };

private:
  FrameBuffer& framebuffer_;
};

#endif

/*
      bcoords.alpha * static_cast<float>(a.color.r()) 
        + bcoords.beta * static_cast<float>(b.color.r()) 
        + bcoords.gamma * static_cast<float>(c.color.r()),
      bcoords.alpha * static_cast<float>(a.color.g()) 
        + bcoords.beta * static_cast<float>(b.color.g()) 
        + bcoords.gamma * static_cast<float>(c.color.g()),
      bcoords.alpha * static_cast<float>(a.color.b()) 
        + bcoords.beta * static_cast<float>(b.color.b()) 
        + bcoords.gamma * static_cast<float>(c.color.b()),
        */
