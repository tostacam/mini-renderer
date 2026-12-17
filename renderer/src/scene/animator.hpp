#ifndef ANIMATOR_HPP
#define ANIMATOR_HPP

#include "../math/all_math.hpp"

class Animator {
private:
  Vec3 position_v_;
  Vec3 rotation_v_;
  Vec3 scale_v_;

public:
  Animator(
    Vec3 p = {0, 0, 0},
    Vec3 r = {0, 0, 0},
    Vec3 s = {0, 0, 0}
  ) : position_v_(p), rotation_v_(r), scale_v_(s) {}

  void update(ModelTransform& transform, float delta_time) {
    transform.position_.x += position_v_.x * delta_time;
    transform.position_.y += position_v_.y * delta_time;
    transform.position_.z += position_v_.z * delta_time;

    transform.rotation_.x += rotation_v_.x * delta_time;
    transform.rotation_.y += rotation_v_.y * delta_time;
    transform.rotation_.z += rotation_v_.z * delta_time;

    transform.scale_.x += scale_v_.x * delta_time;
    transform.scale_.y += scale_v_.y * delta_time;
    transform.scale_.z += scale_v_.z * delta_time;
  }
};

#endif
