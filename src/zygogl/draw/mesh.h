#pragma once

// Mesh with data in a vertex array (owned via std::vector,

#include <zygo/math/vector/vec3.h>
#include <zygo/geometry/primitive/triangle_with_normal.h>
#include <vector>


namespace zygo {
namespace gl {

struct VertexPNC
{
  float pos   [3];
  float normal[3];
  float color [4];
};

class Mesh
{
public:
  Mesh() {}

  // Vertex color is taken from the module of normal.
  static Mesh fromTriangles(
    std::vector<TriangleWithNormal> const & triangles,
    Vector3 const & shift = Vector3( REAL_ZERO, REAL_ZERO, REAL_ZERO ),
    Real scale = REAL_ONE
  );

  void draw() const;

  bool empty() const { return vertices.empty(); }
  uint vertexCount() const { return (uint)vertices.size(); }

private:
  std::vector<VertexPNC> vertices;
};

} // namespace gl
} // namespace zygo
