#include <iostream>
#include "color.h"
#include "framebuffer.h"
#include "rasterizer.h"
#include "ppm_writer.h"

int main() {
  // FrameBuffer, Rasterizer
  FrameBuffer framebuffer(800, 600);
  Rasterizer rasterizer(framebuffer);

  // basic colors
  Color black(0, 0, 0);
  Color red(255, 0, 0);
  Color green(0, 255, 0);
  Color blue(0, 0, 255);

  // background
  framebuffer.clear(black);

  // drawing square
  for (int i = 0; i < 200; ++i) {
    for (int j = 0; j < 150; ++j) {
      framebuffer.set_pixel(i, j, red);
    }
  }

  // drawing triangle
  Vertex a{{100, 100}, red};
  Vertex b{{500,150}, green};
  Vertex c{{250,450}, blue};
  rasterizer.draw_triangle(a, b, c);

  // image output
  if (!PPMWriter::write(framebuffer, "output/test.ppm")) {
    return 1;
  }

  return 0;
}

