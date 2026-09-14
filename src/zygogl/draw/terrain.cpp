#include <zygo/math/vector/vec3.h>
#include <zygogl/draw/terrain.h>
#include <zygogl/core/state.h>
#include <zygogl/core/glut_include.h>
#include <math.h>


namespace zygo {
namespace gl {

namespace
{
  inline Real heightAt( Real const * heights, int nx, int ny, int ix, int iy )
  {
    if ( ix < 0 )      ix = 0;
    if ( ix > nx - 1 ) ix = nx - 1;

    if ( iy < 0 )      iy = 0;
    if ( iy > ny - 1 ) iy = ny - 1;

    return heights[ iy * nx + ix ];
  }

  // Surface normal z = h(x,y) by central differences.
  // Scale corrections are no longer needed: the scale is stored in the view matrix, and normals are correctly transformed by GL itself (GL_NORMALIZE is enabled in init).
  inline Vector3 heightFieldNormal( Real const * heights, int nx, int ny, int ix, int iy, Real cell )
  {
    Real h_l = heightAt( heights, nx, ny, ix - 1, iy     );
    Real h_r = heightAt( heights, nx, ny, ix + 1, iy     );
    Real h_d = heightAt( heights, nx, ny, ix,     iy - 1 );
    Real h_u = heightAt( heights, nx, ny, ix,     iy + 1 );

    Real dzdx = ( h_r - h_l ) / ( REAL_TWO * cell );
    Real dzdy = ( h_u - h_d ) / ( REAL_TWO * cell );

    Vector3 n( -dzdx, -dzdy, REAL_ONE );
    n.normalize();

    return n;
  }

  inline Vector3 triangleNormal( Vector3 const & a, Vector3 const & b, Vector3 const & c )
  {
    Vector3 n = ( b - a ).crossProduct( c - a );

    if ( n.lengthSqr() < (Real)1e-24 )
      return Vector3( REAL_ZERO, REAL_ZERO, REAL_ONE );

    n.normalize();
    return n;
  }

  inline void vertex3( Vector3 const & p )
  {
    glVertex3d( p.x, p.y, p.z );
  }

