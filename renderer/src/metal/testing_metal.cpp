#define NS_PRIVATE_IMPLEMENTATION
#define CA_PRIVATE_IMPLEMENTATION
#define MTL_PRIVATE_IMPLEMENTATION

#include <Foundation/Foundation.hpp>
#include <Metal/Metal.hpp>
#include <QuartzCore/QuartzCore.hpp>

#include <iostream>

int main() {
  MTL::Device* device = MTL::CreateSystemDefaultDevice();

  if (!device) {
    std::cerr << "Can't initialize GPU\n";
    return 1;
  }  

  std::cout << "GPU: " << device->name()->utf8String() << '\n';
  
  device->release();
}
