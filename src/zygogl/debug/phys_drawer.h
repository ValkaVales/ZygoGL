#pragma once

// ZygoGL implementation of the physics debug-draw interface.
// This file lives OUTSIDE ZygoCore on purpose: the physics engine must not depend on graphics.
// Not included from zygogl.h - include it directly in the app that draws the simulation.
//
// gl::PhysDrawer phys_draw;
// robot.draw( phys_draw );
// world.draw( phys_draw );
// terrain.draw( phys_draw );

#include <zygo/physics/i_physics_drawer.h>


namespace zygo {
namespace gl {

class PhysDrawer : public phys::IPhysicsDrawer
{
public:
  void line( Vector3 const & p1, Vector3 const & p2, uint color ) const override;

  void box     ( Vector3 const & center, Quaternion const & rot, double x_size, double y_size, double z_size, uint color ) const override;
  void sphere  ( Vector3 const & center, double radius, uint color ) const override;
  void cylinder( Vector3 const & center, Quaternion const & rot, double radius, double height, uint color ) const override;
  void capsule ( Vector3 const & center, Quaternion const & rot, double radius, double cylinder_length, uint color ) const override;

  void planeXY( double z, double x_min, double x_max, double y_min, double y_max, uint color ) const override;
  void gridXY ( double z, double x_min, double x_max, double y_min, double y_max, double step, uint color ) const override;

  void heightFieldXY( double origin_x, double origin_y, double cell, int nx, int ny, std::vector<double> const & heights, uint fill_color, uint wire_color ) const override;
};

} // namespace gl
} // namespace zygo
