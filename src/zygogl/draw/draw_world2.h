#pragma once

#include <zygo/math/vector/vec2.h>
#include <vector>


namespace zygo {
namespace gl {

const Real DEFAULT_WORLD2_POINT_SIZE = (Real)10.0;


void drawPointWorld2( Real x, Real y  , uint color, Real size = DEFAULT_WORLD2_POINT_SIZE );
void drawPointWorld2( Vector2 const& p, uint color, Real size = DEFAULT_WORLD2_POINT_SIZE );

void drawLineWorld2( Real x1, Real y1 , Real x2, Real y2 , uint color );
void drawLineWorld2( Vector2 const& p1, Vector2 const& p2, uint color );

void drawRectWorld2( Real x1, Real y1 , Real x2, Real y2 , uint color );
void drawRectWorld2( Vector2 const& p1, Vector2 const& p2, uint color );

void fillRectWorld2( Real x1, Real y1 , Real x2, Real y2 , uint color );
void fillRectWorld2( Vector2 const& p1, Vector2 const& p2, uint color );

void fillCircleWorld2( Real x, Real y       , Real radius, uint color, int vertex_count = 20 );
void fillCircleWorld2( Vector2 const& center, Real radius, uint color, int vertex_count = 20 );


void drawPathWorld2( Vector2 const* const* points, int points_count, uint color );
void drawPathWorld2( std::vector<Vector2> const& points, uint color );


class World2LineStrip
{
public:
  explicit World2LineStrip( uint color );
  World2LineStrip( Real x, Real y            , uint color );
  World2LineStrip( Vector2 const& first_point, uint color );
  ~World2LineStrip();

  World2LineStrip( World2LineStrip const& ) = delete;
  World2LineStrip& operator=( World2LineStrip const& ) = delete;

  void add( Real x, Real y );
  void add( Vector2 const& point );
};

} // namespace gl
} // namespace zygo
