#include "draw_world2.h"
#include <zygo/core/assert.h>
#include <zygogl/core/state.h>
#include <zygogl/core/window.h>
#include <zygogl/core/glut_include.h>
#include <cmath>


namespace zygo {
namespace gl {

namespace
{
  bool checkWorld2Mode()
  {
    if ( camera().getMode() == Camera::Mode::D2_CENTERED )
      return true;

    ZgAssert( false );
    return false;
  }
}


void drawPointWorld2( Real x, Real y, uint color, Real size )
{
  glPointSize( (GLfloat)size );
  setColor( color );

  glBegin( GL_POINTS );
  glVertex2d( x, y );
  glEnd();
}

void drawPointWorld2( Vector2 const& p, uint color, Real size )
{
  drawPointWorld2( p.x, p.y, color, size );
}

void drawLineWorld2( Real x1, Real y1, Real x2, Real y2, uint color )
{
  setColor( color );

  glBegin( GL_LINES );
  glVertex2d( x1, y1 );
  glVertex2d( x2, y2 );
  glEnd();
}

void drawLineWorld2( Vector2 const & p1, Vector2 const & p2, uint color )
{
  drawLineWorld2( p1.x, p1.y, p2.x, p2.y, color );
}

void drawRectWorld2( Real x1, Real y1, Real x2, Real y2, uint color )
{
  setColor( color );

  glBegin( GL_LINE_LOOP );
  glVertex2d( x1, y1 );
  glVertex2d( x2, y1 );
  glVertex2d( x2, y2 );
  glVertex2d( x1, y2 );
  glEnd();
}

void drawRectWorld2( Vector2 const & p1, Vector2 const & p2, uint color )
{
  drawRectWorld2( p1.x, p1.y, p2.x, p2.y, color );
}

void fillRectWorld2( Real x1, Real y1, Real x2, Real y2, uint color )
{
  setColor( color );

  glBegin( GL_QUADS );
  glVertex2d( x1, y1 );
  glVertex2d( x2, y1 );
  glVertex2d( x2, y2 );
  glVertex2d( x1, y2 );
  glEnd();
}

void fillRectWorld2( Vector2 const & p1, Vector2 const & p2, uint color )
{
  fillRectWorld2( p1.x, p1.y, p2.x, p2.y, color );
}

void fillCircleWorld2( Real x, Real y, Real r, uint color, int vertex_count )
{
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

void fillCircleWorld2( Vector2 const & p, Real r, uint color, int vertex_count )
{
  fillCircleWorld2( p.x, p.y, r, color, vertex_count );
}

void drawPathWorld2( Vector2 const * const * points, int points_count, uint color )
{
  if ( !points || points_count < 2 )
    return;

  World2LineStrip line( *points[0], color );
  for ( int i = 1; i < points_count; ++i )
    line.add( *points[i] );
}

void drawPathWorld2( std::vector<Vector2> const & points, uint color )
{
  if ( points.size() < 2 )
    return;

  World2LineStrip line( points[0], color );
  for ( size_t i = 1; i < points.size(); ++i )
    line.add( points[i] );
}

// ------------------------------------------------------------------------------------ World2LineStrip
World2LineStrip::World2LineStrip( uint color )
{
  setColor( color );
  glBegin( GL_LINE_STRIP );
}

World2LineStrip::World2LineStrip( Real x, Real y, uint color )
  : World2LineStrip( color )
{
  add( x, y );
}

World2LineStrip::World2LineStrip( Vector2 const & first_point, uint color )
  : World2LineStrip( first_point.x, first_point.y, color )
{
}

World2LineStrip::~World2LineStrip()
{
  glEnd();
}

void World2LineStrip::add( Real x, Real y )
{
  glVertex2d( x, y );
}

void World2LineStrip::add( Vector2 const & point )
{
  add( point.x, point.y );
}

} // namespace gl
} // namespace zygo
