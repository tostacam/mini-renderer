#include <iostream>
#include "primitives/color.h"
#include "math/all_math.h"
#include "scene/camera.h"
#include "rendering/all_rendering.h"
#include "io/ppm_writer.h"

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
    {0, 5, 5},
    {0, -0.707, -0.707},
    {0, 1, 0}
  };

  // projection
  float fov = 90.0f;
  float aspect = static_cast<float>(screen_width) / screen_height;
  float near = 1.0f;
  float far = 10;

  // graphics pipeline
  GraphicsPipeline graphics_pipeline{
    camera.view_matrix(),
    perspective_projection(fov, aspect, near, far),
    screen_width,
    screen_height
  }; 

  // draw triangles
  TriangleScreen screen_triangle;
  for (auto model_triangle : cube) {
    screen_triangle = graphics_pipeline.graphics_pipeline(model_triangle);
    rasterizer.draw_triangle(screen_triangle);
  }

  // image output
  if (!PPMWriter::write(framebuffer, "test.ppm")) {
    return 1;
  } 

  return 0;
}
