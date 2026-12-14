#include <iostream>
#include "color.h"
#include "framebuffer.h"
#include "rasterizer.h"
#include "ppm_writer.h"

#include "math/vec3.h"
#include "math/vec4.h"
#include "math/mat4.h"

#include "math/camera.h"
#include "math/projection.h"
#include "viewport.h"

int main() {
  // FrameBuffer, Rasterizer
  FrameBuffer framebuffer(800, 600);
  Rasterizer rasterizer(framebuffer);

  // basic colors
  Color black(0, 0, 0);
  Color magenta(255, 0, 255);
  Color red(255, 0, 0);
  Color green(0, 255, 0);
  Color blue(0, 0, 255);

  // background
  framebuffer.clear(black);

  // drawing square
  for (int i = 0; i < 150; ++i) {
    for (int j = 0; j < 200; ++j) {
      framebuffer.set_pixel(i, j, magenta);
    }
  }
  
  // drawing triangle
  Vertex a{{100, 100}, red};
  Vertex b{{500, 150}, green};
  Vertex c{{250, 450}, blue};
  rasterizer.draw_triangle(a, b, c);

  // image output
  if (!PPMWriter::write(framebuffer, "output/test.ppm")) {
    return 1;
  }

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
  Mat4 p_projection = perspective_projection(fov, aspect, near, far);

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






  return 0;
}
