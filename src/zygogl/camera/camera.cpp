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

  // D2_CENTERED zoom: factor per wheel notch and the allowed range (world units per pixel).
  const Real ZOOM_2D_STEP = (Real)1.1;

  const Real MIN_ZOOM_2D = (Real)0.001;
  const Real MAX_ZOOM_2D = (Real)1000.0;

  const int  DEFAULT_WINDOW_W = 1910;
  const int  DEFAULT_WINDOW_H = 1010;

  // Vertical rotation is stopped this close to the poles (world +Z/-Z) so the view can never flip over the top.
  // sin(89 deg); raise toward 1.0 to allow steeper looks, lower for a wider dead zone.
  const Real MAX_PITCH_SIN = (Real)0.99984769515639127;


  // pi / 360: converts a full FOV in degrees directly
  // to its half-angle in radians.
  const Real HALF_DEG_TO_RAD          = (Real)0.00872664625997164788;
  const Real MIN_CURSOR_RAY_FORWARD   = (Real)1e-6;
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

  , view_2d_center ( REAL_ZERO, REAL_ZERO )
  , view_2d_zoom   ( REAL_ONE )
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

void Camera::set2DView( Vector2 const & center, Real zoom )
{
  view_2d_center = center;
  view_2d_zoom   = zoom;
  toRange( view_2d_zoom, MIN_ZOOM_2D, MAX_ZOOM_2D );

  if ( mode == Mode::D2_CENTERED )
    updateScreen();
}

Vector2 Camera::screenToWorld2D( int x, int y ) const
{
  ZgAssert( isMode2D() );

  if ( mode == Mode::D2_HUD )
    return Vector2( (Real)x, (Real)y ); // world == screen

  // D2_CENTERED: (0,0) at the screen center, Y up.
  Real half_width  = (Real)screen_width  * REAL_HALF;
  Real half_height = (Real)screen_height * REAL_HALF;

  return Vector2(
    view_2d_center.x + ( (Real)x - half_width  ) * view_2d_zoom,
    view_2d_center.y + ( half_height - (Real)y ) * view_2d_zoom
  );
}

void Camera::resetPosition()
{
  initial_view.normalize();
  initial_up  .normalize();

  pos   = initial_pos;
  view  = initial_view;
  up    = initial_up;

  view_2d_center = Vector2( REAL_ZERO, REAL_ZERO );
  view_2d_zoom   = REAL_ONE;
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
  case Mode::D2_HUD     :  applyScreenOrtho ();  break;
  case Mode::D2_CENTERED:  setOrthoCentered ();  break;
  case Mode::D3         :  setPerspective   ();  break;
  }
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

  // In this mode:
  //   view_2d_center is the world point at the screen center;
  //   X points right;
  //   Y points up.
  Real half_width  = (Real)width  * REAL_HALF * view_2d_zoom;
  Real half_height = (Real)height * REAL_HALF * view_2d_zoom;

  Real left   = view_2d_center.x - half_width;
  Real right  = view_2d_center.x + half_width;
  Real bottom = view_2d_center.y - half_height;
  Real top    = view_2d_center.y + half_height;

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

// ----------------------------------------------------------------------- Screen ortho projection
void Camera::applyScreenOrtho()
{
  int width  = screen_width;
  int height = screen_height;
  applyMin( width , 1 );
  applyMin( height, 1 );

  // In this projection:
  //   (0, 0) is the top-left pixel;
  //   X points right;
  //   Y points down;
  //   units are pixels.
  glViewport( 0, 0, width, height );

  glMatrixMode( GL_PROJECTION );
  glLoadIdentity();

  // Swapped bottom/top make the Y axis point down.
  glOrtho(
    (Real)0.0,
    (Real)width,
    (Real)height,
    (Real)0.0,
    (Real)-1.0,
    (Real) 1.0
  );

  glMatrixMode( GL_MODELVIEW );
  glLoadIdentity();
}

void Camera::pushScreenOrtho()
{
  glMatrixMode( GL_PROJECTION );
  glPushMatrix();

  glMatrixMode( GL_MODELVIEW );
  glPushMatrix();

  applyScreenOrtho();
}

void Camera::popScreenOrtho()
{
  glMatrixMode( GL_MODELVIEW );
  glPopMatrix();

  glMatrixMode( GL_PROJECTION );
  glPopMatrix();

  glMatrixMode( GL_MODELVIEW );
}

// ----------------------------------------------------------------------- Control
void Camera::rotateHorizontal( Real angle )
{
  if ( isMode2D() )
    return;

  Vector3 to = viewPoint();

  Vector3 normal( REAL_ZERO, REAL_ZERO, REAL_ONE ); // world "up" vector
  Quaternion::rotateCameraVectors( normal, angle, pos, view, up );

  restorePos( to );
}

