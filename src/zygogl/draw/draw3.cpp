#include <zygo/math/common/scalar.h>
#include <zygogl/draw/draw3.h>
#include <zygogl/core/state.h>
#include <zygogl/core/color_consts.h>
#include <zygogl/core/glut_include.h>
#include <math.h>


namespace zygo {
namespace gl {

void applyPose( Vector3 const & p_center, Quaternion const & q )
{
  glTranslated( p_center.x, p_center.y, p_center.z );

  Vector3 const & v = q.getV();

  Real s = q.getS();
  toRange( s, -REAL_ONE, REAL_ONE );

  Real angle_deg = REAL_TWO * std::acos( s ) * DEG_PI / PI;

  if ( v.lengthSqr() > (Real)1e-16 )
  {
    Vector3 axis = v;
    axis.normalize();

    glRotated( angle_deg, axis.x, axis.y, axis.z );
  }
}

void putPixel3( Vector3 const & p, uint color, Real size )
{
  ScopedNoLighting no_lighting;

  glPointSize( (GLfloat)size );
  setColor( color );

  glBegin( GL_POINTS );
    glVertex3d( p.x, p.y, p.z );
  glEnd();
}

void drawLine3( Vector3 const & p1, Vector3 const & p2, uint color )
{
  ScopedNoLighting no_lighting;

  setColor( color );

  glBegin( GL_LINES );
    glVertex3d( p1.x, p1.y, p1.z );
    glVertex3d( p2.x, p2.y, p2.z );
  glEnd();
}

void drawPath3( std::vector<Vector3> const & points, uint color )
{
  if ( points.size() < 2 )
    return;

  ScopedNoLighting no_lighting;

  setColor( color );

  glBegin( GL_LINE_STRIP );
    for ( size_t i = 0; i < points.size(); ++i )
      glVertex3d( points[i].x, points[i].y, points[i].z );
  glEnd();
}

void drawBox( Vector3 const & p_center, Quaternion const & q, Real x_size, Real y_size, Real z_size, uint color )
{
  setColor( color );

  glPushMatrix();
    applyPose( p_center, q );
    glScaled( x_size, y_size, z_size );
    glutSolidCube( 1.0 );
  glPopMatrix();
}

void drawWireBox( Vector3 const & p_center, Quaternion const & q, Real x_size, Real y_size, Real z_size, uint color )
{
  ScopedNoLighting no_lighting;

  setColor( color );

  glPushMatrix();
    applyPose( p_center, q );
    glScaled( x_size, y_size, z_size );
    glutWireCube( 1.0 );
  glPopMatrix();
}

void drawSphere( Vector3 const & p_center, Real radius, uint color, int segments_count )
{
  setColor( color );

  glPushMatrix();
    glTranslated( p_center.x, p_center.y, p_center.z );
    glutSolidSphere( radius, segments_count, segments_count );
  glPopMatrix();
}

void drawCylinder( Vector3 const & p_center, Quaternion const & q, Real radius, Real height, uint color, int segments_count )
{
  setColor( color );

  glPushMatrix();
    applyPose( p_center, q );
    glTranslated( 0.0, 0.0, -height / 2.0 );      // glutSolidCylinder grows from z=0 upwards
    glutSolidCylinder( radius, height, segments_count, segments_count );
  glPopMatrix();
}

void drawCapsule( Vector3 const & p_center, Quaternion const & q, Real radius, Real height, uint color, int segments_count )
{
  setColor( color );

  glPushMatrix();
    applyPose( p_center, q );
    glTranslated( 0.0, 0.0, -height / 2.0 );

    glutSolidCylinder( radius, height, segments_count, segments_count );

    glutSolidSphere( radius, segments_count, segments_count );   // lower hemisphere (z = -h/2)

    glTranslated( 0.0, 0.0, height );
    glutSolidSphere( radius, segments_count, segments_count );   // upper hemisphere (z = +h/2)
  glPopMatrix();
}

void drawCone( Vector3 const & p_center, Quaternion const & q, Real radius, Real height, uint color, int segments_count )
{
  setColor( color );

  glPushMatrix();
    applyPose( p_center, q );
    glTranslated( 0.0, 0.0, -height / 2.0 );      // bottom at -h/2, top at +h/2
    glutSolidCone( radius, height, segments_count, segments_count );
  glPopMatrix();
}

void drawTorus( Vector3 const & p_center, Quaternion const & q, Real ring_radius, Real tube_radius, uint color, int segments_count )
{
  setColor( color );

  glPushMatrix();
    applyPose( p_center, q );
    glutSolidTorus( tube_radius, ring_radius, segments_count, segments_count * 2 );
  glPopMatrix();
}

void drawAxes( Vector3 const & p_center, Quaternion const & q, Real size )
{
  Vector3 axis_x = q.rotateVector3( Vector3( REAL_ONE, REAL_ZERO, REAL_ZERO ) ) * size;
  Vector3 axis_y = q.rotateVector3( Vector3( REAL_ZERO, REAL_ONE, REAL_ZERO ) ) * size;
  Vector3 axis_z = q.rotateVector3( Vector3( REAL_ZERO, REAL_ZERO, REAL_ONE ) ) * size;

  drawLine3( p_center, p_center + axis_x, COLOR_RED   );
  drawLine3( p_center, p_center + axis_y, COLOR_GREEN );
  drawLine3( p_center, p_center + axis_z, COLOR_BLUE  );
}

void drawCross3( Vector3 const & p, Real size, uint color )
{
  Real h = size / 2.0;

  drawLine3( Vector3( p.x - h, p.y, p.z ), Vector3( p.x + h, p.y, p.z ), color );
  drawLine3( Vector3( p.x, p.y - h, p.z ), Vector3( p.x, p.y + h, p.z ), color );
  drawLine3( Vector3( p.x, p.y, p.z - h ), Vector3( p.x, p.y, p.z + h ), color );
}

void drawArrow3( Vector3 const & p_from, Vector3 const & p_to, uint color, Real head_size, int segments_count )
{
  Vector3 dir = p_to - p_from;

  Real len = dir.length();
  if ( len < (Real)1e-12 )
    return;

  dir /= len;

  if ( head_size > len )
    head_size = len;

  Vector3 p_head_base = p_to - dir * head_size;

  drawLine3( p_from, p_head_base, color );

  // Rotate the local Z axis in the direction of the arrow.
  Vector3 z_axis( REAL_ZERO, REAL_ZERO, REAL_ONE );

  Real cos_a = z_axis * dir;
  toRange( cos_a, -REAL_ONE, REAL_ONE );

  Vector3 rot_axis = z_axis.crossProduct( dir );

  if ( rot_axis.lengthSqr() < EPSILON )
    rot_axis = Vector3( REAL_ONE, REAL_ZERO, REAL_ZERO );  // dir is parallel to Z

  Quaternion q = Quaternion::calcRotationQuaternion( rot_axis, acos( cos_a ) );

  setColor( color );

  glPushMatrix();
    // The bottom of the cone is at p_head_base, the top is exactly at p_to
    applyPose( p_head_base, q );
    glutSolidCone( head_size * 0.25, head_size, segments_count, segments_count );
  glPopMatrix();
}

} // namespace gl
} // namespace zygo
