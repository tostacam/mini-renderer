#include <iostream>
#include "color.h"
#include "framebuffer.h"
#include "point.h"
#include "vertex.h"
#include "ppm_writer.h"

int main() {
  FrameBuffer framebuffer(800, 600);

  Color black(0, 0, 0);
  Color red(255, 0, 0);

  framebuffer.clear(black);

  for (int i = 0; i < 200; ++i) {
    for (int j = 0; j < 150; ++j) {
      framebuffer.set_pixel(i, j, red);
    }
  }

  if (!PPMWriter::write(framebuffer, "output/test.ppm")) {
    return 1;
  }

  return 0;
}

