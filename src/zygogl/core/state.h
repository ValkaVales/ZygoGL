#pragma once

// Color, lighting, global scale, screen-space drawing guards.

#include <zygo/core/types.h>
#include <zygo/math/vector/vec3.h>


namespace zygo {
namespace gl {


// ------------------------------------------------------------------------------------ Color
void setColor( uint rgb );


// ------------------------------------------------------------------------------------ Lighting
void enableLighting();
void disableLighting();
bool isLightingEnabled();

// Aims the directional light along world_dir (the direction the light TRAVELS, so (-1,-1,-2) is a sun high up and behind the camera's left shoulder).
//
// glLight with GL_POSITION stores the value transformed by the modelview matrix AT THE MOMENT OF THE CALL.
// 
// enableLighting() runs before any camera matrix exists, so its light ends up fixed in EYE space:
// it turns with the camera, and a surface keeps the same shade no matter which way it faces.
// On a height field that removes the only cue that shows which bumps are up and which are down.
// 
// Call this once per frame, AFTER Camera::updateCameraPos(), to get a light fixed in the WORLD instead.
void setLightDirection( Vector3 const & world_dir );


// ------------------------------------------------------------------------------------ setScale
// World scale (a convenient wrapper around camera().setWorldScale()).
// 
// 3D only: applied via the view matrix – correct even for rotated bodies.
// 2D primitives, text and diagrams are never scaled by it
// (the D2_CENTERED world has its own zoom - see camera().set2DView()).
void setScale( Real x_scale, Real y_scale, Real z_scale );


// ------------------------------------------------------------------------------------ ScopedNoLighting
// RAII: temporarily disables lighting.
// Does NOT touch depth testing, depth-buffer writing, matrices or the viewport.
//
// Nested guards are safe: each one saves and restores the previous state.
class ScopedNoLighting
{
public:
  ScopedNoLighting();
  ~ScopedNoLighting();

  ScopedNoLighting( ScopedNoLighting const & ) = delete;
  ScopedNoLighting & operator=( ScopedNoLighting const & ) = delete;

private:
  bool lighting_was_enabled;
};


// ------------------------------------------------------------------------------------ ScopedNoDepth
// RAII: temporarily disables depth testing and depth-buffer writing.
// Does NOT touch lighting, matrices or the viewport.
//
// Nested guards are safe: each one saves and restores the previous state.
class ScopedNoDepth
{
public:
  ScopedNoDepth();
  ~ScopedNoDepth();

  ScopedNoDepth( ScopedNoDepth const & ) = delete;
  ScopedNoDepth & operator=( ScopedNoDepth const & ) = delete;

private:
  bool depth_test_was_enabled;
  bool depth_write_was_enabled;
};


// ------------------------------------------------------------------------------------ ScopedHUD
// RAII: temporarily switches to screen coordinates:
//   (0, 0) is at the top-left,
//   X points right,
//   Y points down,
//   units are pixels.
//
// Lighting, depth testing and depth-buffer writing are disabled as well.
//
//  {
//    ScopedHUD screen;
//    print2( 10, 20, "fps: 60" );
//  } // projection, lighting and depth restored
//
// only_in_3d = true: the projection is switched only in D3 mode; in 2D modes drawing
// stays in the current projection. draw2 primitives and print2 pass this flag, so in
// D2_CENTERED they draw in world coordinates (and pan/zoom with the camera), while in
// D3 they work as a screen HUD. Pass false (the default) for output that must stay
// screen-fixed in any mode - e.g. TimeDiagram does this.
//
// Nesting is safe in any combination: one shared depth counter, only the outermost
// guard actually pushes the matrices (the GL projection stack depth is guaranteed
// to be only 2). In D2_HUD mode, where this projection is already permanent,
// nothing is pushed at all.
class ScopedHUD
{
public:
  ScopedHUD();
  ~ScopedHUD();

  ScopedHUD( ScopedHUD const & ) = delete;
  ScopedHUD & operator=( ScopedHUD const & ) = delete;

private:
  ScopedNoLighting no_lighting;
  ScopedNoDepth    no_depth;

  bool entered; // counted in the shared depth counter
  bool pushed;  // actually pushed the matrices (the outermost guard outside D2_HUD)

  int previous_matrix_mode;
  int previous_viewport[4];
};


} // namespace gl
} // namespace zygo
