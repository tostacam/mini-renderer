#include <chrono>
#include <thread>
#include <iostream>
#include <iomanip>
#include <sstream>

#include "primitives/color.hpp"
#include "math/all_math.hpp"
#include "scene/all_scene.hpp"
#include "rendering/all_rendering.hpp"
#include "io/ppm_writer.hpp"

int main() {

  // Screen Size
  int screen_width = 800;
  int screen_height = 600;

  // FrameBuffer, DepthBuffer, Rasterizer
  FrameBuffer framebuffer(screen_width, screen_height);
  DepthBuffer depth_buffer(screen_width, screen_height);
  Rasterizer rasterizer(framebuffer, depth_buffer);

  // basic colors
  Color black(0, 0, 0);
  Color magenta(255, 0, 255);
  Color red(255, 0, 0);
  Color green(0, 255, 0);
  Color blue(0, 0, 255);

  // background
  framebuffer.clear(black);
  
  // cube
  Vertex3D cube1{{1, 1, 1}, red};
  Vertex3D cube2{{-1, 1, 1}, blue};
  Vertex3D cube3{{-1, 1, -1}, red};
  Vertex3D cube4{{1, 1, -1}, green};
  Vertex3D cube5{{1, -1, 1}, red};
  Vertex3D cube6{{-1, -1, 1}, blue};
  Vertex3D cube7{{-1, -1, -1}, green};
  Vertex3D cube8{{1, -1, -1}, red};

  std::vector<Triangle3D> cube;
  cube.reserve(12);
  cube.push_back({cube1, cube2, cube3});
  cube.push_back({cube1, cube3, cube4});

  cube.push_back({cube1, cube5, cube2});
  cube.push_back({cube2, cube5, cube6});
  cube.push_back({cube2, cube6, cube3});
  cube.push_back({cube3, cube6, cube7});
  cube.push_back({cube3, cube7, cube4});
  cube.push_back({cube4, cube7, cube8});
  cube.push_back({cube4, cube8, cube1});
  cube.push_back({cube1, cube8, cube5});

  cube.push_back({cube5, cube6, cube7});
  cube.push_back({cube5, cube7, cube8});

  // camera
  Camera camera{
    {4, 4, 4},
    {-1, -1, -1},
    {0, 1, 0}
  };

  // projection
  float fov = 90.0f;
  float aspect = static_cast<float>(screen_width) / screen_height;
  float near = 1.0f;
  float far = 10;

  // model transform
  ModelTransform cube_transform{
    {0, 0, 0},
    {0, 0, 0},
    {1, 1, 1}
  };

  // animation: y rotation
  Animator cube_animator{
    {0, 0, 0},
    {0, 1.0f, 0},
    {0, 0, 0}
  };

  // graphics pipeline
  GraphicsPipeline graphics_pipeline{
    camera.view_matrix(),
    perspective_projection(fov, aspect, near, far),
    screen_width,
    screen_height
  }; 

  // timing
  using clock = std::chrono::steady_clock;
  auto prev_time = clock::now();
  int frame_count = 30;

  for (int i = 0; i < frame_count; ++i) {
    auto curr_time = clock::now();
    float delta_time = 
      std::chrono::duration<float>(
        curr_time - prev_time
      ).count();

    prev_time = curr_time;

    // update animation
    cube_animator.update(cube_transform, delta_time);

    // current model matrix
    Mat4 model = cube_transform.model_matrix();

    // clear frame/depth buffers
    framebuffer.clear();
    depth_buffer.clear();

    // render cube
    for (const auto& triangle : cube) {
      TriangleScreen screen_triangle = 
        graphics_pipeline.graphics_pipeline(model, triangle);
      rasterizer.draw_triangle(screen_triangle);
    }
    
    // filename
    std::ostringstream filename;
    filename << "frames/frame_" 
      << std::setfill('0') << std::setw(3) << i
      <<".ppm";

    if(!PPMWriter::write(framebuffer, filename.str())) {
      std::cerr << "file write error" << filename.str() << "\n";
      return 1;
    }

    // limit to ~30fps
    std::this_thread::sleep_for(
      std::chrono::milliseconds(32)
    );
  }

  return 0;
}
