#ifndef PPM_WRITER_H
#define PPM_WRITER_H

#include <fstream>
#include <iostream>
#include "framebuffer.h"

class PPMWriter {
public:
  static bool write(const FrameBuffer& framebuffer, const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);

    if (!file.is_open()) {
      std::cerr << "failed to open: " << filename << "\n";
      return false;
    }

    // header
    file << "P6\n";
    file << framebuffer.width() << " "
      << framebuffer.height() << "\n";
    file << "255\n";

    // data
    for (int y = 0; y < framebuffer.height(); ++y) {
      for (int x = 0; x < framebuffer.width(); ++x) {
        const Color& pixel = framebuffer.get_pixel(x, y);

        const char rgb[]= {
          static_cast<char>(pixel.r()),
          static_cast<char>(pixel.g()),
          static_cast<char>(pixel.b())
        };

        file.write(rgb, sizeof(rgb));
      }
    }

    return file.good();
  }
};
#endif
