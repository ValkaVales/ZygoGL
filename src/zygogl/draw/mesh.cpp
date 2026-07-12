#include <zygogl/draw/mesh.h>
#include <zygogl/core/glut_include.h>
#include <stddef.h>
#include <math.h>


namespace zygo {
namespace gl {

Mesh Mesh::fromTriangles( std::vector<TriangleWithNormal> const & triangles, Vector3 const & shift, Real scale )
{
  Mesh mesh;
  mesh.vertices.reserve( triangles.size() * 3 );

  for ( size_t t = 0; t < triangles.size(); ++t )
  {
    TriangleWithNormal const & tri = triangles[t];

    for ( int i = 0; i < 3; ++i )
    {
      Vector3 p = ( tri.points[i] + shift ) * scale;

      VertexPNC v;

      v.pos[0] = (float)p.x;
      v.pos[1] = (float)p.y;
      v.pos[2] = (float)p.z;

      v.normal[0] = (float)tri.normal.x;
      v.normal[1] = (float)tri.normal.y;
      v.normal[2] = (float)tri.normal.z;

      v.color[0] = fabsf( (float)tri.normal.x );
      v.color[1] = fabsf( (float)tri.normal.y );
      v.color[2] = fabsf( (float)tri.normal.z );
      v.color[3] = 1.0f;

      mesh.vertices.push_back( v );
    }
  }

  return mesh;
}

void Mesh::draw() const
{
  if ( vertices.empty() )
    return;

  char const * base = (char const *)&vertices[0];

  glEnableClientState( GL_VERTEX_ARRAY );
  glEnableClientState( GL_NORMAL_ARRAY );
  glEnableClientState( GL_COLOR_ARRAY );

  glVertexPointer( 3, GL_FLOAT, sizeof( VertexPNC ), base + offsetof( VertexPNC, pos    ) );
  glNormalPointer(    GL_FLOAT, sizeof( VertexPNC ), base + offsetof( VertexPNC, normal ) );
  glColorPointer ( 4, GL_FLOAT, sizeof( VertexPNC ), base + offsetof( VertexPNC, color  ) );

  glDrawArrays( GL_TRIANGLES, 0, (GLsizei)vertices.size() );

  glDisableClientState( GL_COLOR_ARRAY );
  glDisableClientState( GL_NORMAL_ARRAY );
  glDisableClientState( GL_VERTEX_ARRAY );
}

} // namespace gl
} // namespace zygo
