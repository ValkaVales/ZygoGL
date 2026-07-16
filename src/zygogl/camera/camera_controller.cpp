#include <zygogl/camera/camera_controller.h>
#include <zygogl/camera/camera.h>
#include <zygogl/input/mouse.h>


namespace zygo {
namespace gl {

CameraController::CameraController( Camera * camera, bool auto_register )
  : camera     ( camera )
  , last_x     ( 0 )
  , last_y     ( 0 )
  , registered ( auto_register )
{
  if ( auto_register )
    addMouseHandler( this );
}

CameraController::~CameraController()
{
  if ( registered )
    removeMouseHandler( this );
}

void CameraController::onDown( int x, int y, MouseButton /*button*/ )
{
  // Anchor for any button, so an MMB/RMB drag does not start with a jump.
  last_x = x;
  last_y = y;
}

void CameraController::onMove( int x, int y )
{
  int dx = x - last_x;
  int dy = y - last_y;

  last_x = x;
  last_y = y;

  if ( camera->getMode() == Camera::Mode::D2_CENTERED )
  {
    // The 2D world: any drag is a pan (pan2D itself re-applies the projection).
    if ( leftButtonPressed() || middleButtonPressed() )
      camera->pan2D( dx, dy );

    return;
  }

  // D3 (in D2_HUD every camera method is a no-op anyway).
  if ( leftButtonPressed() )
  {
    if ( ctrlActive() )
      pan( dx, dy );
    else
      orbit( dx, dy );
  } else
  if ( middleButtonPressed() )
  {
    if ( shiftActive() )
      orbit( dx, dy );
    else
      pan( dx, dy );
  } else
  if ( rightButtonPressed() )
  {
    dolly( dy );
  }

  camera->updateCameraPos();
}

void CameraController::onWheel( int x, int y, int direction )
{
  Real speed = zoom_speed;

  if ( ctrlActive() )
    speed *= (Real)5.0;

  // Zoom toward the point under the cursor.
  // D3 falls back to center zoom when there is no geometry there;
  // D2_CENTERED is analytic;
  // D2_HUD does nothing.
  camera->zoomToCursor( x, y, direction > 0 ? -speed : speed );
  camera->updateCameraPos();
}

void CameraController::orbit( int dx, int dy )
{
  camera->rotateHorizontal( -rotate_speed * dx );
  camera->rotateVertical  (  rotate_speed * dy );
}

void CameraController::pan( int dx, int dy )
{
  // Speed is tied to the view distance, so the scene follows the cursor
  // at any zoom level.
  Real k = camera->viewDistance() * pan_speed;

  camera->moveLeft( dx * k );
  camera->moveUp  ( dy * k );
}

void CameraController::dolly( int dy )
{
  // Distance-proportional, so it feels the same at any scale.
  camera->zoom( dy * camera->viewDistance() * dolly_speed );
}

} // namespace gl
} // namespace zygo
