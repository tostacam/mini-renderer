#include "graphics_pipeline.hpp"

TriangleScreen GraphicsPipeline::graphics_pipeline(
  const Mat4& model_matrix,
  const Triangle3D& triangle
){
  TriangleClip t_clip, t_ndc;
  
  t_clip = clip_space(model_matrix, triangle);
  t_ndc  = perspective_divide(t_clip);
  
  return {
    VertexScreen{screen_space(t_ndc.a.position), t_ndc.a.color},
    VertexScreen{screen_space(t_ndc.b.position), t_ndc.b.color},
    VertexScreen{screen_space(t_ndc.c.position), t_ndc.c.color},
  };
}

VertexClip GraphicsPipeline::matrix_transform(
  const Mat4& model_matrix, 
  const Vertex3D& vertex
){
  return {
    Vec4{projection_matrix_ * view_matrix_ * model_matrix * Vec4{vertex.position, 1.0f}}, 
    vertex.color
  };
}

TriangleClip GraphicsPipeline::clip_space(
  const Mat4& model_matrix,
  const Triangle3D& triangle
){
   return {
     matrix_transform(model_matrix, triangle.a),
     matrix_transform(model_matrix, triangle.b),
     matrix_transform(model_matrix, triangle.c)
   };
}

TriangleClip GraphicsPipeline::perspective_divide(const TriangleClip& triangle_clip) {
  return {
    {ndc(triangle_clip.a.position), triangle_clip.a.color},
    {ndc(triangle_clip.b.position), triangle_clip.b.color},
    {ndc(triangle_clip.c.position), triangle_clip.c.color}
  };
}

Vec4 GraphicsPipeline::ndc(Vec4 p_clip) {
  return {
    p_clip.x / p_clip.w,
    p_clip.y / p_clip.w,
    p_clip.z / p_clip.w,
    1.0f
  };
};

ScreenPoint GraphicsPipeline::screen_space(const Vec4& ndc) {
  return {
    static_cast<int>(std::round(((ndc.x + 1.0f) / 2.0f) * (width_ - 1))),
    static_cast<int>(std::round(((1.0f - ndc.y) / 2.0f) * (height_ - 1))),
    ndc.z
  };
}
