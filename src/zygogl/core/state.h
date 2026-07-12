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
// RAII: Temporarily turns off the lighting (if it was on) and returns it to what it was.
class ScopedNoLighting
{
public:
  ScopedNoLighting();
  ~ScopedNoLighting();

  ScopedNoLighting( ScopedNoLighting const & ) = delete;
  ScopedNoLighting & operator=( ScopedNoLighting const & ) = delete;

private:
  bool was_enabled;
};


} // namespace gl
} // namespace zygo
