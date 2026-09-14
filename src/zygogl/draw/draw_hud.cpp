#include "draw_hud.h"
#include <zygo/core/assert.h>
#include <zygogl/core/state.h>
#include <zygogl/core/glut_include.h>
#include <cmath>


namespace zygo {
namespace gl {


void drawPointHUD( Real x, Real y, uint color, Real size )
{
  ScopedHUD screen;

  glPointSize( (GLfloat)size );
  setColor( color );

  glBegin( GL_POINTS );
  glVertex2d( x, y );
  glEnd();
}

void drawPointHUD( Vector2 const& p, uint color, Real size )
{
  drawPointHUD( p.x, p.y, color, size );
}

void drawLineHUD( Real x1, Real y1, Real x2, Real y2, uint color )
{
  ScopedHUD screen;

  setColor( color );

  glBegin( GL_LINES );
  glVertex2d( x1, y1 );
  glVertex2d( x2, y2 );
  glEnd();
}

void drawLineHUD( Vector2 const & p1, Vector2 const & p2, uint color )
{
  drawLineHUD( p1.x, p1.y, p2.x, p2.y, color );
}

void drawRectHUD( Real x1, Real y1, Real x2, Real y2, uint color )
{
  ScopedHUD screen;

  setColor( color );

  glBegin( GL_LINE_LOOP );
  glVertex2d( x1, y1 );
  glVertex2d( x2, y1 );
  glVertex2d( x2, y2 );
  glVertex2d( x1, y2 );
  glEnd();
}

void drawRectHUD( Vector2 const & p1, Vector2 const & p2, uint color )
{
  drawRectHUD( p1.x, p1.y, p2.x, p2.y, color );
}

void fillRectHUD( Real x1, Real y1, Real x2, Real y2, uint color )
{
  ScopedHUD screen;

  setColor( color );

  glBegin( GL_QUADS );
  glVertex2d( x1, y1 );
  glVertex2d( x2, y1 );
  glVertex2d( x2, y2 );
  glVertex2d( x1, y2 );
  glEnd();
}

void fillRectHUD( Vector2 const & p1, Vector2 const & p2, uint color )
{
  fillRectHUD( p1.x, p1.y, p2.x, p2.y, color );
}

void fillCircleHUD( Real x, Real y, Real r, uint color, int vertex_count )
{
  ZgAssert( vertex_count >= 3 );
  ScopedHUD screen;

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

void fillCircleHUD( Vector2 const & p, Real r, uint color, int vertex_count )
{
  fillCircleHUD( p.x, p.y, r, color, vertex_count );
}

void drawPathHUD( Vector2 const * const * points, int points_count, uint color )
{
  if ( !points || points_count < 2 )
    return;

  HUDLineStrip line( *points[0], color );
  for ( int i = 1; i < points_count; ++i )
    line.add( *points[i] );
}

void drawPathHUD( std::vector<Vector2> const & points, uint color )
{
  if ( points.size() < 2 )
    return;

  HUDLineStrip line( points[0], color );
  for ( size_t i = 1; i < points.size(); ++i )
    line.add( points[i] );
}

// ------------------------------------------------------------------------------------ HUDLineStrip
HUDLineStrip::HUDLineStrip( uint color )
{
  setColor( color );
  glBegin( GL_LINE_STRIP );
}

HUDLineStrip::HUDLineStrip( Real x, Real y, uint color )
  : HUDLineStrip( color )
{
  add( x, y );
}

HUDLineStrip::HUDLineStrip( Vector2 const & first_point, uint color )
  : HUDLineStrip( first_point.x, first_point.y, color )
{
}

HUDLineStrip::~HUDLineStrip()
{
  glEnd();
}

void HUDLineStrip::add( Real x, Real y )
{
  glVertex2d( x, y );
}

void HUDLineStrip::add( Vector2 const & point )
{
  add( point.x, point.y );
}

} // namespace gl
} // namespace zygo
