#ifndef METAL_CONTEXT_H
#define METAL_CONTEXT_H

namespace MTL {
  class Device;
  class CommandQueue;
}

class MetalContext {
public:
  MetalContext() = default;
  ~MetalContext();

  MetalContext(const MetalContext&) = delete;
  MetalContext& operator=(const MetalContext&) = delete;

  bool initialize();
  void shutdown();

  bool is_initialized() const;

  MTL::Device* device() const;
  MTL::CommandQueue* command_queue() const;

private:
  MTL::Device* device_ = nullptr;
  MTL::CommandQueue* command_queue_ = nullptr;
};

#endif
