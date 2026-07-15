#pragma once

#include <zygo/math/vector/vec2.h>
#include <zygogl/core/state.h>

#include <vector>


namespace zygo {
namespace gl {

const Real DEFAULT_HUD_POINT_SIZE = (Real)10.0;


void drawPointHUD( Real x, Real y  , uint color, Real size = DEFAULT_HUD_POINT_SIZE );
void drawPointHUD( Vector2 const& p, uint color, Real size = DEFAULT_HUD_POINT_SIZE );

void drawLineHUD( Real x1, Real y1 , Real x2, Real y2 , uint color );
void drawLineHUD( Vector2 const& p1, Vector2 const& p2, uint color );

void drawRectHUD( Real x1, Real y1 , Real x2, Real y2 , uint color );
void drawRectHUD( Vector2 const& p1, Vector2 const& p2, uint color );

void fillRectHUD( Real x1, Real y1 , Real x2, Real y2 , uint color );
void fillRectHUD( Vector2 const& p1, Vector2 const& p2, uint color );

void fillCircleHUD( Real x, Real y       , Real radius, uint color, int vertex_count = 20 );
void fillCircleHUD( Vector2 const& center, Real radius, uint color, int vertex_count = 20 );


void drawPathHUD( Vector2 const* const* points, int points_count, uint color );
void drawPathHUD( std::vector<Vector2> const& points, uint color );


class HUDLineStrip
{
public:
  explicit HUDLineStrip( uint color );
  HUDLineStrip( Real x, Real y            , uint color );
  HUDLineStrip( Vector2 const& first_point, uint color );
  ~HUDLineStrip();

  HUDLineStrip( HUDLineStrip const& ) = delete;
  HUDLineStrip& operator=( HUDLineStrip const& ) = delete;

  void add( Real x, Real y );
  void add( Vector2 const& point );

private:
  ScopedHUD screen;
};

} // namespace gl
} // namespace zygo
