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
  const Real DEFAULT_Z_FAR_CLIP        = (Real)5000.0;
  const Real DEFAULT_VIEW_DISTANCE     = (Real)50.0;
  const Real DEFAULT_MIN_VIEW_DISTANCE = (Real)30.0;
  const Real DEFAULT_MAX_VIEW_DISTANCE = (Real)3000.0;

  const Real DEFAULT_ZOOM_2D_SPEED_COEFF  = (Real)1.1;

  const Real MIN_ZOOM_2D = (Real)0.001;
  const Real MAX_ZOOM_2D = (Real)1000.0;

  const int  DEFAULT_WINDOW_W = 1910;
  const int  DEFAULT_WINDOW_H = 1010;

  inline void clampTo( Real & v, Real lo, Real hi )
  {
    if ( v < lo ) v = lo;
    if ( v > hi ) v = hi;
  }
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
  if ( height < REAL_ONE )
    height = REAL_ONE;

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

  Vector3 normal( REAL_ZERO, REAL_ZERO, REAL_ONE ); // the "up" vector of the world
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

  Vector3 left = up.crossProduct( view );
  Quaternion::rotateCameraVectors( left, angle, pos, view, up );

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
  clampTo( view_distance, min_view_distance, max_view_distance );

  restorePos( to );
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
  // This is also correct for rotated bodies.
  glScaled( world_scale.x, world_scale.y, world_scale.z );
}

} // namespace gl
} // namespace zygo
