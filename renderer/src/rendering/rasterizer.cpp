#include "rasterizer.hpp"

void Rasterizer::draw_triangle(const TriangleScreen& triangle) {
  const Vertex2D& a = {{triangle.a.position.x, triangle.a.position.y}, triangle.a.color};
  const Vertex2D& b = {{triangle.b.position.x, triangle.b.position.y}, triangle.b.color};
  const Vertex2D& c = {{triangle.c.position.x, triangle.c.position.y}, triangle.c.color};

  // bounding box dimensions
  BoundingBox bbox; 
  bbox = calculate_bounding_box(a, b, c);
  bbox = clip_bounding_box(bbox);

  // calculating edge functions
  EdgeValues init_edge_values, move_edge_values;
  EdgeSteps edge_steps = calculate_edge_steps(a, b, c);
  init_edge_values = edge_function(a, b, c, Point{bbox.min_x, bbox.min_y});
  move_edge_values = init_edge_values;
  if (init_edge_values.abc == 0) {
    return;
  }
  
  // calculating barycentric weights
  BarycentricCoords bcoords = calculate_barycentric_coords(init_edge_values);

  for (int i = bbox.min_y; i <= bbox.max_y; ++i) {
    for (int j = bbox.min_x; j <= bbox.max_x; ++j) {
      if (is_inside_triangle(bcoords)) {
        float depth = interpolate_depth(bcoords, triangle.a, triangle.b, triangle.c);

        if (depth < depth_buffer_.get_depth(j, i)) {
          depth_buffer_.set_depth(j, i, depth);
          
          Color color = interpolate_color(bcoords, a, b, c);
          framebuffer_.set_pixel(j, i, color);
        }
        
      }
    
      // traversing x  
      move_edge_values.ab += edge_steps.x_ab;
      move_edge_values.bc += edge_steps.x_bc;
      move_edge_values.ca += edge_steps.x_ca;
      bcoords = calculate_barycentric_coords(move_edge_values);
    }

    // traversing y, back to x = 0
    init_edge_values.ab += edge_steps.y_ab;
    init_edge_values.bc += edge_steps.y_bc;
    init_edge_values.ca += edge_steps.y_ca;
    move_edge_values = init_edge_values;
    bcoords = calculate_barycentric_coords(move_edge_values);
  }
}

BoundingBox Rasterizer::calculate_bounding_box(
  const Vertex2D& a, 
  const Vertex2D& b, 
  const Vertex2D& c
){
  BoundingBox bbox;

  bbox.min_x = std::min({a.position.x, b.position.x, c.position.x});
  bbox.max_x = std::max({a.position.x, b.position.x, c.position.x});
  bbox.min_y = std::min({a.position.y, b.position.y, c.position.y});
  bbox.max_y = std::max({a.position.y, b.position.y, c.position.y});

  return bbox;
}

BoundingBox Rasterizer::clip_bounding_box(BoundingBox bbox) {
  bbox.min_x = std::max(0, bbox.min_x);
  bbox.max_x = std::min(bbox.max_x, framebuffer_.width());
  bbox.min_y = std::max(0, bbox.min_y);
  bbox.max_y = std::min(bbox.max_y, framebuffer_.height());

  return bbox;      
}

// E(A, B, P) = (Bx - Ax)(Py - Ay) - (By - Ay)(Px - Ax)
EdgeValues Rasterizer::edge_function(
  const Vertex2D& a, 
  const Vertex2D& b, 
  const Vertex2D& c, 
  Point p
) {
  EdgeValues ev;

  ev.ab = (b.position.x - a.position.x) * (p.y - a.position.y)
    - (b.position.y - a.position.y) * (p.x - a.position.x);
  ev.bc = (c.position.x - b.position.x) * (p.y - b.position.y)
    - (c.position.y - b.position.y) * (p.x - b.position.x);
  ev.ca = (a.position.x - c.position.x) * (p.y - c.position.y)
    - (a.position.y - c.position.y) * (p.x - c.position.x);
  ev.abc = (b.position.x - a.position.x) * (c.position.y - a.position.y)
    - (b.position.y - a.position.y) * (c.position.x - a.position.x);

  return ev;
}

EdgeSteps Rasterizer::calculate_edge_steps(
  const Vertex2D& a, 
  const Vertex2D& b, 
  const Vertex2D& c
){
  EdgeSteps es;

  es.x_ab = -(b.position.y - a.position.y);
  es.x_bc = -(c.position.y - b.position.y);
  es.x_ca = -(a.position.y - c.position.y);
  es.y_ab = b.position.x - a.position.x;
  es.y_bc = c.position.x - b.position.x;
  es.y_ca = a.position.x - c.position.x;

  return es;
}

bool Rasterizer::is_inside_triangle(BarycentricCoords bcoords) {
  if (bcoords.alpha >= 0 && bcoords.beta >= 0 && bcoords.gamma >= 0) {
    return true;
  }

  return false;
}

BarycentricCoords Rasterizer::calculate_barycentric_coords(EdgeValues ev) {
  BarycentricCoords bcoords;

  bcoords.alpha = static_cast<float>(ev.bc) / ev.abc;
  bcoords.beta  = static_cast<float>(ev.ca) / ev.abc;
  bcoords.gamma = static_cast<float>(ev.ab) / ev.abc;

  return bcoords;
}

Color Rasterizer::interpolate_color(
  BarycentricCoords bcoords, 
  const Vertex2D& a, 
  const Vertex2D& b, 
  const Vertex2D& c
){
  return{ 
    static_cast<uint8_t>(
      bcoords.alpha * a.color.r() + 
      bcoords.beta * b.color.r() + 
      bcoords.gamma * c.color.r()),
    static_cast<uint8_t>(
      bcoords.alpha * a.color.g() + 
      bcoords.beta * b.color.g() + 
      bcoords.gamma * c.color.g()),
    static_cast<uint8_t>(
      bcoords.alpha * a.color.b() + 
      bcoords.beta * b.color.b() + 
      bcoords.gamma * c.color.b())
  };
}

float Rasterizer::interpolate_depth(
  BarycentricCoords bcoords,
  const VertexScreen& a,
  const VertexScreen& b,
  const VertexScreen& c
){
  return (
    bcoords.alpha * a.position.z +
    bcoords.beta * b.position.z +
    bcoords.gamma * c.position.z);
}
