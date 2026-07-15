#include <zygogl/draw/draw2.h>
#include <zygogl/core/state.h>
#include <zygogl/core/glut_include.h>
#include <math.h>


namespace zygo {
namespace gl {

namespace
{
  // Primitives draw in the current projection in 2D modes and switch to the screen ortho only in D3 (see ScopedScreenOrtho in core/state.h).
  const bool ONLY_IN_3D = true;
}


void putPixel2( Real x, Real y, uint color, Real size )
{
  ScopedScreenOrtho screen( ONLY_IN_3D );

  glPointSize( (GLfloat)size );
  setColor( color );

  glBegin( GL_POINTS );
    glVertex2d( x, y );
  glEnd();
}

void drawLine2( Real x1, Real y1, Real x2, Real y2, uint color )
{
  ScopedScreenOrtho screen( ONLY_IN_3D );

  setColor( color );

  glBegin( GL_LINES );
    glVertex2d( x1, y1 );
    glVertex2d( x2, y2 );
  glEnd();
}

void drawLine2( Vector2 const & p1, Vector2 const & p2, uint color )
{
  drawLine2( p1.x, p1.y, p2.x, p2.y, color );
}

// ------------------------------------------------------------------------------------ LineStrip2
LineStrip2::LineStrip2( uint color )
  : screen( ONLY_IN_3D )
{
  setColor( color );
  glBegin( GL_LINE_STRIP );
}

LineStrip2::LineStrip2( Real x, Real y, uint color )
  : LineStrip2( color )
{
  add( x, y );
}

LineStrip2::LineStrip2( Vector2 const & first_point, uint color )
  : LineStrip2( first_point.x, first_point.y, color )
{
}

LineStrip2::~LineStrip2()
{
  glEnd();
}

void LineStrip2::add( Real x, Real y )
{
  glVertex2d( x, y );
}

void LineStrip2::add( Vector2 const & point )
{
  add( point.x, point.y );
}

void drawRect2( Real x1, Real y1, Real x2, Real y2, uint color )
{
  ScopedScreenOrtho screen( ONLY_IN_3D );

  setColor( color );

  glBegin( GL_LINE_LOOP );
    glVertex2d( x1, y1 );
    glVertex2d( x2, y1 );
    glVertex2d( x2, y2 );
    glVertex2d( x1, y2 );
  glEnd();
}

void drawRect2( Vector2 const & p1, Vector2 const & p2, uint color )
{
  drawRect2( p1.x, p1.y, p2.x, p2.y, color );
}

void fillRect2( Real x1, Real y1, Real x2, Real y2, uint color )
{
  ScopedScreenOrtho screen( ONLY_IN_3D );

  setColor( color );

  glBegin( GL_QUADS );
    glVertex2d( x1, y1 );
    glVertex2d( x2, y1 );
    glVertex2d( x2, y2 );
    glVertex2d( x1, y2 );
  glEnd();
}

void fillRect2( Vector2 const & p1, Vector2 const & p2, uint color )
{
  fillRect2( p1.x, p1.y, p2.x, p2.y, color );
}

void fillCircle2( Real x, Real y, Real r, uint color, int vertex_count )
{
  ScopedScreenOrtho screen( ONLY_IN_3D );

  setColor( color );

  glBegin( GL_TRIANGLE_FAN );
    glVertex2d( x, y );

    for ( int i = 0; i <= vertex_count; ++i )
    {
      Real angle = PI_MUL_2 * i / vertex_count;
      glVertex2d( x + r * cos( angle ), y + r * sin( angle ) );
    }
  glEnd();
}

void fillCircle2( Vector2 const & p, Real r, uint color, int vertex_count )
{
  fillCircle2( p.x, p.y, r, color, vertex_count );
}

void drawPath2( Vector2 const * const * points, int points_count, uint color )
{
  if ( !points || points_count < 2 )
    return;

  LineStrip2 line( *points[0], color );
  for ( int i = 1; i < points_count; ++i )
    line.add( *points[i] );
}

void drawPath2( std::vector<Vector2> const & points, uint color )
{
  if ( points.size() < 2 )
    return;

  LineStrip2 line( points[0], color );
  for ( size_t i = 1; i < points.size(); ++i )
    line.add( points[i] );
}

} // namespace gl
} // namespace zygo
