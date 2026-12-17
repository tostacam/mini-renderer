#pragma once

#ifndef DEPTH_BUFFER_HPP
#define DEPTH_BUFFER_HPP

#include <vector>

struct DepthBuffer {
private:
  int width_;
  int height_;
  std::vector<float> depth_data_;

public:
  DepthBuffer(int w, int h) 
    : width_(w), 
      height_(h),
      depth_data_(h * w) 
  {
    std::fill(depth_data_.begin(), depth_data_.end(), 1.0f);    
  }

  void clear() {
    std::fill(depth_data_.begin(), depth_data_.end(), 1.0f); 
  }

  float get_depth(int x, int y) const {
    return depth_data_[y * width_ + x];
  }

  bool set_depth(int x, int y, float z) {
    if (0 >x || x >= width_ || 0 > y || y >= height_) {
      return false;
    }
    depth_data_[y * width_ + x] = z;
    return true;
  }

  int width() const {
    return width_;
  }

  int height() const {
    return height_;
  }
};

#endif
