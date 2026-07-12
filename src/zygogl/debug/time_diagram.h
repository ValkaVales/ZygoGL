#pragma once

// Timing diagram (oscilloscope) for debugging simulations.
// Single class for 1..N curves.
//
// Usage:
//    TimeDiagram::Params p;
//    p.name = "velocity";
//    p.curves_count = 3;
//    TimeDiagram diagram( p );
//
//    // each simulation step:
//    diagram.addValues( velocity, dt ); // 3 curves from Vector3
// 
//    // or one at a time:
//    diagram.startAddingValues( dt );
//    diagram.addValue( v.x );
//    diagram.addValue( v.y );
//    diagram.addValue( v.z );
//
//    // in the frame (automatically switches the projection via ScopedTextOrtho):
//    diagram.draw();

#include <zygo/core/types.h>
#include <zygo/math/vector/vec2.h>
#include <zygo/math/vector/vec3.h>
#include <zygo/containers/circular_buffer/circular_buffer_for_objects.h>
#include <zygo/containers/minmax.h>
#include <string>
#include <vector>


namespace zygo {
namespace gl {

class TimeDiagram
{
public:
  struct Params
  {
    std::string name;

    uint    curves_count            = 1;
    Vector2 pos                     = Vector2( (Real)10.0, (Real)10.0 );   // upper left corner, pixels
    Vector2 size                    = Vector2( (Real)300.0, (Real)100.0 );
    Real    time_window             = (Real)10.0;   // seconds of history per chart width
    Real    expected_dt             = (Real)0.01;   // typical step (sets the buffer capacity)   TODO!
    bool    common_offset_and_scale = false;        // one Y scale for all curves

    uint calcCapacity() const;
  };

  struct ValItem
  {
    std::vector<Real> val;
    Real dt;

    explicit ValItem( Real dt )
      : dt ( dt )
    {}
  };

private:
  Params params;

  std::vector<std::string> curve_names;

  CircularBufferForObjects<ValItem> values;

  // Points into the newest buffer slot; valid only between startAddingValues()
  // and the matching addValue() calls (the next push may reuse the slot).
  ValItem* cur_val_item;

  Real scale_x;   // seconds per pixel

  mutable std::vector<Real> offset_y;
  mutable std::vector<Real> scale_y;

public:
  explicit TimeDiagram( Params const & params );

  void setCurveNames( std::vector<std::string> const & names );

  // Call startAddingValues( dt ) once, then call addValue() exactly 'curves_count' times.
  void startAddingValues( Real dt );
  void addValue( Real val );

  // Shorthands:
  void addValue ( Real val, Real dt );          // for curves_count == 1
  void addValues( Vector3 const & v, Real dt ); // for curves_count == 3

  void draw() const;

private:
  static uint colorFromIdx( int idx );

  MinMax calcMinMax( uint curve_idx ) const;
  std::vector<MinMax> recalcOffsetAndScaleY() const;

  void drawCurve( uint curve_idx ) const;
};

} // namespace gl
} // namespace zygo
