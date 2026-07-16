#include <zygo/core/assert.h>
#include <zygo/math/common/scalar.h>
#include <zygo/math/common/color.h>
#include <zygogl/debug/time_diagram.h>
#include <zygogl/core/state.h>
#include <zygogl/core/color_consts.h>
#include <zygogl/draw/draw_hud.h>
#include <zygogl/draw/text.h>
#include <zygogl/core/glut_include.h>
#include <stdio.h>


namespace zygo {
namespace gl {

namespace
{
const uint PARAMS_MIN_CAPACITY = 16;

const Real FONT_H = (Real)16.0;
}


TimeDiagram::Params::Params(
    char const*     name,
    uint            curves_count,
    Vector2 const&  pos,
    Vector2 const&  size,
    Real            time_window,
    Real            expected_dt,
    bool            common_offset_and_scale
  )
  : name          ( name )
  , curves_count  ( curves_count )
  , pos           ( pos )
  , size          ( size )
  , time_window   ( time_window )
  , expected_dt   ( expected_dt )
  , common_offset_and_scale ( common_offset_and_scale )
{
  ZgAssert( curves_count >= 1 );
  ZgAssert( size.x > REAL_ZERO && size.y > REAL_ZERO );
  ZgAssert( time_window > REAL_ZERO );
  ZgAssert( expected_dt > REAL_ZERO );
}

uint TimeDiagram::Params::calcCapacity() const
{
  uint capacity = uint( std::round( time_window / expected_dt ) );
  applyMin( capacity, PARAMS_MIN_CAPACITY );
  return capacity;
}


TimeDiagram::TimeDiagram( Params const & params )
  : params       ( params )
  , values       ( params.calcCapacity() )
  , cur_val_item ( nullptr )
  , scale_x      ( params.time_window / params.size.x )
{
  ZgAssert( params.curves_count >= 1 );
  ZgAssert( params.size.x > REAL_ZERO && params.size.y > REAL_ZERO );
  ZgAssert( params.time_window > REAL_ZERO );
  ZgAssert( params.expected_dt > REAL_ZERO );

  offset_y.resize( params.curves_count, REAL_ZERO );
  scale_y .resize( params.curves_count, REAL_ONE );
}

void TimeDiagram::setCurveNames( std::vector<std::string> const & names )
{
  curve_names = names;
}

void TimeDiagram::createNewCurValItem( Real dt )
{
  // The buffer owns items by value; emplace constructs in place (and drops the oldest item when full).
  cur_val_item = &values.emplace( dt );
}

void TimeDiagram::addValue_toCurValItem( Real val )
{
  ZgAssert( cur_val_item );
  ZgAssert( cur_val_item->val.size() < (size_t)params.curves_count );

  cur_val_item->val.push_back( val );
}

void TimeDiagram::addVectorAsThreeValues_toCurValItem( Vector3 const & v )
{
  addValue_toCurValItem( v.x );
  addValue_toCurValItem( v.y );
  addValue_toCurValItem( v.z );
}

void TimeDiagram::drawCurve( uint curve_idx ) const
{
  Vector2 p ( params.pos.x + params.size.x, params.pos.y );
  Vector2 p0 = p;

  uint color = colorFromIdx( (int)curve_idx );

  for ( int i = (int)values.size() - 1;  i >= 0;  --i )
  {
    ValItem const & cur = values[i];

    // Protection against an incomplete element (e.g. createNewCurValItem ​​was called, but not all addValues).
    if ( curve_idx >= cur.val.size() )
      continue;

    Real val = cur.val[curve_idx];

    val += offset_y[curve_idx];
    val /= scale_y [curve_idx];

    p.x -= cur.dt / scale_x;
    p.y  = params.pos.y + params.size.y - val;

    // Clipping at the left edge of the frame.
    if ( p.x < params.pos.x )
    {
      p.x = params.pos.x;
      drawLineHUD( p0, p, color );
      break;
    }

    if ( (int)p0.x != (int)p.x )
    {
      if ( i != (int)values.size() - 1 )
        drawLineHUD( p0, p, color );

      p0 = p;
    }
  }
}

void TimeDiagram::draw() const
{
  ScopedHUD screen; // the diagram is a screen-fixed overlay in any camera mode

  Vector2 ww( params.size.x, REAL_ZERO );

  drawRectHUD( params.pos, params.pos + params.size, 0x3f3f3f );
  drawLineHUD( params.pos, params.pos + ww,          0x7f7f7f );

  std::vector<MinMax> minmax_vals = recalcOffsetAndScaleY();

  char buf[256];

  setColor( COLOR_WHITE );
  printHUD( params.pos, params.name.c_str() );

  Real cur_y = FONT_H;

  for ( int i = 0; i < (int)curve_names.size() && i < (int)params.curves_count; ++i )
  {
    snprintf( buf, sizeof( buf ), "%s (scale: %0.7f, offset %0.7f, min %0.5f, max %0.5f)",
      curve_names[i].c_str(), scale_y[i], offset_y[i], minmax_vals[i].min, minmax_vals[i].max );

    setColor( makeColorLighter_simple( colorFromIdx( i ) ) );
    printHUD( params.pos.x, params.pos.y + cur_y, buf );

    cur_y += FONT_H;
  }

  if ( !values.size() )
  {
    setColor( COLOR_WHITE );
    return;
  }

  glLineWidth( 2.0f );
  for ( uint i = 0; i < params.curves_count; ++i )
    drawCurve( i );
  glLineWidth( 1.0f );

  setColor( COLOR_WHITE );
}

MinMax TimeDiagram::calcMinMax( uint curve_idx ) const
{
  MinMax minmax;

  for ( int i = (int)values.size() - 1;  i >= 0;  --i )
  {
    ValItem const & cur = values[i];

    if ( curve_idx < cur.val.size() )
      minmax.upd( cur.val[curve_idx] );
  }

  return minmax;
}

std::vector<MinMax> TimeDiagram::recalcOffsetAndScaleY() const
{
  std::vector<MinMax> minmax_vals;
  for ( uint i = 0; i < params.curves_count; ++i )
    minmax_vals.push_back( calcMinMax( i ) );

  if ( params.common_offset_and_scale )
  {
    MinMax minmax;
    for ( int j = 0; j < (int)minmax_vals.size(); ++j )
      minmax.upd( minmax_vals[j] );

    // A flat (or empty) signal gives  diff() == 0  ->  scale_y == 0  ->  division by zero in drawCurve().
    Real diff = minmax.diff();
    if ( diff < EPSILON )
      diff = REAL_ONE;

    for ( int j = 0; j < (int)minmax_vals.size(); ++j )
    {
      scale_y [j] = diff / params.size.y;
      offset_y[j] = -minmax.min;
    }

    return minmax_vals;
  }

  for ( int j = 0; j < (int)minmax_vals.size(); ++j )
  {
    Real diff = minmax_vals[j].diff();
    if ( diff < EPSILON )   // the same protection as above
      diff = REAL_ONE;

    scale_y [j] = diff / params.size.y;
    offset_y[j] = -minmax_vals[j].min;
  }

  return minmax_vals;
}

uint TimeDiagram::colorFromIdx( int idx )
{
  switch ( idx )
  {
  case  0: return 0xff0000;
  case  1: return 0x00ff00;
  case  2: return 0x0000ff;
  case  3: return 0xffff00;
  case  4: return 0xff00ff;
  case  5: return 0x00ffff;
  case  6: return 0xff7777;
  case  7: return 0x77ff77;
  case  8: return 0x7777ff;
  case  9: return 0xffff77;
  case 10: return 0xff77ff;
  case 11: return 0x77ffff;
  }

  return 0x777777;
}

} // namespace gl
} // namespace zygo
