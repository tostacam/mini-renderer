#pragma once

#ifndef PROJECTION_HPP
#define PROJECTION_HPP

#include "all_math.hpp"

Mat4 perspective_projection(
  float fov, 
  float aspect, 
  float near, 
  float far);

#endif
