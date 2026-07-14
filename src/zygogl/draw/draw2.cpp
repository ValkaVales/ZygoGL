#include <zygogl/draw/draw2.h>
#include <zygogl/core/state.h>
#include <zygogl/core/window.h>
#include <zygogl/core/glut_include.h>
#include <math.h>


namespace zygo {
namespace gl {

namespace
{
  //inline Real sx( Real v ) { return v * camera().worldScale().x; }
  //inline Real sy( Real v ) { return v * camera().worldScale().y; }
  inline Real sx( Real v ) { return v; }
  inline Real sy( Real v ) { return v; }
}


void putPixel2( Real x, Real y, uint color, Real size )
{
  ScopedNoLighting no_lighting;

  glPointSize( (GLfloat)size );
  setColor( color );

  glBegin( GL_POINTS );
    glVertex2d( sx( x ), sy( y ) );
  glEnd();
}

void drawLine2( Real x1, Real y1, Real x2, Real y2, uint color )
{
  ScopedNoLighting no_lighting;

  setColor( color );

  glBegin( GL_LINES );
    glVertex2d( sx( x1 ), sy( y1 ) );
    glVertex2d( sx( x2 ), sy( y2 ) );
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
  glVertex2d( sx( x ), sy( y ) );
}

void continueDrawingLines2( Real x, Real y )
{
  glVertex2d( sx( x ), sy( y ) );
}

void finishDrawingLines2()
{
  glEnd();
}

void drawRect2( Real x1, Real y1, Real x2, Real y2, uint color )
{
  ScopedNoLighting no_lighting;

  setColor( color );

  glBegin( GL_LINE_LOOP );
    glVertex2d( sx( x1 ), sy( y1 ) );
    glVertex2d( sx( x2 ), sy( y1 ) );
    glVertex2d( sx( x2 ), sy( y2 ) );
    glVertex2d( sx( x1 ), sy( y2 ) );
  glEnd();
}

void drawRect2( Vector2 const & p1, Vector2 const & p2, uint color )
{
  drawRect2( p1.x, p1.y, p2.x, p2.y, color );
}

void fillRect2( Real x1, Real y1, Real x2, Real y2, uint color )
{
  ScopedNoLighting no_lighting;

  setColor( color );

  glBegin( GL_QUADS );
    glVertex2d( sx( x1 ), sy( y1 ) );
    glVertex2d( sx( x2 ), sy( y1 ) );
    glVertex2d( sx( x2 ), sy( y2 ) );
    glVertex2d( sx( x1 ), sy( y2 ) );
  glEnd();
}

void fillRect2( Vector2 const & p1, Vector2 const & p2, uint color )
{
  fillRect2( p1.x, p1.y, p2.x, p2.y, color );
}

void fillCircle2( Real x, Real y, Real r, uint color, int vertex_count )
{
  ScopedNoLighting no_lighting;

  setColor( color );

  glBegin( GL_TRIANGLE_FAN );
    glVertex2d( sx( x ), sy( y ) );

    for ( int i = 0; i <= vertex_count; ++i )
    {
      Real angle = PI_MUL_2 * i / vertex_count;
      glVertex2d( sx( x + r * cos( angle ) ), sy( y + r * sin( angle ) ) );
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

  ScopedNoLighting no_lighting;

  setColor( color );

  glBegin( GL_LINE_STRIP );
    for ( int i = 0; i < points_count; ++i )
      glVertex2d( sx( points[i]->x ), sy( points[i]->y ) );
  glEnd();
}

void drawPath2( std::vector<Vector2> const & points, uint color )
{
  if ( points.size() < 2 )
    return;

  ScopedNoLighting no_lighting;

  setColor( color );

  glBegin( GL_LINE_STRIP );
    for ( size_t i = 0; i < points.size(); ++i )
      glVertex2d( sx( points[i].x ), sy( points[i].y ) );
  glEnd();
}

} // namespace gl
} // namespace zygo
