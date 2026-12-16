#pragma once

#ifndef PROJECTION_H
#define PROJECTION_H

#include "all_math.h"

Mat4 perspective_projection(
  float fov, 
  float aspect, 
  float near, 
  float far);

#endif