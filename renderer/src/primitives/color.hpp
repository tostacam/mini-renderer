#ifndef COLOR_HPP
#define COLOR_HPP

#include <cstdint>

struct Color {
private:
  uint8_t r_, g_, b_;

public:
  Color()
    : r_(0),
      g_(0),
      b_(0) {};

  Color(uint8_t r, uint8_t g, uint8_t b)
    : r_(r),
      g_(g),
      b_(b) {};

  uint8_t r() const { return r_; }
  uint8_t g() const { return g_; }
  uint8_t b() const { return b_; }

  ~Color() = default;
};

#endif
