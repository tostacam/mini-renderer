#include <iostream>
#include "color.h"
#include "framebuffer.h"
#include "ppm_writer.h"

int main() {
  FrameBuffer framebuffer(800, 600);

  Color black(0, 0, 0);
  Color red(255, 0, 0);

  framebuffer.clear(black);

  framebuffer.set_pixel(0, 0, red);
  framebuffer.set_pixel(799, 599, red);

  if (!PPMWriter::write(framebuffer, "output/test.ppm")) {
    return 1;
  }

  return 0;
}

