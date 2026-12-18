#define NS_PRIVATE_IMPLEMENTATION
#define CA_PRIVATE_IMPLEMENTATION
#define MTL_PRIVATE_IMPLEMENTATION

#include <Foundation/Foundation.hpp>
#include <Metal/Metal.hpp>
#include <QuartzCore/QuartzCore.hpp>
#include "metal_context.hpp"

#include <iostream>

MetalContext::~MetalContext() {
  shutdown();
}

bool MetalContext::initialize() {
  if (is_initialized()) {
    return true;
  }

  // Acquire GPU device.
  device_ = MTL::CreateSystemDefaultDevice();

  if (!device_) {
    std::cerr << "Failed to initialize Metal device\n";
    return false;
  }

  std::cout << "GPU: "
    << device_->name()->utf8String()
    << '\n';

  // Create command queue.
  command_queue_ = device_->newCommandQueue();

  if (!command_queue_) {
    std::cerr << "Failed to create Metal command queue\n";
    shutdown();
    return false;
  }

  std::cout << "Metal command queue initialized\n";

  return true;
}

void MetalContext::shutdown() {
  if (command_queue_) {
    command_queue_->release();
    command_queue_ = nullptr;
  }

  if (device_) {
    device_->release();
    device_ = nullptr;
  }
}

bool MetalContext::is_initialized() const {
  return device_ != nullptr && command_queue_ != nullptr;
}

MTL::Device* MetalContext::device() const {
  return device_;
}

MTL::CommandQueue* MetalContext::command_queue() const {
  return command_queue_;
}
