#include <Metal/Metal.hpp>

#include <iostream>
#include <cstring>

#include "metal_buffer.hpp"

MetalBuffer::~MetalBuffer() {
  shutdown();
}

bool MetalBuffer::initialize(MTL::Device* device, size_t size) {
  if (!device || size == 0) {
    return false;
  }

  shutdown();

  buffer_ = device->newBuffer(
    size,
    MTL::ResourceStorageModeShared    
  );
  size_ = size;

  if (!buffer_) {
    std::cerr << "Can't allocate buffer\n";
    return false;
  }

  return true;
}

void MetalBuffer::shutdown() {
  if (buffer_) {
    buffer_->release();
    buffer_ = nullptr;
  }

  size_ = 0;
}

bool MetalBuffer::is_initialized() const {
  return buffer_ != nullptr;
}

void* MetalBuffer::contents() {
  return buffer_ ? buffer_->contents() : nullptr;
}

const void* MetalBuffer::contents() const {
  return buffer_ ? buffer_->contents() : nullptr;
}

size_t MetalBuffer::size() const {
  return size_;
}

void MetalBuffer::upload(const void* data, size_t size) {
  if (!buffer_ || !data || size == 0 || size > size_) {
    return;
  }

  std::memcpy(contents(), data, size);
}

MTL::Buffer* MetalBuffer::native_buffer() const {
  return buffer_;
}
