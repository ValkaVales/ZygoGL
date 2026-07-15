#pragma once

// Text (bitmap and stroke).
// The screen-projection guard (ScopedScreenOrtho) lives in core/state.h.

#include <zygo/math/vector/vec2.h>
#include <zygo/math/vector/vec3.h>
#include <zygogl/core/state.h>


namespace zygo {
namespace gl {

enum class Font
{
  Bitmap8x13,
  Bitmap9x15,
  Helvetica10,
  Helvetica12,
  Helvetica18,
  TimesRoman10,
  TimesRoman24,
  Stroke          // vector font, drawn using printStroke()
};

enum class Align
{
  Left,
  Right
};


// ------------------------------------------------------------------------------------ 'print' text methods
// Print 2D text.
// In 2D modes it draws in the current projection (D2_HUD: screen pixels; D2_CENTERED: world coordinates - handy for labeling plots).
// In D3 it switches to the screen ortho by itself and works as a HUD.
// For text that must stay screen-fixed in ANY mode, wrap the call in ScopedScreenOrtho.
// Color is the current one: set it with setColor() BEFORE calling it.
void printHUD( Real x, Real y     , char const * text, Font font = Font::Bitmap9x15, Align align = Align::Left );
void printHUD( Vector2 const & pos, char const * text, Font font = Font::Bitmap9x15, Align align = Align::Left );

void printWorld2( Real x, Real y     , char const* text, Font font = Font::Bitmap9x15, Align align = Align::Left );
void printWorld2( Vector2 const & pos, char const* text, Font font = Font::Bitmap9x15, Align align = Align::Left );

// Print bitmap text at a 3D point (in current matrices, without switching).
void print3( Vector3 const & pos, char const * text, Font font = Font::Bitmap9x15 );

// Line width: in pixels for bitmap fonts, in stroke units for Stroke.
int textWidth( char const * text, Font font = Font::Bitmap9x15 );

// 3D vector text (scalable).
// Orientation: the text "stands" in a vertical plane.
void printStroke( Vector3 const & pos, char const * text, Real scale = (Real)0.005 );

} // namespace gl
} // namespace zygo
