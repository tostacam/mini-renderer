#pragma once

#ifndef FRAMEBUFFER_HPP
#define FRAMEBUFFER_HPP

#include <vector>
#include <algorithm>
#include "../primitives/color.hpp"

#define DEFAULT_HEIGHT  600
#define DEFAULT_WIDTH   800

class FrameBuffer {
public:
  // default frame dimensions
  FrameBuffer() 
    : height_(DEFAULT_HEIGHT), 
      width_(DEFAULT_WIDTH),
      framebuffer_(DEFAULT_HEIGHT * DEFAULT_WIDTH) {};

  // custom frame dimensions
  FrameBuffer(int w, int h) 
    : height_(h), 
      width_(w),
      framebuffer_(h * w) {};

  ~FrameBuffer() = default;

  // clear entire framebuffer
  void clear(Color c = Color{0, 0, 0}) {
    std::fill(framebuffer_.begin(), framebuffer_.end(), c);
  }

  // set individual pixel
  bool set_pixel(int x, int y, Color c) {
    if (0 > x || x >= width_ || 0 > y || y >= height_) {
      return false;
    }
    framebuffer_[y * width_ + x] = c;
    return true;
  }

  int width() const {
    return width_;
  }

  int height() const {
    return height_;
  }

  // get individual pixel
  const Color& get_pixel(int x, int y) const {
    if (0 > x || x >= width_ || 0 > y || y >= height_) {
      throw std::out_of_range("Pixel out of bounds!");
    }
    return framebuffer_[y * width_ + x];
  }

private:
  int height_;
  int width_;
  std::vector<Color> framebuffer_;
};

#endif
