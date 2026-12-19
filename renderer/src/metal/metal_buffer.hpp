#ifndef METAL_BUFFER_H
#define METAL_BUFFER_H

#include <cstddef>

namespace MTL {
  struct Buffer;
  struct Device;
};

struct MetalBuffer {
private:
  MTL::Buffer* buffer_ = nullptr;
  size_t size_ = 0;

public:
  MetalBuffer() = default;
  ~MetalBuffer();

  MetalBuffer(const MetalBuffer&) = delete;
  MetalBuffer& operator=(const MetalBuffer&) = delete;

  bool initialize(MTL::Device* device, size_t size);
  void shutdown();

  bool is_initialized() const;

  void* contents();
  const void* contents() const;

  size_t size() const;

  void upload(const void* data, size_t size);

  MTL::Buffer* native_buffer() const;
};

#endif
