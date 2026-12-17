#pragma once

#ifndef GRAPHICS_PIPELINE_HPP
#define GRAPHICS_PIPELINE_HPP

#include "rasterizer.hpp"
#include "../geometry/geometry.hpp"
#include "../math/all_math.hpp"
#include "../scene/all_scene.hpp"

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

  TriangleScreen graphics_pipeline(
    const Mat4& model_matrix, 
    const Triangle3D& triangle);

private:
  // matrix transforms
  VertexClip matrix_transform(
    const Mat4& model_matrix,
    const Vertex3D& vertex);

  // clip, ndc, screen
  TriangleClip clip_space(
    const Mat4& model_matrix,
    const Triangle3D& triangle);
  TriangleClip perspective_divide(const TriangleClip& triangle_clip);
  Vec4 ndc(Vec4 p_clip);
  ScreenPoint screen_space(const Vec4& ndc);
};

#endif
