#include <zygogl/debug/phys_drawer.h>
#include <zygogl/draw/draw3.h>
#include <zygogl/draw/terrain.h>


namespace zygo {
namespace gl {

namespace
{
  // The wireframe is drawn slightly above the surface to avoid z-fighting.
  const Real HEIGHT_FIELD_WIRE_Z_OFFSET = (Real)1e-4;
}


void PhysDrawer::line( Vector3 const & p1, Vector3 const & p2, uint color ) const
{
  drawLine3( p1, p2, color );
}

void PhysDrawer::box( Vector3 const & center, Quaternion const & rot, double x_size, double y_size, double z_size, uint color ) const
{
  drawBox( center, rot, x_size, y_size, z_size, color );
}

void PhysDrawer::sphere( Vector3 const & center, double radius, uint color ) const
{
  drawSphere( center, radius, color );
}

void PhysDrawer::cylinder( Vector3 const & center, Quaternion const & rot, double radius, double height, uint color ) const
{
  drawCylinder( center, rot, radius, height, color );
}

void PhysDrawer::capsule( Vector3 const & center, Quaternion const & rot, double radius, double cylinder_length, uint color ) const
{
  drawCapsule( center, rot, radius, cylinder_length, color );
}

void PhysDrawer::planeXY( double z, double x_min, double x_max, double y_min, double y_max, uint color ) const
{
  drawPlaneXY( z, x_min, x_max, y_min, y_max, color );
}

void PhysDrawer::gridXY( double z, double x_min, double x_max, double y_min, double y_max, double step, uint color ) const
{
  drawGridXY( z, x_min, x_max, y_min, y_max, step, color );
}

void PhysDrawer::heightFieldXY( double origin_x, double origin_y, double cell, int nx, int ny, std::vector<double> const & heights, uint fill_color, uint wire_color ) const
{
  drawHeightFieldXY    ( origin_x, origin_y, cell, nx, ny, heights, fill_color );
  drawHeightFieldWireXY( origin_x, origin_y, cell, nx, ny, heights, wire_color, HEIGHT_FIELD_WIRE_Z_OFFSET );
}

} // namespace gl
} // namespace zygo
