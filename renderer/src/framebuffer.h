#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include <vector>
#include <algorithm>
#include "color.h"

#define DEFAULT_HEIGHT  600
#define DEFAULT_WIDTH   800

class FrameBuffer {
public:
  // default frame dimensions
  FrameBuffer() 
    : height(DEFAULT_HEIGHT), 
      width(DEFAULT_WIDTH),
      framebuffer(DEFAULT_HEIGHT * DEFAULT_WIDTH) {};

  // custom frame dimensions
  FrameBuffer(int w, int h) 
    : height(h), 
      width(w),
      framebuffer(h * w) {};

  ~FrameBuffer() = default;

  // clear entire framebuffer
  void clear(Color c = Color{0, 0, 0}) {
    std::fill(framebuffer.begin(), framebuffer.end(), c);
  }

  // set individual pixel
  bool set_pixel(int x, int y, Color c) {
    if (0 > x || x >= width || 0 > y || y >= height) {
      return false;
    }
    framebuffer[y * width + x] = c;
    return true;
  }

  // get individual pixel
  const Color& get_pixel(int x, int y) {
    if (0 > x || x >= width || 0 > y || y >= height) {
      throw std::out_of_range("Pixel out of bounds!");
    }
    return framebuffer[y * width + x];
  }

private:
  int height;
  int width;
  std::vector<Color> framebuffer;
};

#endif
