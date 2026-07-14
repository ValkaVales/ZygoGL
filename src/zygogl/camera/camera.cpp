#include <zygo/core/assert.h>
#include <zygo/math/quaternion/quaternion.h>
#include <zygo/math/common/scalar.h>
#include <zygogl/camera/camera.h>
#include <zygogl/core/glut_include.h>


namespace zygo {
namespace gl {

namespace
{
  const Real DEFAULT_FOV               = (Real)45.0;
  const Real DEFAULT_Z_FAR_CLIP        = (Real)25000.0;
  const Real DEFAULT_VIEW_DISTANCE     = (Real)50.0;
  const Real DEFAULT_MIN_VIEW_DISTANCE = (Real)30.0;
  const Real DEFAULT_MAX_VIEW_DISTANCE = (Real)3000.0;

  const Real DEFAULT_ZOOM_2D_SPEED_COEFF  = (Real)1.1;

  const Real MIN_ZOOM_2D = (Real)0.001;
  const Real MAX_ZOOM_2D = (Real)1000.0;

  const int  DEFAULT_WINDOW_W = 1910;
  const int  DEFAULT_WINDOW_H = 1010;

  // Vertical rotation is stopped this close to the poles (world +Z/-Z) so/ the view can never flip over the top.
  // sin(89 deg); raise toward 1.0 to allow steeper looks, lower for a wider dead zone.
  const Real MAX_PITCH_SIN = (Real)0.99984769515639127;
}


Camera::ShiftZoom2D::ShiftZoom2D()
  : x_shift ( REAL_ZERO )
  , y_shift ( REAL_ZERO )
  , zoom    ( REAL_ONE )
{
}


Camera::Camera()
  : mode          ( Mode::D3 )
  , fov           ( DEFAULT_FOV )
  , z_far_clip    ( DEFAULT_Z_FAR_CLIP )

  , screen_width  ( DEFAULT_WINDOW_W )
  , screen_height ( DEFAULT_WINDOW_H )

  , initial_pos   ( (Real)150.0, (Real)150.0, (Real)50.0 )
  , initial_view  ( (Real) -0.7, (Real) -0.7, (Real)-0.1 )
  , initial_up    ( (Real)  0.0, (Real)  0.0, (Real) 1.0 )

  , world_scale   ( REAL_ONE, REAL_ONE, REAL_ONE )

  , view_distance     ( DEFAULT_VIEW_DISTANCE )
  , min_view_distance ( DEFAULT_MIN_VIEW_DISTANCE )
  , max_view_distance ( DEFAULT_MAX_VIEW_DISTANCE )

