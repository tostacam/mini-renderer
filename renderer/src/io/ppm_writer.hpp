#ifndef PPM_WRITER_HPP
#define PPM_WRITER_HPP

#include <fstream>
#include <iostream>
#include "../rendering/all_rendering.hpp"

class PPMWriter {
public:
  static bool write(const FrameBuffer& framebuffer, const std::string& filename) {
    std::ofstream file(filename, std::ios::binary);

    if (!file.is_open()) {
      std::cerr << "failed to open: " << filename << "\n";
      return false;
    }

    // header
    std::string header =
      "P6\n" +
      std::to_string(framebuffer.width()) + " " +
      std::to_string(framebuffer.height()) + "\n255\n";

    // setting contiguous block of memory
    const int pixel_count = framebuffer.width() * framebuffer.height();
    std::vector<unsigned char> output;
    output.reserve(header.size() + pixel_count * 3);

    // file: header
    for (unsigned char byte : header) {
      output.push_back(byte);
    }

    // serialize data
    for (int y = 0; y < framebuffer.height(); ++y) {
      for (int x = 0; x < framebuffer.width(); ++x) {
        const Color& pixel = framebuffer.get_pixel(x, y);

        output.push_back(pixel.r());
        output.push_back(pixel.g());
        output.push_back(pixel.b());
      }
    }

    // file: data
    file.write(
      reinterpret_cast<const char*>(output.data()),
      static_cast<std::streamsize>(output.size())
    );

    return file.good();
  }
};
#endif
