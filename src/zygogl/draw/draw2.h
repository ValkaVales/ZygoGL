#pragma once

// 2D primitives.
// Coordinates are multiplied by the world scale
// (camera().worldScale()) explicitly, once, within each function.

#include <zygo/math/vector/vec2.h>
#include <vector>


namespace zygo {
namespace gl {

const Real DEFAULT_PIXEL_SIZE = (Real)10.0;


void putPixel2( Real x, Real y, uint color, Real size = DEFAULT_PIXEL_SIZE );

void drawLine2( Real x1, Real y1, Real x2, Real y2, uint color );
void drawLine2( Vector2 const & p1, Vector2 const & p2, uint color );


// A polyline using pairs of calls: start is the first point, continue is each subsequent point.
// Lighting isn't affected here (RAII can't be pulled through calls) — if necessary, wrap it in ScopedNoLighting yourself.
void startDrawingLines2   ( Real x, Real y, uint color );
void continueDrawingLines2( Real x, Real y );
void finishDrawingLines2();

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