  inline void normal3( Vector3 const & n )
  {
    glNormal3d( n.x, n.y, n.z );
  }
}

void drawPlaneXY( Real z, Real x_min, Real x_max, Real y_min, Real y_max, uint color )
{
  setColor( color );

  // We move the fill depth so that coplanar lines (drawGridXY, etc.) win the depth test.
  glEnable( GL_POLYGON_OFFSET_FILL );
  glPolygonOffset( 1.0f, 1.0f );

  glBegin( GL_QUADS );

    glNormal3d( 0.0, 0.0, 1.0 );

    glVertex3d( x_min, y_min, z );
    glVertex3d( x_max, y_min, z );
    glVertex3d( x_max, y_max, z );
    glVertex3d( x_min, y_max, z );

  glEnd();

  glDisable( GL_POLYGON_OFFSET_FILL );
}

void drawGridXY( Real z, Real x_min, Real x_max, Real y_min, Real y_max, Real step, uint color )
{
  if ( step <= REAL_ZERO )
    return;

  ScopedNoLighting no_lighting;

  setColor( color );

  // Целочисленный цикл — без накопления ошибки при сложении step.
  int x_lines = (int)( ( x_max - x_min ) / step + (Real)1.5 );
  int y_lines = (int)( ( y_max - y_min ) / step + (Real)1.5 );

  glBegin( GL_LINES );

    for ( int i = 0; i < x_lines; ++i )
    {
      Real x = x_min + i * step;

      glVertex3d( x, y_min, z );
      glVertex3d( x, y_max, z );
    }

    for ( int i = 0; i < y_lines; ++i )
    {
      Real y = y_min + i * step;

      glVertex3d( x_min, y, z );
      glVertex3d( x_max, y, z );
    }

  glEnd();
}

void drawHeightFieldPatchXY(
  Real origin_x,
  Real origin_y,
  Real cell,
  int  nx,
  int  ny,
  Real const * heights,
  int  ix0,
  int  iy0,
  int  patch_nx,
  int  patch_ny,
  uint color,
  bool smooth_normals
)
{
  if ( !heights )
    return;

  if ( nx < 2 || ny < 2 || cell <= REAL_ZERO )
    return;

  int ix_begin = ( ix0 > 0 ) ? ix0 : 0;
  int iy_begin = ( iy0 > 0 ) ? iy0 : 0;

  int ix_end = ix0 + patch_nx; // one past the last NODE
  int iy_end = iy0 + patch_ny;

  if ( ix_end > nx ) ix_end = nx;
  if ( iy_end > ny ) iy_end = ny;

  if ( ix_end - ix_begin < 2 || iy_end - iy_begin < 2 )
    return;

  setColor( color );

  glEnable( GL_POLYGON_OFFSET_FILL );
  glPolygonOffset( 1.0f, 1.0f );

  glBegin( GL_TRIANGLES );

  for ( int iy = iy_begin; iy < iy_end - 1; ++iy )
  {
    for ( int ix = ix_begin; ix < ix_end - 1; ++ix )
    {
      Real x0 = origin_x + ix       * cell;
      Real x1 = origin_x + (ix + 1) * cell;
      Real y0 = origin_y + iy       * cell;
      Real y1 = origin_y + (iy + 1) * cell;

      Real h00 = heights[ iy       * nx + ix       ];
      Real h10 = heights[ iy       * nx + (ix + 1) ];
      Real h01 = heights[ (iy + 1) * nx + ix       ];
      Real h11 = heights[ (iy + 1) * nx + (ix + 1) ];

      Vector3 p00( x0, y0, h00 );
      Vector3 p10( x1, y0, h10 );
      Vector3 p01( x0, y1, h01 );
      Vector3 p11( x1, y1, h11 );

      // First triangle: p00, p10, p11
      if ( smooth_normals )
      {
        normal3( heightFieldNormal( heights, nx, ny, ix,     iy,     cell ) );
        vertex3( p00 );

        normal3( heightFieldNormal( heights, nx, ny, ix + 1, iy,     cell ) );
        vertex3( p10 );

        normal3( heightFieldNormal( heights, nx, ny, ix + 1, iy + 1, cell ) );
        vertex3( p11 );
      } else
      {
        normal3( triangleNormal( p00, p10, p11 ) );

        vertex3( p00 );
        vertex3( p10 );
        vertex3( p11 );
      }

      // Second triangle: p00, p11, p01
      if ( smooth_normals )
      {
        normal3( heightFieldNormal( heights, nx, ny, ix,     iy,     cell ) );
        vertex3( p00 );

        normal3( heightFieldNormal( heights, nx, ny, ix + 1, iy + 1, cell ) );
        vertex3( p11 );

        normal3( heightFieldNormal( heights, nx, ny, ix,     iy + 1, cell ) );
        vertex3( p01 );
      } else
      {
        normal3( triangleNormal( p00, p11, p01 ) );

        vertex3( p00 );
        vertex3( p11 );
        vertex3( p01 );
      }
    }
  }

  glEnd();

  glDisable( GL_POLYGON_OFFSET_FILL );
}

void drawHeightFieldXY(
  Real origin_x,
  Real origin_y,
  Real cell,
  int  nx,
  int  ny,
  Real const * heights,
  uint color,
  bool smooth_normals
)
{
  drawHeightFieldPatchXY( origin_x, origin_y, cell, nx, ny, heights, 0, 0, nx, ny, color, smooth_normals );
}

void drawHeightFieldPatchWireXY(
  Real origin_x,
  Real origin_y,
  Real cell,
  int  nx,
  int  ny,
  Real const * heights,
  int  ix0,
  int  iy0,
  int  patch_nx,
  int  patch_ny,
  uint color,
  Real z_offset
)
{
  if ( !heights )
    return;

  if ( nx < 2 || ny < 2 || cell <= REAL_ZERO )
    return;

  int ix_begin = ( ix0 > 0 ) ? ix0 : 0;
  int iy_begin = ( iy0 > 0 ) ? iy0 : 0;

  int ix_end = ix0 + patch_nx;
  int iy_end = iy0 + patch_ny;

  if ( ix_end > nx ) ix_end = nx;
  if ( iy_end > ny ) iy_end = ny;

  if ( ix_end - ix_begin < 2 || iy_end - iy_begin < 2 )
    return;

  ScopedNoLighting no_lighting;

  setColor( color );

  glBegin( GL_LINES );

  // Lines along X.
  for ( int iy = iy_begin; iy < iy_end; ++iy )
  {
    for ( int ix = ix_begin; ix < ix_end - 1; ++ix )
    {
      Real x0 = origin_x + ix       * cell;
      Real x1 = origin_x + (ix + 1) * cell;
      Real y  = origin_y + iy       * cell;

      Real h0 = heights[ iy * nx + ix       ] + z_offset;
      Real h1 = heights[ iy * nx + (ix + 1) ] + z_offset;

      glVertex3d( x0, y, h0 );
      glVertex3d( x1, y, h1 );
    }
  }

  // Lines along Y.
  for ( int ix = ix_begin; ix < ix_end; ++ix )
  {
    for ( int iy = iy_begin; iy < iy_end - 1; ++iy )
    {
      Real x  = origin_x + ix       * cell;
      Real y0 = origin_y + iy       * cell;
      Real y1 = origin_y + (iy + 1) * cell;

      Real h0 = heights[ iy       * nx + ix ] + z_offset;
      Real h1 = heights[ (iy + 1) * nx + ix ] + z_offset;

      glVertex3d( x, y0, h0 );
      glVertex3d( x, y1, h1 );
    }
  }

  glEnd();
}

void drawHeightFieldWireXY(
  Real origin_x,
  Real origin_y,
  Real cell,
  int  nx,
  int  ny,
  Real const * heights,
  uint color,
  Real z_offset
)
{
  drawHeightFieldPatchWireXY( origin_x, origin_y, cell, nx, ny, heights, 0, 0, nx, ny, color, z_offset );
}

void drawHeightFieldXY(
  Real origin_x,
  Real origin_y,
  Real cell,
  int  nx,
  int  ny,
  std::vector<Real> const & heights,
  uint color,
  bool smooth_normals
)
{
  if ( (int)heights.size() < nx * ny )
    return;

  drawHeightFieldXY( origin_x, origin_y, cell, nx, ny, heights.data(), color, smooth_normals );
}

void drawHeightFieldWireXY(
  Real origin_x,
  Real origin_y,
  Real cell,
  int  nx,
  int  ny,
  std::vector<Real> const & heights,
  uint color,
  Real z_offset
)
{
  if ( (int)heights.size() < nx * ny )
    return;

  drawHeightFieldWireXY( origin_x, origin_y, cell, nx, ny, heights.data(), color, z_offset );
}

} // namespace gl
} // namespace zygo
