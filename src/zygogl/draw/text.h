#pragma once

// Text (bitmap and stroke) and text ortho-projection.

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


// ------------------------------------------------------------------------------------ ScopedTextOrtho
// RAII: switches the projection to pixel ortho "for text" and disables lighting;
// in the destructor, it returns everything to the previous state.
//
//  {
//    ScopedTextOrtho text_mode;
//    print2( 10, 20, "fps: 60" );
//  } // projection and lighting restored
//
// Nesting is safe (only the outer guard is actually pushed — the projection stack depth in GL is guaranteed to be only 2).
// In D2_NORMAL mode, where this projection is already constant, it does nothing extra.
class ScopedTextOrtho
{
public:
  ScopedTextOrtho();
  ~ScopedTextOrtho();

  ScopedTextOrtho( ScopedTextOrtho const & ) = delete;
  ScopedTextOrtho & operator=( ScopedTextOrtho const & ) = delete;

private:
  ScopedNoLighting no_lighting;
  bool             pushed;
};


// ------------------------------------------------------------------------------------ 'print' text methods
// Print in screen coordinates (text ortho is required - see ScopedTextOrtho).
// Color is the current one: set it with setColor() BEFORE calling it.
void print2( Real x, Real y     , char const * text, Font font = Font::Bitmap9x15, Align align = Align::Left );
void print2( Vector2 const & pos, char const * text, Font font = Font::Bitmap9x15, Align align = Align::Left );

// Print bitmap text at a 3D point (in current matrices, without switching).
void print3( Vector3 const & pos, char const * text, Font font = Font::Bitmap9x15 );

// Line width: in pixels for bitmap fonts, in stroke units for Stroke.
int textWidth( char const * text, Font font = Font::Bitmap9x15 );

// 3D vector text (scalable).
// Orientation: the text "stands" in a vertical plane.
void printStroke( Vector3 const & pos, char const * text, Real scale = (Real)0.005 );

} // namespace gl
} // namespace zygo