  , zoom_2d_speed_coeff ( DEFAULT_ZOOM_2D_SPEED_COEFF )
{
  resetPosition();
}

void Camera::setInitialVectors( Vector3 const & initial_pos, Vector3 const & initial_view, Vector3 const & initial_up, Real view_distance, Real min_view_distance, Real max_view_distance )
{
  this->initial_pos   = initial_pos ;
  this->initial_view  = initial_view;
  this->initial_up    = initial_up  ;

  this->view_distance     = view_distance;
  this->min_view_distance = min_view_distance;
  this->max_view_distance = max_view_distance;

  z_far_clip = max_view_distance * 2;

  resetPosition();
}

void Camera::setFov( Real fov )
{
  this->fov = fov;
  updateScreen();
}

void Camera::setMode( Camera::Mode new_mode )
{
  mode = new_mode;
  updateScreen();
}

void Camera::setWorldScale( Real x_scale, Real y_scale, Real z_scale )
{
  world_scale = Vector3( x_scale, y_scale, z_scale );
}

void Camera::resetPosition()
{
  initial_view.normalize();
  initial_up  .normalize();

  pos   = initial_pos;
  view  = initial_view;
  up    = initial_up;
}

void Camera::reshape( int width, int height )
{
  ZgAssert( width  > 1 );
  ZgAssert( height > 1 );

  screen_width  = width;
  screen_height = height;

  updateScreen();
}

void Camera::updateScreen()
{
  switch ( mode )
  {
  case Mode::D2_NORMAL  :  applyTextOrtho   ( true ); break;
  case Mode::D2_CENTERED:  setOrthoCentered ();       break;
  case Mode::D3         :  setPerspective   ();       break;
  }
}

bool Camera::isMode2D() const
{
  return mode == Mode::D2_NORMAL || mode == Mode::D2_CENTERED;
}

void Camera::setPerspective()
{
  glMatrixMode( GL_PROJECTION );
  glLoadIdentity();

  glViewport( 0, 0, screen_width, screen_height );

  Real height = (Real)screen_height;
  applyMin( height, REAL_ONE );

  GLdouble ratio = (GLdouble)screen_width / height;

  gluPerspective( fov, ratio, 1.0, z_far_clip );
  glMatrixMode( GL_MODELVIEW );

  updateCameraPos();
}

void Camera::setOrthoCentered()
{
  int width  = screen_width;
  int height = screen_height;
  applyMin( width , 1 );
  applyMin( height, 1 );

  Real half_width  = (Real)width  * (Real)0.5 * shift_zoom_2d.zoom;
  Real half_height = (Real)height * (Real)0.5 * shift_zoom_2d.zoom;

  Real left   = shift_zoom_2d.x_shift - half_width;
  Real right  = shift_zoom_2d.x_shift + half_width;
  Real bottom = shift_zoom_2d.y_shift - half_height;
  Real top    = shift_zoom_2d.y_shift + half_height;

  glViewport( 0, 0, width, height );

  glMatrixMode( GL_PROJECTION );
  glLoadIdentity();

  glOrtho(
    left,
    right,
    bottom,
    top,
    (Real)-1.0,
    (Real) 1.0
  );

  glMatrixMode( GL_MODELVIEW );
  glLoadIdentity();
}
void Camera::setOrthoTopLeft()
{
  glViewport( 0, 0, screen_width, screen_height );

  GLdouble left   = shift_zoom_2d.x_shift;
  GLdouble top    = shift_zoom_2d.y_shift;
  GLdouble right  = left + screen_width  * shift_zoom_2d.zoom;
  GLdouble bottom = top  + screen_height * shift_zoom_2d.zoom;

  glMatrixMode( GL_PROJECTION );
  glLoadIdentity();
  gluOrtho2D( left, right, bottom, top );

  glMatrixMode( GL_MODELVIEW );
  glLoadIdentity();
}

// ----------------------------------------------------------------------- Text ortho projection
void Camera::applyTextOrtho( bool apply_shift_zoom )
{
  int width  = screen_width;
  int height = screen_height;
  applyMin( width , 1 );
  applyMin( height, 1 );

  Real zoom    = REAL_ONE;
  Real x_shift = REAL_ZERO;
  Real y_shift = REAL_ZERO;

  if ( apply_shift_zoom )
  {
    zoom = shift_zoom_2d.zoom;

    x_shift = shift_zoom_2d.x_shift;
    y_shift = shift_zoom_2d.y_shift;
  }

  // In this mode:
  //   (x_shift, y_shift) is the top-left visible world point;
  //   X points right;
  //   Y points down.
  Real left   = x_shift;
  Real right  = x_shift + width  * zoom;
  Real top    = y_shift;
  Real bottom = y_shift + height * zoom;

  glViewport( 0, 0, width, height );

  glMatrixMode( GL_PROJECTION );
  glLoadIdentity();

  // Swapped bottom/top make the Y axis point down.
  glOrtho(
    left,
    right,
    bottom,
    top,
    (Real)-1.0,
    (Real) 1.0
  );

  glMatrixMode( GL_MODELVIEW );
  glLoadIdentity();
}

void Camera::pushTextOrtho()
{
  glMatrixMode( GL_PROJECTION );
  glPushMatrix();

  glMatrixMode( GL_MODELVIEW );
  glPushMatrix();

  applyTextOrtho( false );
}

void Camera::popTextOrtho()
{
  glMatrixMode( GL_MODELVIEW );
  glPopMatrix();

  glMatrixMode( GL_PROJECTION );
  glPopMatrix();

  glMatrixMode( GL_MODELVIEW );
}

// ----------------------------------------------------------------------- Control
void Camera::rotateHorizontal( Real angle, bool left_mouse_button_pressed )
{
  if ( isMode2D() )
  {
    if ( left_mouse_button_pressed )
    {
      shift_zoom_2d.x_shift += angle * shift_zoom_2d.zoom * (Real)1000.0;
      updateScreen();
    }

    return;
  }

  Vector3 to = viewPoint();

  Vector3 normal( REAL_ZERO, REAL_ZERO, REAL_ONE ); // world "up" vector
  Quaternion::rotateCameraVectors( normal, angle, pos, view, up );

  restorePos( to );
}

void Camera::rotateVertical( Real angle, bool left_mouse_button_pressed )
{
  if ( isMode2D() )
  {
    if ( left_mouse_button_pressed )
    {
      shift_zoom_2d.y_shift += angle * shift_zoom_2d.zoom * (Real)1000.0;
      updateScreen();
    }

    return;
  }

  Vector3 to = viewPoint();

  Vector3 saved_view = view;
  Vector3 saved_up   = up;
  Vector3 saved_pos  = pos;

  Vector3 left = up.crossProduct( view );
  Quaternion::rotateCameraVectors( left, angle, pos, view, up );

  // Pole guard: reject a rotation that pushes the view closer to vertical (world +Z/-Z) than the limit.
  // Rotations that move back toward the horizon are always allowed, so the camera recovers if it ever starts past the limit.
  // For a unit view vector, |view.z| is the sine of the pitch angle, so the whole test is just a compare - no trig, sign-safe.
  Real new_pitch_sin   = std::abs( view.z );
  Real saved_pitch_sin = std::abs( saved_view.z );

  if ( new_pitch_sin > MAX_PITCH_SIN && new_pitch_sin > saved_pitch_sin )
  {
    view = saved_view;
    up   = saved_up;
    pos  = saved_pos;
    return;
  }

  restorePos( to );
}

void Camera::zoom( Real delta )
{
  if ( isMode2D() )
  {
    if ( delta > REAL_ZERO )  shift_zoom_2d.zoom *= zoom_2d_speed_coeff;
    else                      shift_zoom_2d.zoom /= zoom_2d_speed_coeff;

    toRange( shift_zoom_2d.zoom, MIN_ZOOM_2D, MAX_ZOOM_2D );
    updateScreen();
    return;
  }

  Vector3 to = viewPoint();

  view_distance += delta;
  toRange( view_distance, min_view_distance, max_view_distance );

  restorePos( to );
}

void Camera::zoomToCursor( int x, int y, Real delta )
{
  if ( isMode2D() )
  {
    zoom( delta );   // 2D keeps the existing shift/zoom behavior
    return;
  }

  Real old_distance = view_distance;

  Real new_distance = old_distance + delta;
  toRange( new_distance, min_view_distance, max_view_distance );

  if ( eq( new_distance, old_distance ) ) // fully clamped, nothing to do
    return;

  Vector3 target;
  if ( !worldPointUnderCursor( x, y, target ) )
  {
    zoom( delta );    // no geometry under the cursor -> zoom toward the center
    return;
  }

  // Scale the camera position (and, implicitly, the look-at target) about
  // the point under the cursor. Because both endpoints are scaled about the
  // same point, the view direction is preserved and the new eye-to-target
  // distance is exactly (new_distance / old_distance) * old_distance.
  Real s = new_distance / old_distance;

  pos           = target + ( pos - target ) * s;
  view_distance = new_distance;
}

void Camera::moveLeft( Real delta )
{
  if ( isMode2D() )
    return;

  Vector3 left = up.crossProduct( view );
  pos += left * delta;
}

void Camera::moveRight( Real delta )
{
  if ( isMode2D() )
    return;

  Vector3 left = up.crossProduct( view );
  pos -= left * delta;
}

void Camera::moveUp( Real delta )
{
  if ( isMode2D() )
    return;

  pos += up * delta;
}

void Camera::moveDown( Real delta )
{
  if ( isMode2D() )
    return;

  pos -= up * delta;
}

void Camera::moveForward( Real delta )
{
  if ( isMode2D() )
    return;

  pos += view * delta;
}

void Camera::moveBackward( Real delta )
{
  if ( isMode2D() )
    return;

  pos -= view * delta;
}

void Camera::updateCameraPos()
{
  if ( isMode2D() )
    return;

  glLoadIdentity();

  Vector3 to = viewPoint();

  gluLookAt(
    pos.x, pos.y, pos.z,
    to .x, to .y, to .z,
    up .x, up .y, up .z
  );

  // World scale: one glScaled instead of multiplying each coordinate in each draw function.
  // For rotated bodies this is also correct.
  glScaled( world_scale.x, world_scale.y, world_scale.z );
}

bool Camera::worldPointUnderCursor( int x, int y, Vector3 & out ) const
{
  GLint    viewport[4];
  GLdouble modelview[16];
  GLdouble projection[16];

  // These reflect the last updateCameraPos() (the previous frame), i.e. the
  // current camera pose - exactly what we want for picking.
  glGetIntegerv( GL_VIEWPORT,          viewport );
  glGetDoublev ( GL_MODELVIEW_MATRIX,  modelview );
  glGetDoublev ( GL_PROJECTION_MATRIX, projection );

  // GLUT gives Y from the top, OpenGL wants it from the bottom.
  int gl_y = viewport[3] - y - 1;

  GLfloat depth = 0.0f;
  glReadPixels( x, gl_y, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth );

  if ( depth >= 1.0f )
    return false;   // background / far plane - no geometry to zoom toward

  GLdouble wx = 0.0, wy = 0.0, wz = 0.0;
  if ( gluUnProject( (GLdouble)x, (GLdouble)gl_y, (GLdouble)depth,
                     modelview, projection, viewport, &wx, &wy, &wz ) != GL_TRUE )
    return false;

  // modelview includes the world scale (glScaled), so unproject returns a
  // point in pre-scale space. pos/view live in gluLookAt space (after the
  // scale), so convert back. With the default scale (1,1,1) this is a no-op.
  out = Vector3( (Real)wx * world_scale.x,
                 (Real)wy * world_scale.y,
                 (Real)wz * world_scale.z );
  return true;
}

} // namespace gl
} // namespace zygo
