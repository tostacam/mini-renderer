#pragma once

#ifndef RASTERIZER_HPP
#define RASTERIZER_HPP

#include "../primitives/color.hpp"
#include "../geometry/geometry.hpp"
#include "framebuffer.hpp"
#include "depth_buffer.hpp"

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

struct EdgeSteps {
  int64_t x_ab; 
  int64_t x_bc; 
  int64_t x_ca; 
  int64_t y_ab; 
  int64_t y_bc; 
  int64_t y_ca; 
};

struct BarycentricCoords {
  float alpha;
  float beta;
  float gamma;
};

struct Rasterizer {
private:
  FrameBuffer& framebuffer_;
  DepthBuffer& depth_buffer_;

public:
  Rasterizer(FrameBuffer& framebuffer, DepthBuffer& depth_buffer) 
    : framebuffer_(framebuffer),
      depth_buffer_(depth_buffer) {}

  void draw_triangle(const TriangleScreen& triangle);

private:
  // bounging box
  BoundingBox calculate_bounding_box(
    const Vertex2D& a, 
    const Vertex2D& b, 
    const Vertex2D& c);
  BoundingBox clip_bounding_box(BoundingBox bbox);

  // edge values/increments | E(A, B, P) = (Bx - Ax)(Py - Ay) - (By - Ay)(Px - Ax)
  EdgeValues edge_function(
    const Vertex2D& a, 
    const Vertex2D& b, 
    const Vertex2D& c, 
    Point p);
  EdgeSteps calculate_edge_steps(
    const Vertex2D& a, 
    const Vertex2D& b, 
    const Vertex2D& c);

  // barycentric coords
  bool is_inside_triangle(BarycentricCoords bcoords);
  BarycentricCoords calculate_barycentric_coords(EdgeValues ev);

  // interpolation
  Color interpolate_color(
    BarycentricCoords bcoords, 
    const Vertex2D& a, 
    const Vertex2D& b, 
    const Vertex2D& c);
  float interpolate_depth(
    BarycentricCoords bcoords,
    const VertexScreen& a,
    const VertexScreen& b,
    const VertexScreen& c);
};

#endif
