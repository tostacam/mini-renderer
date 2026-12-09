#include <iostream>
#include "color.h"
#include "framebuffer.h"

int main() {

  FrameBuffer framebuffer(800, 600);
  Color black(0, 0, 0);
  Color red(255, 0, 0);

  framebuffer.clear(black);
  framebuffer.set_pixel(799, 599, red);

  Color p1, p2;
  p1 = framebuffer.get_pixel(0, 0);
  framebuffer.set_pixel(0, 0, red);
  p2 = framebuffer.get_pixel(0, 0);

  std::cout << "pixel 1: " 
    << static_cast<int>(p1.r) << ", "
    << static_cast<int>(p1.g) << ", "
    << static_cast<int>(p1.b) << "\n"
    << "pixel 2: "
    << static_cast<int>(p2.r) << ", "
    << static_cast<int>(p2.g) << ", "
    << static_cast<int>(p2.b) << "\n";

  std::cout << "rendering...";
}

