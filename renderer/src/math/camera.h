#ifndef CAMERA_H
#define CAMERA_H

struct Camera {
  Vec3 position;
  Vec3 forward;
  Vec3 world_up;

  Mat4 view_matrix() const {

    // camera: forward
    Vec3 cam_forward = forward.normalized();

    // camera: right
    Vec3 cam_right = world_up.cross(cam_forward).normalized();

    // camera: up
    Vec3 cam_up = cam_right.cross(cam_forward);

    Vec4 row0{cam_right, -cam_right.dot(position)};
    Vec4 row1{cam_up, -cam_up.dot(position)};
    Vec4 row2{-cam_forward, cam_forward.dot(position)};
    Vec4 row3{0, 0, 0, 1};

    Mat4 mat4{row0, row1, row2, row3};

    mat4.print();

    return mat4;
  }
};

#endif
