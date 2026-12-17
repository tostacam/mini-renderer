#ifndef MODEL_TRANSFORM_HPP
#define MODEL_TRANSFORM_HPP

#include "../math/all_math.hpp"

struct ModelTransform {
public:
  Vec3 position_;
  Vec3 rotation_;
  Vec3 scale_;

public:
  ModelTransform(
    Vec3 p = {0, 0, 0}, 
    Vec3 r = {0, 0, 0},
    Vec3 s = {1, 1, 1}
  ) : position_(p), rotation_(r), scale_(s) {} 

  Mat4 model_matrix() const {
    return Mat4::translation(position_.x, position_.y, position_.z)
      * Mat4::rotation_z(rotation_.z)
      * Mat4::rotation_y(rotation_.y)
      * Mat4::rotation_x(rotation_.x)
      * Mat4::scaling(scale_.x, scale_.y, scale_.z);
  }
};

#endif
