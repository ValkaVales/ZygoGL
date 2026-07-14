#pragma once

// Color, lighting, global scale.

#include <zygo/core/types.h>


namespace zygo {
namespace gl {


// ------------------------------------------------------------------------------------ Color
void setColor( uint rgb );


// ------------------------------------------------------------------------------------ Lighting
void enableLighting();
void disableLighting();
bool isLightingEnabled();


// ------------------------------------------------------------------------------------ setScale
// World scale (a convenient wrapper around camera().setWorldScale()).
// 
// 3D: applied via the view matrix – correct even for rotated bodies.
// 2D primitives (draw2.h): coordinates are explicitly multiplied.
// 
// Text and diagrams are never scaled.
void setScale( Real x_scale, Real y_scale, Real z_scale );


// ------------------------------------------------------------------------------------ ScopedNoLighting
// RAII: temporarily switches to screen coordinates:
//   (0, 0) is at the top-left,
//   X points right,
//   Y points down.
//
// Lighting and depth testing are temporarily disabled.
// Depth-buffer writing is disabled as well.
//
// Nested guards are safe: only the outermost one changes OpenGL state.
class ScopedNoLighting
{
public:
  ScopedNoLighting();
  ~ScopedNoLighting();

  ScopedNoLighting( ScopedNoLighting const & ) = delete;
  ScopedNoLighting & operator=( ScopedNoLighting const & ) = delete;

private:
  bool owns_state;
  bool matrices_pushed;

  bool lighting_was_enabled;
  bool depth_test_was_enabled;
  bool depth_write_was_enabled;

  int previous_matrix_mode;
  int previous_viewport[4];
};


} // namespace gl
} // namespace zygo
