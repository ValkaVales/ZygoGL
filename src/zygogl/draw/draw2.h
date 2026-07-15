#pragma once

// 2D primitives.
// In 2D camera modes we draw in the current projection:
//   D2_HUD      - screen pixels, (0,0) top-left, Y down;
//   D2_CENTERED - world coordinates, (0,0) at the view center, Y up (pan/zoom with the camera).
// In D3 mode we switch to the screen ortho by themselves and work as a HUD.
// The world scale (setScale) does not affect them.

#include <zygo/math/vector/vec2.h>
#include <zygogl/core/state.h>
#include <vector>


namespace zygo {
namespace gl {

const Real DEFAULT_PIXEL_SIZE = (Real)10.0;


void putPixel2( Real x, Real y, uint color, Real size = DEFAULT_PIXEL_SIZE );

void drawLine2( Real x1, Real y1, Real x2, Real y2, uint color );
void drawLine2( Vector2 const & p1, Vector2 const & p2, uint color );


// ------------------------------------------------------------------------------------ LineStrip2
// RAII line-strip builder. It uses the same coordinate rules as the other 2D primitives:
//   D2_HUD      - screen pixels;
//   D2_CENTERED - 2D world coordinates;
//   D3          - screen HUD coordinates.
//
// Construction starts GL_LINE_STRIP; destruction always calls glEnd().
// Do not call OpenGL state-changing functions while a LineStrip2 object is alive.
//
//  {
//    LineStrip2 line( x0, y0, COLOR_WHITE );
//    line.add( x1, y1 );
//    line.add( x2, y2 );
//  }
class LineStrip2
{
public:
  explicit LineStrip2( uint color );
  LineStrip2( Real x, Real y, uint color );
  LineStrip2( Vector2 const & first_point, uint color );
  ~LineStrip2();

  LineStrip2( LineStrip2 const & ) = delete;
  LineStrip2 & operator=( LineStrip2 const & ) = delete;

  void add( Real x, Real y );
  void add( Vector2 const & point );

private:
  ScopedScreenOrtho screen;
};


//
void drawRect2( Real x1, Real y1  , Real x2, Real y2  , uint color );
void drawRect2( Vector2 const & p1, Vector2 const & p2, uint color );

void fillRect2( Real x1, Real y1  , Real x2, Real y2  , uint color );
void fillRect2( Vector2 const & p1, Vector2 const & p2, uint color );

void fillCircle2( Real x, Real y   , Real r, uint color, int vertex_count = 20 );
void fillCircle2( Vector2 const & p, Real r, uint color, int vertex_count = 20 );

void drawPath2( Vector2 const * const * points, int points_count, uint color );
void drawPath2( std::vector<Vector2> const & points, uint color );

} // namespace gl
} // namespace zygo
