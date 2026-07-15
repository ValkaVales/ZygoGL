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

void startDrawingLines2( Real x, Real y, uint color )
{
  setColor( color );

  glBegin( GL_LINE_STRIP );
  glVertex2d( x, y );
}

void continueDrawingLines2( Real x, Real y )
{
  glVertex2d( x, y );
}

void finishDrawingLines2()
{
  glEnd();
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

  ScopedScreenOrtho screen( ONLY_IN_3D );

  setColor( color );

  glBegin( GL_LINE_STRIP );
    for ( int i = 0; i < points_count; ++i )
      glVertex2d( points[i]->x, points[i]->y );
  glEnd();
}

void drawPath2( std::vector<Vector2> const & points, uint color )
{
  if ( points.size() < 2 )
    return;

  ScopedScreenOrtho screen( ONLY_IN_3D );

  setColor( color );

  glBegin( GL_LINE_STRIP );
    for ( size_t i = 0; i < points.size(); ++i )
      glVertex2d( points[i].x, points[i].y );
  glEnd();
}

} // namespace gl
} // namespace zygo
