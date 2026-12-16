#ifndef CAMERA_H
#define CAMERA_H

#include "../math/vec3.h"
#include "../math/vec4.h"
#include "../math/mat4.h"

struct Camera {
public:
  Vec3 position;
  Vec3 forward;
  Vec3 world_up;

public:
  Mat4 view_matrix() const {
    // camera positioning
    Vec3 cam_forward = forward.normalized();
    Vec3 cam_right = cam_forward.cross(world_up).normalized();
    Vec3 cam_up = cam_right.cross(cam_forward);

    return Mat4{
      Vec4{cam_right, -cam_right.dot(position)},
      Vec4{cam_up, -cam_up.dot(position)},
      Vec4{-cam_forward, cam_forward.dot(position)},
      Vec4{0, 0, 0, 1}
    };
  }
};

#endif
