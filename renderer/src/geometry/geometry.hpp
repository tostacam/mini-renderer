#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include "../math/all_math.hpp"

// geometry
struct Point {
  int x;
  int y;
};

struct Vertex2D {
  Point position;
  Color color;
};

struct Vertex3D {
  Vec3 position;
  Color color;
};

struct Triangle2D {
  Vertex2D a;
  Vertex2D b;
};

struct Triangle3D {
  Vertex3D a;
  Vertex3D b;
  Vertex3D c;
};

// clip geometry
struct VertexClip {
  Vec4 position;
  Color color;
};

struct TriangleClip {
  VertexClip a;
  VertexClip b;
  VertexClip c;
};

// screen geometry
struct ScreenPoint {
  int x;
  int y;
  float z; // depth
};

struct VertexScreen {
  ScreenPoint position;
  Color color;
};

struct TriangleScreen {
  VertexScreen a;
  VertexScreen b;
  VertexScreen c;
};

#endif
