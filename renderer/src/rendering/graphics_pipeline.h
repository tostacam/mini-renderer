#pragma once

#ifndef GRAPHICS_PIPELINE_H
#define GRAPHICS_PIPELINE_H

#include "rasterizer.h"
#include "../geometry/geometry.h"
#include "../math/mat4.h"

struct GraphicsPipeline {
private:
  Mat4 view_matrix_;
  Mat4 projection_matrix_;
  const int width_;
  const int height_;

public:
  GraphicsPipeline(
    const Mat4& view_matrix,
    const Mat4& projection_matrix,
    const int width,
    const int height)
    : view_matrix_(view_matrix),
      projection_matrix_(projection_matrix),
      width_(width),
      height_(height) {}

  TriangleScreen graphics_pipeline(const Triangle3D& triangle);

private:
  // matrix transforms
  VertexClip matrix_transform(const Vertex3D& vertex);

  // clip, ndc, screen
  TriangleClip clip_space(const Triangle3D& triangle);
  TriangleClip perspective_divide(const TriangleClip& triangle_clip);
  Vec4 ndc(Vec4 p_clip);
  ScreenPoint screen_space(const Vec4& ndc);
};

#endif
