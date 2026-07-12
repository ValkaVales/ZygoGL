#pragma once

// 3D primitives and solids.
//
// UNIFIED CONVENTION (as in ODE):
//    * all solids are centered at p_center;
//    * symmetry axis   — local Z-axis (rotated by quaternion q);
//    * capsule height  — length of cylindrical part (full length = height + 2*radius).
//
// The world scale factor is NOT applied to coordinates — it is already in the view matrix (see Camera::updateCameraPos).

#include <zygo/math/vector/vec3.h>
#include <zygo/math/quaternion/quaternion.h>
#include <vector>


namespace zygo {
namespace gl {

const int DEFAULT_SEGMENTS_COUNT = 10;


// glTranslated + glRotated by quaternion (with acos clamp to prevent numerical noise).
// Call inside glPushMatrix/glPopMatrix.
void applyPose( Vector3 const & p_center, Quaternion const & q );

void putPixel3( Vector3 const & p, uint color, Real size = (Real)10.0 );
void drawLine3( Vector3 const & p1, Vector3 const & p2, uint color );
void drawPath3( std::vector<Vector3> const & points, uint color );

void drawBox     ( Vector3 const & p_center, Quaternion const & q, Real x_size, Real y_size, Real z_size, uint color );
void drawWireBox ( Vector3 const & p_center, Quaternion const & q, Real x_size, Real y_size, Real z_size, uint color );

void drawSphere  ( Vector3 const & p_center, Real radius, uint color, int segments_count = DEFAULT_SEGMENTS_COUNT );
void drawCylinder( Vector3 const & p_center, Quaternion const & q, Real radius, Real height, uint color, int segments_count = DEFAULT_SEGMENTS_COUNT );
void drawCapsule ( Vector3 const & p_center, Quaternion const & q, Real radius, Real height, uint color, int segments_count = DEFAULT_SEGMENTS_COUNT );
void drawCone    ( Vector3 const & p_center, Quaternion const & q, Real radius, Real height, uint color, int segments_count = DEFAULT_SEGMENTS_COUNT );

// ring_radius — the radius of the ring (from the center of the torus to the center of the tube),
// tube_radius — the radius of the tube.
void drawTorus   ( Vector3 const & p_center, Quaternion const & q, Real ring_radius, Real tube_radius, uint color, int segments_count = DEFAULT_SEGMENTS_COUNT );

// The axes of the local coordinate system are: X - red, Y - green, Z - blue.
void drawAxes    ( Vector3 const & p_center, Quaternion const & q, Real size );

// Three axial segments of length size centered at p (the point marker).
void drawCross3  ( Vector3 const & p, Real size, uint color );

void drawArrow3  ( Vector3 const & p_from, Vector3 const & p_to, uint color, Real head_size, int segments_count = DEFAULT_SEGMENTS_COUNT );

} // namespace gl
} // namespace zygo
