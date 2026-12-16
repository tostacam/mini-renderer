#include <iostream>
#include "primitives/color.h"
#include "rendering/framebuffer.h"
#include "rendering/rasterizer.h"
#include "io/ppm_writer.h"

#include "math/vec3.h"
#include "math/vec4.h"
#include "math/mat4.h"

#include "scene/camera.h"
#include "math/projection.h"

#include "rendering/graphics_pipeline.h"

int main() {
  // Screen Size
  int screen_width = 800;
  int screen_height = 600;

  // FrameBuffer, Rasterizer
  FrameBuffer framebuffer(screen_width, screen_height);
  Rasterizer rasterizer(framebuffer);

  // basic colors
  Color black(0, 0, 0);
  Color magenta(255, 0, 255);
  Color red(255, 0, 0);
  Color green(0, 255, 0);
  Color blue(0, 0, 255);

  // background
  framebuffer.clear(black);
  
  // triangle
  Vertex3D a{{-1, 0, 0}, red};
  Vertex3D b{{0, 1, 0}, green};
  Vertex3D c{{1, 0, 0}, blue};
  Triangle3D model_triangle{a, b, c};

  // camera
  Camera camera{
    {0, 0, 5},
    {0, 0, -1},
    {0, 1, 0}
  };

  // projection
  float fov = 90.0f;
  float aspect = 1.0f;
  float near = 1.0f;
  float far = 10;

  // graphics pipeline
  GraphicsPipeline graphics_pipeline{
    camera.view_matrix(),
    perspective_projection(fov, aspect, near, far),
    screen_width,
    screen_height
  }; 

  // transform
  TriangleScreen screen_triangle = graphics_pipeline.graphics_pipeline(model_triangle);

  // draw triangle
  rasterizer.draw_triangle(screen_triangle);

  // image output
  if (!PPMWriter::write(framebuffer, "test.ppm")) {
    return 1;
  }

  /*

  // world point
  Vec4 p_world{1, 0, 0, 1};

  Vec4 p_camera = (camera.view_matrix() * p_world);
  Vec4 p_clip = p_projection * p_camera;
  Vec4 p_ndc = ndc(p_clip);

  p_camera.print();
  p_projection.print();
  p_clip.print();
  p_ndc.print();

  ScreenPoint sc_p;
  std::cout << "\nndc test:\n";

  p_ndc = Vec4{-1, 1, 0, 1};
  sc_p = ndc_to_screen(p_ndc, 800, 600);
  std::cout << "ndc: ";
  p_ndc.print();
  std::cout << "sc: {" << sc_p.x << ", " << sc_p.y << ", " << sc_p.z << "}\n";

  p_ndc = Vec4{1, 1, 0, 1};
  sc_p = ndc_to_screen(p_ndc, 800, 600);
  std::cout << "ndc: ";
  p_ndc.print();
  std::cout << "sc: {" << sc_p.x << ", " << sc_p.y << ", " << sc_p.z << "}\n";

  p_ndc = Vec4{-1, -1, 0, 1};
  sc_p = ndc_to_screen(p_ndc, 800, 600);
  std::cout << "ndc: ";
  p_ndc.print();
  std::cout << "sc: {" << sc_p.x << ", " << sc_p.y << ", " << sc_p.z << "}\n";

  p_ndc = Vec4{1, -1, 0, 1};
  sc_p = ndc_to_screen(p_ndc, 800, 600);
  std::cout << "ndc: ";
  p_ndc.print();
  std::cout << "sc: {" << sc_p.x << ", " << sc_p.y << ", " << sc_p.z << "}\n";

  p_ndc = Vec4{0, 0, 0.5, 1};
  sc_p = ndc_to_screen(p_ndc, 800, 600);
  std::cout << "ndc: ";
  p_ndc.print();
  std::cout << "sc: {" << sc_p.x << ", " << sc_p.y << ", " << sc_p.z << "}\n";

  */

  return 0;
}