void Camera::rotateVertical( Real angle )
{
  if ( isMode2D() )
    return;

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

void Camera::pan2D( int dx, int dy )
{
  if ( mode != Mode::D2_CENTERED )
    return;

  // The content follows the cursor: the view window moves the opposite way.
  // World Y points up, screen Y points down - hence the different signs.
  view_2d_center.x -= (Real)dx * view_2d_zoom;
  view_2d_center.y += (Real)dy * view_2d_zoom;

  updateScreen();
}

void Camera::zoom( Real delta )
{
  if ( mode == Mode::D2_HUD )
    return;

  if ( mode == Mode::D2_CENTERED )
  {
    zoomToCursor( screen_width / 2, screen_height / 2, delta ); // zoom about the screen center
    return;
  }

  Vector3 to = viewPoint();

  view_distance += delta;
  toRange( view_distance, min_view_distance, max_view_distance );

  restorePos( to );
}

void Camera::zoomToCursor( int x, int y, Real delta )
{
  if ( mode == Mode::D2_HUD )
    return;

  if ( mode == Mode::D2_CENTERED )
  {
    Real old_zoom = view_2d_zoom;
    Real new_zoom = old_zoom * ( delta > REAL_ZERO ? ZOOM_2D_STEP : REAL_ONE / ZOOM_2D_STEP );
    toRange( new_zoom, MIN_ZOOM_2D, MAX_ZOOM_2D );

    if ( eq( new_zoom, old_zoom ) ) // fully clamped, nothing to do
      return;

    // Keep the world point under the cursor fixed on screen:
    // world = center + offset_px * zoom, so center moves by offset_px * (old_zoom - new_zoom).
    Real half_width  = (Real)screen_width  * REAL_HALF;
    Real half_height = (Real)screen_height * REAL_HALF;

    view_2d_center.x += ((Real)x  - half_width) * (old_zoom - new_zoom);
    view_2d_center.y += (half_height - (Real)y) * (old_zoom - new_zoom);

    view_2d_zoom = new_zoom;

    updateScreen();
    return;
  }

  Real old_distance = view_distance;
  Real new_distance = old_distance + delta;
  toRange( new_distance, min_view_distance, max_view_distance );

  if ( eq( new_distance, old_distance ) ) // fully clamped, nothing to do
    return;

  Vector3 ray = cursorRayDirection( x, y );
  Real ray_forward = ray * view;

  // A valid perspective ray must point into the forward camera hemisphere.
  if ( ray_forward <= MIN_CURSOR_RAY_FORWARD )
  {
    zoom( new_distance - old_distance );
    return;
  }

  Real applied_delta = new_distance - old_distance;

  // delta > 0:  zoom out, move opposite to the cursor ray.
  // delta < 0:  zoom in , move along the cursor ray.
  Real move_along_ray = -applied_delta / ray_forward;
  pos += ray * move_along_ray;
  view_distance = new_distance;

/*
  Vector3 target;
  if ( !worldPointUnderCursor( x, y, target ) )
  {
    zoom( delta );    // no geometry under the cursor -> zoom toward the center
    return;
  }

  // Scale the camera position (and, implicitly, the look-at target) about the point under the cursor.
  // Because both endpoints are scaled about the same point, the view direction is preserved and the new eye-to-target distance is exactly (new_distance / old_distance) * old_distance.
  Real s = new_distance / old_distance;

  pos = target + (pos - target) * s;
  view_distance = new_distance; // TODO: fix this!!
*/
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

/*
bool Camera::worldPointUnderCursor( int x, int y, Vector3& out ) const
{
  GLint    viewport[4];
  GLdouble modelview[16];
  GLdouble projection[16];

  // These reflect the last updateCameraPos() (the previous frame), i.e. the current camera pose - exactly what we want for picking.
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
  if ( GL_TRUE != gluUnProject( (GLdouble)x, (GLdouble)gl_y, (GLdouble)depth, modelview, projection, viewport, &wx, &wy, &wz ) )
    return false;

  // modelview includes the world scale (glScaled), so unproject returns a point in pre-scale space.
  // pos/view live in gluLookAt space (after the scale), so convert back.
  // With the default scale (1,1,1) this is a no-op.
  out = Vector3( (Real)wx * world_scale.x,
                 (Real)wy * world_scale.y,
                 (Real)wz * world_scale.z );
  return true;
}
*/

Vector3 Camera::cursorRayDirection( int x, int y ) const
{
  int width  = screen_width;
  int height = screen_height;

  applyMin( width , 1 );
  applyMin( height, 1 );

  // Window coordinates have their origin at the top-left.
  // Convert them to normalized device coordinates.
  //
  // Dividing by width/height makes:
  //
  //   x == width  / 2
  //   y == height / 2
  //
  // map exactly to the camera view direction.
  Real ndc_x = -REAL_ONE + (Real)2.0 * (Real)x / (Real)width;
  Real ndc_y =  REAL_ONE - (Real)2.0 * (Real)y / (Real)height;

  Vector3 right = view.crossProduct( up );
  right.normalize();

  // Rebuild a strictly orthogonal camera-up vector.
  Vector3 camera_up = right.crossProduct( view );
  camera_up.normalize();

  Real tan_half_fov = std::tan( fov * HALF_DEG_TO_RAD );
  Real aspect = (Real)width / (Real)height;

  Vector3 ray = view 
    + right     * (ndc_x * tan_half_fov * aspect)
    + camera_up * (ndc_y * tan_half_fov);

  ray.normalize();
  return ray;
}

Vector3 Camera::viewPoint() const
{
  return pos + view * view_distance;
}

void Camera::setViewPoint( Vector3 const & view_point )
{
  restorePos( view_point );
}

void Camera::restorePos( Vector3 const & view_point )
{
  pos = view_point - view * view_distance;
}

} // namespace gl
} // namespace zygo
